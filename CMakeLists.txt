cmake_minimum_required(VERSION 3.21)
project(TOUHOU_GAME VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")
if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_image CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(sol2 CONFIG REQUIRED)
find_package(Lua53 CONFIG REQUIRED)

set(SRC_PATH "${CMAKE_CURRENT_SOURCE_DIR}/src")
file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS "${SRC_PATH}/*.cpp")
add_executable(main ${SOURCE_FILES})
target_include_directories(main PRIVATE
    ${SRC_PATH} ${SRC_PATH}/Core ${SRC_PATH}/Entities ${SRC_PATH}/Entities/Type
    ${SRC_PATH}/Factories ${SRC_PATH}/Input ${SRC_PATH}/Interface
    ${SRC_PATH}/Managers ${SRC_PATH}/Render ${SRC_PATH}/Resources
    ${SRC_PATH}/Scenes ${SRC_PATH}/Scripting ${SRC_PATH}/Utils ${SRC_PATH}/Physical)
if(TARGET SDL2::SDL2main)
    target_link_libraries(main PRIVATE SDL2::SDL2main)
endif()
if(TARGET SDL2_image::SDL2_image-static)
    set(TOUHOU_SDL_IMAGE_TARGET SDL2_image::SDL2_image-static)
else()
    set(TOUHOU_SDL_IMAGE_TARGET SDL2_image::SDL2_image)
endif()
target_link_libraries(main PRIVATE SDL2::SDL2 ${TOUHOU_SDL_IMAGE_TARGET}
    glm::glm nlohmann_json::nlohmann_json imgui::imgui sol2 Lua53::lua)

include(cmake/deployment.cmake)
add_custom_command(TARGET main POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/resources" "$<TARGET_FILE_DIR:main>/resources"
    VERBATIM)
if(WIN32)
    add_custom_command(TARGET main POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/scripts/start.bat" "$<TARGET_FILE_DIR:main>/start.bat"
        VERBATIM)
    set_property(TARGET main PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:main>")
    install(FILES scripts/start.bat DESTINATION . COMPONENT Game)
endif()

install(TARGETS main RUNTIME DESTINATION . COMPONENT Game)
install(FILES ${TOUHOU_RESOURCE_FILES} resources/level1.json DESTINATION resources COMPONENT Game)
install(FILES resources/json/enemy_database.json DESTINATION resources/json COMPONENT Game)
install(FILES resources/scripts/boss_test.lua DESTINATION resources/scripts COMPONENT Game)
install(FILES README.md DESTINATION . COMPONENT Game)
# vcpkg 安装的许可文件随发布包分发。
file(GLOB dependency_licenses "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/share/*/copyright")
foreach(license IN LISTS dependency_licenses)
    get_filename_component(package_directory "${license}" DIRECTORY)
    get_filename_component(package_name "${package_directory}" NAME)
    install(FILES "${license}" DESTINATION "licenses/${package_name}" COMPONENT Game)
endforeach()
set(CPACK_GENERATOR ZIP)
set(CPACK_PACKAGE_NAME TOUHOU)
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_FILE_NAME "TOUHOU-${PROJECT_VERSION}-${VCPKG_TARGET_TRIPLET}")
set(CPACK_COMPONENTS_ALL Game)
set(CPACK_ARCHIVE_COMPONENT_INSTALL ON)
set(CPACK_COMPONENTS_GROUPING ALL_COMPONENTS_IN_ONE)
include(CPack)

