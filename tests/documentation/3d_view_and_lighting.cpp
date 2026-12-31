// The code of docs/src/user/appearance/3d-view-and-lighting.md
#include <iostream>
#include <matplot/matplot.h>
#include <string>

using namespace matplot;

static void surface_of_peaks() {
    auto [X, Y, Z] = peaks(20);
    surf(X, Y, Z);
}

void set_the_view() {
    surface_of_peaks();
    // --8<-- [start:view]
    view(30, 45); // azimuth, elevation
    // --8<-- [end:view]
}

void rotate_the_view() {
    surface_of_peaks();
    // --8<-- [start:rotate]
    rotate(20, 10); // added to the current angles
    // --8<-- [end:rotate]
}

void from_above() {
    surface_of_peaks();
    // --8<-- [start:above]
    view(2);
    // --8<-- [end:above]
}

void lighting() {
    // --8<-- [start:lighting]
    auto [X, Y, Z] = peaks();
    surf(X, Y, Z)->lighting(true).primary(0.7f).specular(0.2f);
    // --8<-- [end:lighting]
}

// One picture for each view or light, so no title is drawn over a surface
static void save_surface(const std::string &path, bool light, float azimuth,
                         float elevation) {
    auto f = figure(true);
    f->size(450, 400);
    auto [X, Y, Z] = peaks(20);
    auto s = surf(X, Y, Z);
    if (light) {
        s->lighting(true).primary(0.7f).specular(0.2f);
    }
    view(azimuth, elevation);
    // Room for the corners of the box, which a turned view pushes out
    gca()->position({0.13f, 0.11f, 0.74f, 0.78f});
    // Seen from the side, the y ticks fall on one point and the x ticks
    // on the edge of the box
    if (elevation == 0.f) {
        xticks({});
        yticks({});
    }
    f->save(path);
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    save_surface(dir + "/view-default.svg", false, -37.5f, 30.f);
    save_surface(dir + "/view-30-45.svg", false, 30.f, 45.f);
    save_surface(dir + "/view-above.svg", false, 0.f, 90.f);
    save_surface(dir + "/view-side.svg", false, 0.f, 0.f);
    save_surface(dir + "/light-on.svg", true, -37.5f, 30.f);
    // The default angles after rotate(20, 10), as a PNG: the mesh of an SVG
    // of this surface has more bytes than a picture of the page needs
    save_surface(dir + "/rotate-20-10.png", false, -17.5f, 40.f);
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    set_the_view();
    // The page gives the default angles and says that rotate adds to them
    figure_no_backend(true);
    rotate_the_view();
    if (view() != std::make_pair(-17.5f, 40.f)) {
        std::cerr << "rotate should add to the default view\n";
        return 1;
    }
    from_above();
    if (view() != std::make_pair(0.f, 90.f)) {
        std::cerr << "view(2) should look from above\n";
        return 1;
    }
    lighting();
}
