vcpkg_check_linkage(ONLY_STATIC_LIBRARY)
vcpkg_download_distfile(archive
    URLS "https://www.lua.org/ftp/lua-5.3.6.tar.gz"
    FILENAME "lua-5.3.6.tar.gz"
    SHA512 ccc380d5e114d54504de0bfb0321ca25ec325d6ff1bfee44b11870b660762d1a9bf120490c027a0088128b58bb6b5271bbc648400cab84d2dc22b512c4841681)
vcpkg_extract_source_archive(source_path ARCHIVE "${archive}")
file(COPY "${CMAKE_CURRENT_LIST_DIR}/CMakeLists.txt" DESTINATION "${source_path}")
vcpkg_cmake_configure(SOURCE_PATH "${source_path}")
vcpkg_cmake_install()
vcpkg_cmake_config_fixup(PACKAGE_NAME Lua53 CONFIG_PATH share/Lua53)
file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/debug/include")
vcpkg_install_copyright(FILE_LIST "${source_path}/doc/readme.html")
