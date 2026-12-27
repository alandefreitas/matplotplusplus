execute_process(COMMAND ${EXAMPLE} INPUT_FILE ${INPUT} RESULT_VARIABLE result)
if (NOT result EQUAL 0)
    message(FATAL_ERROR "${EXAMPLE} failed: ${result}")
endif()
