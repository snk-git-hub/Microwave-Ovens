include("${CMAKE_CURRENT_LIST_DIR}/rule.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/file.cmake")

set(_Micro_Oven_default_library_list )

set(OUTPUT_SUFFIX hex)
# Handle files with suffix (s|as|asm|AS|ASM|As|aS|Asm), for group default-XC8
if(_Micro_Oven_default_default_XC8_FILE_TYPE_assemble)
add_library(A__Micro_Oven_default_default_XC8_assemble OBJECT ${_Micro_Oven_default_default_XC8_FILE_TYPE_assemble})
    A__Micro_Oven_default_default_XC8_assemble_rule(A__Micro_Oven_default_default_XC8_assemble)
    list(APPEND _Micro_Oven_default_library_list "$<TARGET_OBJECTS:A__Micro_Oven_default_default_XC8_assemble>")

endif()

# Handle files with suffix S, for group default-XC8
if(_Micro_Oven_default_default_XC8_FILE_TYPE_assemblePreprocess)
add_library(A__Micro_Oven_default_default_XC8_assemblePreprocess OBJECT ${_Micro_Oven_default_default_XC8_FILE_TYPE_assemblePreprocess})
    A__Micro_Oven_default_default_XC8_assemblePreprocess_rule(A__Micro_Oven_default_default_XC8_assemblePreprocess)
    list(APPEND _Micro_Oven_default_library_list "$<TARGET_OBJECTS:A__Micro_Oven_default_default_XC8_assemblePreprocess>")

endif()

# Handle files with suffix [cC], for group default-XC8
if(_Micro_Oven_default_default_XC8_FILE_TYPE_compile)
add_library(A__Micro_Oven_default_default_XC8_compile OBJECT ${_Micro_Oven_default_default_XC8_FILE_TYPE_compile})
    A__Micro_Oven_default_default_XC8_compile_rule(A__Micro_Oven_default_default_XC8_compile)
    list(APPEND _Micro_Oven_default_library_list "$<TARGET_OBJECTS:A__Micro_Oven_default_default_XC8_compile>")

endif()


# Main target for this project
add_executable(_Micro_Oven_default_image_OLmd1ETN ${_Micro_Oven_default_library_list})

set_target_properties(_Micro_Oven_default_image_OLmd1ETN PROPERTIES
    OUTPUT_NAME "default-production"
    SUFFIX ".elf"
    ADDITIONAL_CLEAN_FILES "${output_extensions}"
    RUNTIME_OUTPUT_DIRECTORY "${_Micro_Oven_default_output_dir}")
target_link_libraries(_Micro_Oven_default_image_OLmd1ETN PRIVATE ${_Micro_Oven_default_default_XC8_FILE_TYPE_link})
# Add the link options from the rule file.
A__Micro_Oven_default_link_rule( _Micro_Oven_default_image_OLmd1ETN)



