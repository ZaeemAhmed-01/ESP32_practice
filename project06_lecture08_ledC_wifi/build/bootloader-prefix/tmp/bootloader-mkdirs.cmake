# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/espIdf/esp-idf/components/bootloader/subproject"
  "/home/zaeem/projects/project06_lecture08_ledC_wifi/build/bootloader"
  "/home/zaeem/projects/project06_lecture08_ledC_wifi/build/bootloader-prefix"
  "/home/zaeem/projects/project06_lecture08_ledC_wifi/build/bootloader-prefix/tmp"
  "/home/zaeem/projects/project06_lecture08_ledC_wifi/build/bootloader-prefix/src/bootloader-stamp"
  "/home/zaeem/projects/project06_lecture08_ledC_wifi/build/bootloader-prefix/src"
  "/home/zaeem/projects/project06_lecture08_ledC_wifi/build/bootloader-prefix/src/bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/zaeem/projects/project06_lecture08_ledC_wifi/build/bootloader-prefix/src/bootloader-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/zaeem/projects/project06_lecture08_ledC_wifi/build/bootloader-prefix/src/bootloader-stamp${cfgdir}") # cfgdir has leading slash
endif()
