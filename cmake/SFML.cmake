if(TTT_USE_SYSTEM_SFML)
    find_package(SFML 2.6 CONFIG QUIET COMPONENTS graphics window system)
endif()

if(NOT TARGET sfml-graphics)
    if(NOT TTT_FETCH_SFML)
        message(FATAL_ERROR "SFML 2.6 was not found. Install it, set SFML_DIR, or enable TTT_FETCH_SFML.")
    endif()

    include(FetchContent)
    if(POLICY CMP0135)
        cmake_policy(SET CMP0135 NEW)
    endif()
    # SFML 2.6's CMake files predate CMake 4. These policies also work with 3.21.
    set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build static dependencies")
    set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_DOC OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_TEST_SUITE OFF CACHE BOOL "" FORCE)
    # SFML 2.x uses absolute pkg-config install paths, bypassing --prefix.
    set(SFML_INSTALL_PKGCONFIG_FILES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(sfml
        URL https://codeload.github.com/SFML/SFML/tar.gz/refs/tags/2.6.2
        URL_HASH SHA256=15ff4d608a018f287c6a885db0a2da86ea389e516d2323629e4d4407a7ce047f
    )
    FetchContent_MakeAvailable(sfml)
endif()
