# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_tomato_kobuki_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED tomato_kobuki_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(tomato_kobuki_FOUND FALSE)
  elseif(NOT tomato_kobuki_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(tomato_kobuki_FOUND FALSE)
  endif()
  return()
endif()
set(_tomato_kobuki_CONFIG_INCLUDED TRUE)

# output package information
if(NOT tomato_kobuki_FIND_QUIETLY)
  message(STATUS "Found tomato_kobuki: 0.0.0 (${tomato_kobuki_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'tomato_kobuki' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT ${tomato_kobuki_DEPRECATED_QUIET})
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(tomato_kobuki_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${tomato_kobuki_DIR}/${_extra}")
endforeach()
