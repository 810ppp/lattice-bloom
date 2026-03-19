cmake_minimum_required(VERSION 3.24)
project(AudioPluginHostWrapper VERSION 1.0.0)
set(CMAKE_CXX_STANDARD 17)

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../third_party/JUCE" JUCE EXCLUDE_FROM_ALL)
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../third_party/JUCE/extras/AudioPluginHost" AudioPluginHost)
