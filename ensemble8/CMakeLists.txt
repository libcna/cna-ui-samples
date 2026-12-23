# SPDX-License-Identifier: MIT
# The samples of Ensemble8 (openjdk/jfx, apps/samples/Ensemble8; BSD 3-Clause of Oracle, see LICENSE), ported to CNAUI and
# shown by a browser of this repository. The original Java sources are in java/, their resources in resources/.
file(GLOB_RECURSE ENSEMBLE8_SAMPLES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/samples/*.cpp)
add_executable(ensemble8 src/EnsembleApp.cpp ${ENSEMBLE8_SAMPLES})
target_link_libraries(ensemble8 PRIVATE cnaui::cnaui)
target_compile_definitions(ensemble8 PRIVATE ENSEMBLE8_RESOURCES="${CMAKE_CURRENT_SOURCE_DIR}/resources")
cna_deploy_runtime(ensemble8)
