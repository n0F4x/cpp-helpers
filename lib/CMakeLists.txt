cmake_minimum_required(VERSION 4.5)

project(cpp-helpers VERSION 0.0.0)

set(project_prefix NFH_)
set(project_namespace n0f4x)

option(${project_prefix}DEBUG "Activate debug functionalities" OFF)
option(${project_prefix}TEST "Activate testing functionalities" OFF)


add_library(${PROJECT_NAME})
add_library(${project_namespace}::cpp-helpers ALIAS ${PROJECT_NAME})


target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_26)

if (${project_prefix}DEBUG)
    target_compile_definitions(${PROJECT_NAME} PUBLIC
            ${project_prefix}DEBUG
    )
endif ()
if (${project_prefix}TEST)
    target_compile_definitions(${PROJECT_NAME} PUBLIC
            ${project_prefix}TEST
    )
endif ()

if (${project_prefix}DEBUG OR ${project_prefix}TEST)
    target_compile_definitions(${PROJECT_NAME} PUBLIC
            ${project_prefix}CONTRACTS
    )
endif ()


include(cmake/dependencies.cmake)


add_subdirectory(src)


include(GNUInstallDirs)

install(TARGETS ${PROJECT_NAME}
        EXPORT ${PROJECT_NAME}Targets
        FILE_SET HEADERS
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        FILE_SET CXX_MODULES
        DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(EXPORT ${PROJECT_NAME}Targets
        FILE ${project_namespace}-${PROJECT_NAME}Targets.cmake
        NAMESPACE ${project_namespace}::
        CXX_MODULES_DIRECTORY cxx-modules
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${project_namespace}-${PROJECT_NAME}
)

include(CMakePackageConfigHelpers)
configure_package_config_file(${CMAKE_CURRENT_SOURCE_DIR}/cmake/Config.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/cmake/${project_namespace}-${PROJECT_NAME}Config.cmake
        INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${project_namespace}-${PROJECT_NAME}
)
write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/cmake/${project_namespace}-${PROJECT_NAME}ConfigVersion.cmake
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
)
install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/cmake/${project_namespace}-${PROJECT_NAME}Config.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/cmake/${project_namespace}-${PROJECT_NAME}ConfigVersion.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${project_namespace}-${PROJECT_NAME}
)

export(EXPORT ${PROJECT_NAME}Targets
        FILE ${CMAKE_CURRENT_BINARY_DIR}/cmake/${project_namespace}-${PROJECT_NAME}Targets.cmake
        NAMESPACE ${project_namespace}::
        CXX_MODULES_DIRECTORY cxx-modules
)
