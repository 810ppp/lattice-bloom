# cmake/LatticeBloomDeploy.cmake
# Copies the built .vst3 bundle to the system VST3 directory after build.

if(WIN32)
    set(VST3_SYSTEM_DIR "$ENV{COMMONPROGRAMFILES}/VST3")
elseif(APPLE)
    set(VST3_SYSTEM_DIR "/Library/Audio/Plug-Ins/VST3")
else()
    set(VST3_SYSTEM_DIR "$ENV{HOME}/.vst3")
endif()

add_custom_command(TARGET LatticeBloom POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "$<TARGET_FILE_DIR:LatticeBloom>/../VST3/Lattice Bloom.vst3"
        "${VST3_SYSTEM_DIR}/Lattice Bloom.vst3"
    COMMENT "[LatticeBloom] Deploying .vst3 to ${VST3_SYSTEM_DIR}"
)
