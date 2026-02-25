# Install script for directory: C:/Users/Magewell/Desktop/EE/DSP/lib/aquila/examples

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "C:/Program Files (x86)/AUDIOFILTER")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Debug")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set path to fallback-tool for dependency-resolution.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "C:/msys64/mingw64/bin/objdump.exe")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for each subdirectory.
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/utility_functions/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/frame_iteration/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/wave_info/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/wave_iteration/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/window_plot/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/window_usage/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/text_plot/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/sine_generator/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/square_generator/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/triangle_generator/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/generators/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/am_modulation/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/fft_comparison/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/fft_simple_spectrum/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/fft_filter/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/spectrogram/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/mfcc_calculation/cmake_install.cmake")
  include("C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/dtw_path_recovery/cmake_install.cmake")

endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "C:/Users/Magewell/Desktop/EE/DSP/build/lib/aquila/examples/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
