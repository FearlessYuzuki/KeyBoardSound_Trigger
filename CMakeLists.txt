cmake_minimum_required(VERSION 3.15...4.4)

project(RealTime_KeyBoard_Sound_Player
        VERSION 0.1
        DESCRIPTION "A FAKE Keyboard sound Player build by cpp"
        LANGUAGES CXX)

add_library(ReadInputlib STATIC 
            src/KeyBoard_Detective_Module/ReadInput.cpp 
            include/KeyBoard_Detective_Module/ReadInput.h)
target_include_directories(ReadInputlib PUBLIC include)
target_compile_features(ReadInputlib PUBLIC cxx_std_11)

add_library(SoundPlaylib STATIC
            src/SoundPlay_Module/SoundPlay.cpp
            include/SoundPlay_Module/SoundPlay.h)
target_include_directories(SoundPlaylib PUBLIC include)
target_compile_features(SoundPlaylib PUBLIC cxx_std_11)

add_executable(SoundPlayer 
               src/main.cpp)
target_link_libraries(SoundPlayer PRIVATE ReadInputlib)
target_link_libraries(SoundPlayer PRIVATE SoundPlaylib)

set_target_properties(SoundPlayer PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
)