include("${CMAKE_CURRENT_LIST_DIR}/rule.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/file.cmake")

set(HydroPhonics_default_library_list )

# Handle files with suffix (s|as|asm|AS|ASM|As|aS|Asm), for group default-XC8
if(HydroPhonics_default_default_XC8_FILE_TYPE_assemble)
add_library(HydroPhonics_default_default_XC8_assemble OBJECT ${HydroPhonics_default_default_XC8_FILE_TYPE_assemble})
    HydroPhonics_default_default_XC8_assemble_rule(HydroPhonics_default_default_XC8_assemble)
    list(APPEND HydroPhonics_default_library_list "$<TARGET_OBJECTS:HydroPhonics_default_default_XC8_assemble>")

endif()

# Handle files with suffix S, for group default-XC8
if(HydroPhonics_default_default_XC8_FILE_TYPE_assemblePreprocess)
add_library(HydroPhonics_default_default_XC8_assemblePreprocess OBJECT ${HydroPhonics_default_default_XC8_FILE_TYPE_assemblePreprocess})
    HydroPhonics_default_default_XC8_assemblePreprocess_rule(HydroPhonics_default_default_XC8_assemblePreprocess)
    list(APPEND HydroPhonics_default_library_list "$<TARGET_OBJECTS:HydroPhonics_default_default_XC8_assemblePreprocess>")

endif()

# Handle files with suffix [cC], for group default-XC8
if(HydroPhonics_default_default_XC8_FILE_TYPE_compile)
add_library(HydroPhonics_default_default_XC8_compile OBJECT ${HydroPhonics_default_default_XC8_FILE_TYPE_compile})
    HydroPhonics_default_default_XC8_compile_rule(HydroPhonics_default_default_XC8_compile)
    list(APPEND HydroPhonics_default_library_list "$<TARGET_OBJECTS:HydroPhonics_default_default_XC8_compile>")

endif()

# Handle files with suffix elf, for group default-XC8
if(HydroPhonics_default_default_XC8_FILE_TYPE_objcopy_avr)
add_library(HydroPhonics_default_default_XC8_objcopy_avr OBJECT ${HydroPhonics_default_default_XC8_FILE_TYPE_objcopy_avr})
    HydroPhonics_default_default_XC8_objcopy_avr_rule(HydroPhonics_default_default_XC8_objcopy_avr)
    list(APPEND HydroPhonics_default_library_list "$<TARGET_OBJECTS:HydroPhonics_default_default_XC8_objcopy_avr>")

endif()


# Main target for this project
add_executable(HydroPhonics_default_image_etE57mQR ${HydroPhonics_default_library_list})

set_target_properties(HydroPhonics_default_image_etE57mQR PROPERTIES
    OUTPUT_NAME "default"
    SUFFIX ".elf"
    ADDITIONAL_CLEAN_FILES "${output_extensions}"
    RUNTIME_OUTPUT_DIRECTORY "${HydroPhonics_default_output_dir}")
target_link_libraries(HydroPhonics_default_image_etE57mQR PRIVATE ${HydroPhonics_default_default_XC8_FILE_TYPE_link})
# Add the link options from the rule file.
HydroPhonics_default_link_rule( HydroPhonics_default_image_etE57mQR)


#Add objcopy steps
HydroPhonics_default_objcopy_avr_rule(HydroPhonics_default_image_etE57mQR)

