# ------------------------------------------------------------------
#  SFML en statique (ignoré si déjà fourni par un projet parent)
# ------------------------------------------------------------------
if(NOT TARGET SFML::Graphics)
    include(FetchContent)

    set(BUILD_SHARED_LIBS OFF)
    set(SFML_BUILD_NETWORK OFF)

    FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG        3.1.0
        GIT_SHALLOW    ON
        SYSTEM
    )
    FetchContent_MakeAvailable(SFML)
endif()

# ImGui-SFML a besoin d'OpenGL
find_package(OpenGL REQUIRED)

# ------------------------------------------------------------------
#  Bibliothèque (ImGui est inclus dans src/ et include/)
# ------------------------------------------------------------------
file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
file(GLOB_RECURSE ENGINE_HEADERS CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.inl)

add_library(EZ-Engine STATIC ${ENGINE_SOURCES} ${ENGINE_HEADERS})

# reproduit l'arborescence src/ et include/ dans l'IDE
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${ENGINE_SOURCES} ${ENGINE_HEADERS})

# include/ : tes en-têtes + ceux d'ImGui
target_include_directories(EZ-Engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# external/ : nlohmann json (SYSTEM = pas de warnings venant de la lib)
target_include_directories(EZ-Engine SYSTEM PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/external)

# Les dépendances sont PUBLIC : le Game en hérite via EZ-Engine
target_link_libraries(EZ-Engine PUBLIC SFML::Graphics SFML::Audio OpenGL::GL)

# Seulement si tu utilises ImGui-SFML (imgui-SFML.cpp) :
# target_compile_definitions(EZ-Engine PUBLIC IMGUI_USER_CONFIG="imconfig-SFML.h")