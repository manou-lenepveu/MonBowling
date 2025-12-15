cmake_minimum_required(VERSION 3.14)
project(MonBowling)

# Trouver les paquets nécéssaire
find_package(OGRE REQUIRED COMPONENTS 
    Bites 
)
find_package(Bullet REQUIRED)

# JsonCpp
find_package(PkgConfig REQUIRED)
pkg_check_modules(JSONCPP jsoncpp)

#touches de configuration
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_SOURCE_DIR}/cmake/modules/")
#find_package(OIS REQUIRED)
find_package(SDL2 REQUIRED)

find_package(MyGUI QUIET)
find_package(OpenSSL REQUIRED)

if(NOT MyGUI_FOUND)
    message(STATUS "MyGUI non trouvé via find_package, configuration manuelle...")
    
    # Chemins vers MyGUI (à adapter selon votre installation)
    set(MYGUI_ROOT "${CMAKE_SOURCE_DIR}/external/mygui-master")
    
    # Répertoires d'en-têtes MyGUI
    set(MYGUI_INCLUDE_DIRS 
        "${MYGUI_ROOT}/MyGUIEngine/include"
        "${MYGUI_ROOT}/Platforms/Ogre/OgrePlatform/include"
    )

    # set(MYGUI_LIBRARIES_DEBUG
    #     "${MYGUI_ROOT}/build/lib/Debug/libMyGUIEngine_d.a"
    #     "${MYGUI_ROOT}/build/lib/Debug/libMyGUI.OgrePlatform_d.a"
    # )

    set(MYGUI_LIBRARIES_RELEASE
        "${MYGUI_ROOT}/build/lib/libMyGUIEngine.so"
        "${MYGUI_ROOT}/build/lib/libMyGUI.OgrePlatform.a"
    )

    # Définir les variables pour compatibilité
    set(MYGUI_LIBRARIES 
        # debug ${MYGUI_LIBRARIES_DEBUG}
        optimized ${MYGUI_LIBRARIES_RELEASE}
    )
endif()

# Configuration FMOD
set(FMOD_ROOT ${CMAKE_SOURCE_DIR}/media/sounds/api/core)
set(FMOD_INCLUDE_DIR ${FMOD_ROOT}/inc)

# Détecter l'architecture
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(FMOD_ARCH "x86_64")
else()
    set(FMOD_ARCH "x86")
endif()

# Chemins des bibliothèques selon l'OS
set(FMOD_LIBRARY ${FMOD_ROOT}/lib/${FMOD_ARCH}/libfmod.so)
set(FMOD_LIBRARY_DEBUG ${FMOD_ROOT}/lib/${FMOD_ARCH}/libfmodL.so)

# Trouver FreeType (dépendance de MyGUI)
pkg_check_modules(FREETYPE REQUIRED freetype2)

# Inclure les répertoires d'en-tête
include_directories(/usr/local/include/OGRE) 
include_directories(/usr/local/include/OGRE/Bites) 

include_directories(
    ${OGRE_INCLUDE_DIRS} 
    ${FMOD_INCLUDE_DIR} 
    ${BULLET_INCLUDE_DIRS} 
    ${MYGUI_INCLUDE_DIRS}
    ${FREETYPE_INCLUDE_DIRS}
    ${JSONCPP_INCLUDE_DIRS}
    ${OPENSSL_INCLUDE_DIR}
    ${CMAKE_SOURCE_DIR}/include
)

# Ajouter les fichiers source
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Créer l'exécutable
add_executable(BowlingGame ${SOURCES})

# Lier les bibliothèques
target_link_libraries(BowlingGame 
    ${OGRE_LIBRARIES} 
    ${OGRE_Bites_LIBRARIES} 
    ${BULLET_LIBRARIES} 
    ${MYGUI_LIBRARIES}
    ${FREETYPE_LIBRARIES}
    ${JSONCPP_LIBRARIES}
    ${OPENSSL_LIBRARIES}
    optimized ${FMOD_LIBRARY} 
    debug ${FMOD_LIBRARY_DEBUG}
)

target_link_libraries(BowlingGame dl pthread)

# Copier les fichiers de configuration
configure_file(${CMAKE_SOURCE_DIR}/resources.cfg ${CMAKE_BINARY_DIR}/resources.cfg COPYONLY)
configure_file(${CMAKE_SOURCE_DIR}/plugins.cfg ${CMAKE_BINARY_DIR}/plugins.cfg COPYONLY)

# Copier les médias MyGUI
file(COPY ${MYGUI_ROOT}/Media/MyGUI_Media DESTINATION ${CMAKE_BINARY_DIR}/)

# Définir le RPATH pour trouver les .so
set_target_properties(BowlingGame PROPERTIES 
    INSTALL_RPATH "${FMOD_ROOT}/lib/${FMOD_ARCH}"
    BUILD_WITH_INSTALL_RPATH TRUE
)

# Messages de debug
message(STATUS "Source directory: ${CMAKE_SOURCE_DIR}")
message(STATUS "Binary directory: ${CMAKE_BINARY_DIR}")
message(STATUS "OGRE libraries: ${OGRE_LIBRARIES}")
message(STATUS "MyGUI libraries: ${MYGUI_LIBRARIES}")
message(STATUS "MyGUI include dirs: ${MYGUI_INCLUDE_DIRS}")


set(OGRE_VERSION "X.Y.Z")

