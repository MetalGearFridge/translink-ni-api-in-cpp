cmake_minimum_required(VERSION 3.10.0)
project(open-data-api VERSION 0.1.0 LANGUAGES C CXX)

add_executable(open-data-api main.cpp)

include(FetchContent)

FetchContent_Declare(curl
  URL https://curl.se/download/curl-8.5.0.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP true
  OVERRIDE_FIND_PACKAGE
)

FetchContent_MakeAvailable(curl)

find_package(curl)

function(ensure_dep NAME CONFIG_NAME GIT_REPO GIT_TAG)
  # 1) First try to find an existing config
  find_package(${CONFIG_NAME} QUIET)
  if(NOT TARGET ${CONFIG_NAME}::${CONFIG_NAME} AND NOT TARGET ${CONFIG_NAME})
    message(STATUS "Fetching ${NAME}…")
    FetchContent_Declare(
      ${NAME}
      GIT_REPOSITORY ${GIT_REPO}
      GIT_TAG        ${GIT_TAG}
    )
    FetchContent_MakeAvailable(${NAME})
  else()
    message(STATUS "Using pre-existing ${NAME}")
  endif()
endfunction()

# RESTinCurl
ensure_dep(
  RESTinCurl
  RESTinCurl
  https://github.com/jgaa/RESTinCurl.git
  master
)

FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz)
FetchContent_MakeAvailable(json)

target_link_libraries(open-data-api RESTinCurl::RESTinCurl CURL::libcurl nlohmann_json::nlohmann_json)
target_include_directories(open-data-api PRIVATE $<TARGET_PROPERTY:CURL::libcurl,INTERFACE_INCLUDE_DIRECTORIES>)

include(CTest)
enable_testing()

