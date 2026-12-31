# The text drawings of an example are large, so they show only when it fails
execute_process(COMMAND ${EXAMPLE} INPUT_FILE ${INPUT} RESULT_VARIABLE result
        OUTPUT_VARIABLE output)
if (NOT result EQUAL 0)
    message(FATAL_ERROR "${EXAMPLE} failed: ${result}\n${output}")
endif()
