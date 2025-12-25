add_subdirectory(Private/physfs)


set(SEPACKAGE_PHYSFS_SOURCES

    Public/Se/IO/PackagePhysfs.h
    Public/Se/IO/PackagePhysfs.cpp
)

add_library(SePackagePhysfs STATIC ${SEPACKAGE_PHYSFS_SOURCES})

target_link_libraries(SePackagePhysfs PUBLIC Se physfs-static)

target_include_directories(SePackagePhysfs
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/Private/zip-0.3.3/src/
    PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}/Public/
)
