# The Block B starter: a small 3D scene to build a game on.
BUZ_GAME(metal_gear TIER tmpl_3d
    LINKS buz_engine buz_game_framework buz_renderer_3d buz_asset_management)

# allow to include "camera/camera.h" without the need of going back to one level "../camera/camera.h"
TARGET_INCLUDE_DIRECTORIES(metal_gear PRIVATE ${CMAKE_CURRENT_LIST_DIR}/private)

# Visual Leak Detector
# if(WIN32 AND MSVC)

#     find_program(VLD_DLL
#         NAMES vld_x64.dll
#     )

#     if(VLD_DLL)
#         # Derive VLD root from the DLL location
#         get_filename_component(VLD_BIN_DIR "${VLD_DLL}" DIRECTORY)
#         get_filename_component(VLD_ROOT "${VLD_BIN_DIR}/../.." ABSOLUTE)

#         find_path(VLD_INCLUDE_DIR
#             NAMES vld.h
#             PATHS "${VLD_ROOT}/include"
#             NO_DEFAULT_PATH
#         )

#         find_library(VLD_LIBRARY
#             NAMES vld
#             PATHS "${VLD_ROOT}/lib/Win64"
#             NO_DEFAULT_PATH
#         )

#         if(VLD_INCLUDE_DIR AND VLD_LIBRARY)
#             target_include_directories(metal_gear PRIVATE
#                 "${VLD_INCLUDE_DIR}"
#             )

#             target_link_libraries(metal_gear PRIVATE
#                 "$<$<CONFIG:Debug>:${VLD_LIBRARY}>"
#             )

#             message(STATUS "VLD found: ${VLD_ROOT}")
#         else()
#             message(WARNING "VLD DLL found, but headers or libraries are missing.")
#         endif()
#     else()
#         message(WARNING "VLD DLL not found in Windows PATH.")
#     endif()

# endif()

IF(MSVC)
    TARGET_COMPILE_OPTIONS(metal_gear PRIVATE /w15038)
ENDIF()