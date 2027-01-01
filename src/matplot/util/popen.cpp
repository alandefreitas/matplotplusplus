#define __STDC_WANT_LIB_EXT1__ 1
#include <matplot/util/popen.h>
#include <array>
#include <system_error>
#include <cstring> // strerror
#include <cstdlib> // exit

#ifdef _WIN32

#include <fcntl.h> // _O_RDONLY
#include <io.h>

/// The NUL file, which a child process can inherit
static HANDLE open_nul(DWORD access) {
    SECURITY_ATTRIBUTES attributes{sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
    return CreateFileA("NUL", access, FILE_SHARE_READ | FILE_SHARE_WRITE,
                       &attributes, OPEN_EXISTING, 0, nullptr);
}

/// Copy of the output or error output of this program, which a child process
/// can inherit. A program without a console may have none, and then it is NUL.
static HANDLE inheritable_output(DWORD id) {
    const HANDLE handle = GetStdHandle(id);
    HANDLE copy = nullptr;
    if (handle != nullptr && handle != INVALID_HANDLE_VALUE &&
        DuplicateHandle(GetCurrentProcess(), handle, GetCurrentProcess(), &copy,
                        0, TRUE, DUPLICATE_SAME_ACCESS))
        return copy;
    return open_nul(GENERIC_WRITE);
}

int common_pipe::open(const std::string& cmd, char mode)
{
    if (opened())
        close(); // prevent resource leak
    const bool reads = mode == 'r';

    SECURITY_ATTRIBUTES attributes{sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
    HANDLE read_end = nullptr;
    HANDLE write_end = nullptr;
    if (!CreatePipe(&read_end, &write_end, &attributes, 0))
        return report(GetLastError(), "CreatePipe");
    const HANDLE our_end = reads ? read_end : write_end;
    const HANDLE child_end = reads ? write_end : read_end;

    // The pipe never ends if the child process also has our end of it
    if (!SetHandleInformation(our_end, HANDLE_FLAG_INHERIT, 0)) {
        const auto err = GetLastError();
        CloseHandle(read_end);
        CloseHandle(write_end);
        return report(err, "SetHandleInformation");
    }

    // We read both outputs of the child process. When we write to it, its
    // messages go to the outputs of this program.
    STARTUPINFOA si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = reads ? open_nul(GENERIC_READ) : child_end;
    si.hStdOutput = reads ? child_end : inheritable_output(STD_OUTPUT_HANDLE);
    si.hStdError = reads ? child_end : inheritable_output(STD_ERROR_HANDLE);

    // Share the console of this program, where the messages go. Without one, do
    // not open a window for it.
    const DWORD flags = GetConsoleCP() != 0 ? 0 : CREATE_NO_WINDOW;
    PROCESS_INFORMATION pi{};
    std::string command = cmd; // CreateProcess may change it
    const BOOL created =
        CreateProcessA(nullptr, command.data(), nullptr, nullptr, TRUE, flags,
                       nullptr, nullptr, &si, &pi);
    const auto create_error = GetLastError();

    // The child process has its own copies
    CloseHandle(si.hStdInput);
    CloseHandle(si.hStdOutput);
    if (!reads)
        CloseHandle(si.hStdError);
    if (!created) {
        CloseHandle(our_end);
        return report(create_error, "CreateProcess");
    }

    // The file closes our end of the pipe
    const int fd = _open_osfhandle(reinterpret_cast<intptr_t>(our_end),
                                   reads ? _O_RDONLY | _O_TEXT : _O_TEXT);
    file_ = fd != -1 ? _fdopen(fd, reads ? "r" : "w") : nullptr;
    if (file_ == nullptr) {
        const int err = errno;
        if (fd != -1)
            _close(fd);
        else
            CloseHandle(our_end);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        return report(err, "_fdopen(_open_osfhandle)");
    }
    hProcess = pi.hProcess;
    hThread = pi.hThread;
    return 0;
}

int common_pipe::close(int *exit_code)
{
    if (!opened())
        return 0; // nothing to do
    // Close the pipe to process:
    fclose(file_);
    file_ = nullptr;
    // Wait for the process to finish
    if (auto r = WaitForSingleObject(hProcess, INFINITE); r != WAIT_OBJECT_0) {
        CloseHandle(hThread);
        CloseHandle(hProcess);
        return ECHILD;
    }
    // Retrieve the exit code
    if (exit_code != nullptr) {
        if (BOOL r = GetExitCodeProcess(hProcess, (LPDWORD)exit_code); !r) {
            auto err = GetLastError();
            CloseHandle(hThread);
            CloseHandle(hProcess);
            return err;
        }
    }
    CloseHandle(hThread);
    CloseHandle(hProcess);
    return 0;
}
#endif // _WIN32 implementtion

#if defined(__linux) || defined(__APPLE__)

#include <cerrno>
#include <sys/wait.h> // waitpid

int common_pipe::open(const std::string &cmd, char mode)
{
    if (opened())
        close(); // prevent resource leak
    constexpr auto READ = 0u;
    constexpr auto WRITE = 1u;
    int fd[2];
    if (::pipe(fd) == -1)
        return report(errno, "pipe");
    if ((pid = ::fork()) == -1)
        return report(errno, "fork");

    if (pid == 0) { // child process
        if (mode == 'r') {
			::close(fd[READ]);    // Close the READ end of the pipe
            ::dup2(fd[WRITE], 1); // Redirect stdout to pipe
        } else {                // (mode == 'w')
			::close(fd[WRITE]);   // Close the WRITE end of the pipe
            dup2(fd[READ], 0);  // Redirect stdin to pipe
        }
        ::setpgid(pid, pid); // Needed so negative PIDs can kill children of /bin/sh
        ::execl("/bin/sh", "/bin/sh", "-c", cmd.c_str(), nullptr);
        // execl returns only upon error
        std::exit(EXIT_FAILURE);
    } else {
        if (mode == 'r') {
			::close(fd[WRITE]); // Close the WRITE end of the pipe since parent's
                              // fd is read-only
        } else {              // (mode == 'w')
			::close(fd[READ]); // Close the READ end of the pipe since parent's fd
                             // is write-only
        }
    }
    if (mode == 'r')
        file_ = ::fdopen(fd[READ], "r");
    else
        file_ = ::fdopen(fd[WRITE], "w");
    if (file_ == nullptr)
        return report(errno, "fdopen");
    return 0;
}

/** Closes the pipe opened by popen2 and waits for termination */
int common_pipe::close(int *exit_code)
{
    if (!opened())
        return 0; // nothing to do
    ::fclose(file_);
    file_ = nullptr;
    while (::waitpid(pid, exit_code, 0) == -1) {
        if (errno != EINTR) {
            if (exit_code != nullptr)
                *exit_code = -1;
            break;
        }
    }
    return 0;
}

#endif // POSIX implementation

inline int common_pipe::report(int code, const std::string& what)
{
#if defined(__STDC_LIB_EXT1__) || defined(_MSC_VER)
    char buffer[128]{}; // MSVC has no strerrorlen_s
    strerror_s(buffer, 128, code); // MSVC rejects strerror
    error_ = what + ": " + buffer;
#else
    error_ = what + ": " + std::strerror(code); // GCC fixed strerror and has no strerror_s
#endif // __STDC_LIB_EXT1__ or MSVC
    if (exceptions_)
        throw std::system_error{code, std::generic_category(), what};
    return code;
}

ipipe::ipipe() = default; // starting with C++20 could be in-class

opipe::opipe() = default; // starting with C++20 could be in-class

int opipe::write(std::string_view data)
{
    constexpr auto CSIZE = sizeof(std::string_view::value_type);
    if (!opened())
        return report(EINVAL, "opipe::write");
    if (auto sz = std::fwrite(data.data(), CSIZE, data.length(), file_);
        sz != data.size()) {
        if (auto err = std::ferror(file_); err != 0)
            return report(EIO, "fwrite error");
        if (auto err = std::feof(file_); err != 0)
            return report(EIO, "fwrite eof");
    }
    return 0;
}

int opipe::flush(std::string_view data)
{
    if (!opened())
        return report(EINVAL, "opipe::flush");
    if (!data.empty())
        if (auto err = write(data); err != 0)
            return report(err, "opipe::write");
    if (auto res = std::fflush(file_); res != 0)
        return report(errno, "fflush");
    return 0;
}

int ipipe::read(std::string &data)
{
    if (!opened())
        return report(EINVAL, "ipipe::read");
    data.clear();
    auto buffer = std::array<char, 128>{};
    while (!std::feof(file_) && !std::ferror(file_)) {
        auto count =
            std::fread(buffer.data(), sizeof(char), buffer.size(), file_);
        if (count > 0)
            data.append(buffer.data(), count);
    }
    if (std::ferror(file_))
        return report(EIO, "fread");
    return 0;
}

int shell_write(const std::string &cmd, std::string &data)
{
    auto pipe = opipe{};
    if (auto err = pipe.open(cmd); err != 0)
        return err;
    return pipe.write(data);
}

int shell_read(const std::string &cmd, std::string &data)
{
    auto pipe = ipipe{};
    if (auto err = pipe.open(cmd); err != 0)
        return err;
    return pipe.read(data);
}
