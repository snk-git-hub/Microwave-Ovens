# The following variables contains the files used by the different stages of the build process.
set(_Micro_Oven_default_default_XC8_FILE_TYPE_assemble)
set_source_files_properties(${_Micro_Oven_default_default_XC8_FILE_TYPE_assemble} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${_Micro_Oven_default_default_XC8_FILE_TYPE_assemble})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(_Micro_Oven_default_default_XC8_FILE_TYPE_assemblePreprocess)
set_source_files_properties(${_Micro_Oven_default_default_XC8_FILE_TYPE_assemblePreprocess} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${_Micro_Oven_default_default_XC8_FILE_TYPE_assemblePreprocess})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(_Micro_Oven_default_default_XC8_FILE_TYPE_compile
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../clcd.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../isr.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../keypad.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../main.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../timers.c")
set_source_files_properties(${_Micro_Oven_default_default_XC8_FILE_TYPE_compile} PROPERTIES LANGUAGE C)
set(_Micro_Oven_default_default_XC8_FILE_TYPE_link)
set(_Micro_Oven_default_image_name "default-production.elf")
set(_Micro_Oven_default_image_base_name "default-production")

# The output directory of the final image.
set(_Micro_Oven_default_output_dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../out/_Micro_Oven/production")

# The full path to the final image.
set(_Micro_Oven_default_full_path_to_image ${_Micro_Oven_default_output_dir}/${_Micro_Oven_default_image_name})

# Potential output file extensions
set(output_extensions
    .hex
    .hxl
    .mum
    .o
    .sdb
    .sym
    .cmf)
list(TRANSFORM output_extensions PREPEND "${_Micro_Oven_default_output_dir}/${_Micro_Oven_default_image_base_name}")
