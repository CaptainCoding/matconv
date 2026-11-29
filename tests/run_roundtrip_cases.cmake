file(MAKE_DIRECTORY "${OUTPUT_DIR}")
set(result_mdl "${OUTPUT_DIR}/result.mdl")
set(result_mtlx "${OUTPUT_DIR}/result.mtlx")
set(explicit_mtlx "${OUTPUT_DIR}/selected.mtlx")
set(selected_mdl "${OUTPUT_DIR}/selected.mdl")
set(multi_mdl "${OUTPUT_DIR}/multi.mdl")
set(multi_mtlx "${OUTPUT_DIR}/multi.mtlx")
set(strict_mdl "${OUTPUT_DIR}/strict.mdl")
set(strict_mtlx "${OUTPUT_DIR}/strict.mtlx")
file(REMOVE "${result_mdl}" "${result_mtlx}" "${explicit_mtlx}"
    "${selected_mdl}" "${multi_mdl}" "${multi_mtlx}"
    "${strict_mdl}" "${strict_mtlx}")

execute_process(
    COMMAND "${MATCONV_EXECUTABLE}" mdl-roundtrip
        --input "${MDL_CASES_DIR}/textured_diffuse.mdl"
        --output "${result_mdl}"
        --mdl-path "${MDL_CASES_DIR}"
    RESULT_VARIABLE result OUTPUT_VARIABLE stdout ERROR_VARIABLE stderr)
if(NOT result EQUAL 0 OR NOT EXISTS "${result_mdl}" OR
   NOT EXISTS "${result_mtlx}" OR
   NOT EXISTS "${OUTPUT_DIR}/textures/checker.png")
    message(FATAL_ERROR "Textured roundtrip failed:\n${stdout}${stderr}")
endif()
file(READ "${result_mdl}" shader)
if(NOT shader MATCHES "export material textured_diffuse" OR
   NOT shader MATCHES "./textures/checker.png")
    message(FATAL_ERROR "Roundtrip did not preserve the material and texture.")
endif()

execute_process(
    COMMAND "${MATCONV_EXECUTABLE}" mdl-roundtrip
        --input "${MDL_CASES_DIR}/diffuse_matte.mdl"
        --output "${result_mdl}"
    RESULT_VARIABLE result OUTPUT_VARIABLE stdout ERROR_VARIABLE stderr)
if(result EQUAL 0 OR NOT stderr MATCHES "intermediate file already exists")
    message(FATAL_ERROR "Existing implicit intermediate was not protected.")
endif()

execute_process(
    COMMAND "${MATCONV_EXECUTABLE}" mdl-roundtrip
        --input "${MDL_CASES_DIR}/uv_function_statement.mdl"
        --output "${multi_mdl}" --mdl-path "${MDL_CASES_DIR}"
    RESULT_VARIABLE result OUTPUT_VARIABLE stdout ERROR_VARIABLE stderr)
if(result EQUAL 0 OR NOT stderr MATCHES "multiple matching materials" OR
   EXISTS "${multi_mdl}" OR EXISTS "${multi_mtlx}")
    message(FATAL_ERROR "Multiple materials were not rejected:\n${stdout}${stderr}")
endif()

file(WRITE "${explicit_mtlx}" "old intermediate")
execute_process(
    COMMAND "${MATCONV_EXECUTABLE}" mdl-roundtrip
        --input "${MDL_CASES_DIR}/uv_function_statement.mdl"
        --output "${selected_mdl}" --intermediate "${explicit_mtlx}"
        --material "::uv_function_statement::uv_function_statement_variant()"
        --mdl-path "${MDL_CASES_DIR}"
    RESULT_VARIABLE result OUTPUT_VARIABLE stdout ERROR_VARIABLE stderr)
if(NOT result EQUAL 0 OR NOT EXISTS "${selected_mdl}")
    message(FATAL_ERROR "Selected roundtrip failed:\n${stdout}${stderr}")
endif()
file(READ "${explicit_mtlx}" selected)
file(READ "${selected_mdl}" selected_shader)
if(NOT selected MATCHES "<surfacematerial" OR
   NOT selected_shader MATCHES "export material uv_function_statement_variant")
    message(FATAL_ERROR "Selected material was not preserved.")
endif()

file(SHA256 "${MDL_CASES_DIR}/diffuse_matte.mdl" before)
execute_process(
    COMMAND "${MATCONV_EXECUTABLE}" mdl-roundtrip
        --input "${MDL_CASES_DIR}/diffuse_matte.mdl"
        --output "${MDL_CASES_DIR}/diffuse_matte.mdl"
        --intermediate "${OUTPUT_DIR}/same.mtlx"
    RESULT_VARIABLE result OUTPUT_VARIABLE stdout ERROR_VARIABLE stderr)
file(SHA256 "${MDL_CASES_DIR}/diffuse_matte.mdl" after)
if(result EQUAL 0 OR NOT stderr MATCHES "must be distinct files" OR
   NOT before STREQUAL after)
    message(FATAL_ERROR "Input file was not protected:\n${stdout}${stderr}")
endif()

execute_process(
    COMMAND "${MATCONV_EXECUTABLE}" mdl-roundtrip
        --input "${MDL_CASES_DIR}/diffuse_matte.mdl"
        --output "${strict_mdl}" --strict
    RESULT_VARIABLE result OUTPUT_VARIABLE stdout ERROR_VARIABLE stderr)
if(result EQUAL 0 OR NOT stderr MATCHES "Strict conversion rejected" OR
   EXISTS "${strict_mdl}" OR EXISTS "${strict_mtlx}")
    message(FATAL_ERROR "Strict failure did not stop the roundtrip:\n${stdout}${stderr}")
endif()

foreach(material IN ITEMS beckmann_reflection beckmann_v_transmission
        ggx_v_reflection beckmann_conductor)
    set(mdl "${OUTPUT_DIR}/${material}.mdl")
    set(mtlx "${OUTPUT_DIR}/${material}.mtlx")
    file(REMOVE "${mdl}" "${mtlx}")
    execute_process(
        COMMAND "${MATCONV_EXECUTABLE}" mdl-roundtrip
            --input "${MDL_CASES_DIR}/microfacet_variants.mdl"
            --output "${mdl}" --material "${material}"
        RESULT_VARIABLE result OUTPUT_VARIABLE stdout ERROR_VARIABLE stderr)
    if(NOT result EQUAL 0 OR NOT stdout MATCHES "approximated with standard_surface GGX")
        message(FATAL_ERROR "${material} failed or lacked its warning:\n${stdout}${stderr}")
    endif()
    file(READ "${mtlx}" graph)
    if(graph MATCHES "unsupported_surface_bsdf" OR NOT graph MATCHES
       "<input name=\"specular_roughness\" type=\"float\" nodename=")
        message(FATAL_ERROR "${material} did not preserve glossy roughness.")
    endif()
    if(material STREQUAL "beckmann_v_transmission" AND NOT graph MATCHES
       "<input name=\"transmission\" type=\"float\" value=\"1.0\"")
        message(FATAL_ERROR "${material} did not preserve transmission.")
    endif()
    if(material STREQUAL "beckmann_conductor" AND NOT graph MATCHES
       "<input name=\"specular_anisotropy\" type=\"float\" nodename=")
        message(FATAL_ERROR "${material} did not preserve anisotropy.")
    endif()
endforeach()
