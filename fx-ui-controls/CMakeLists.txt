# SPDX-License-Identifier: MIT
# fx-ui-controls of Jonathan Giles (MIT, see LICENSE), ported to CNAUI; the original Java sources are in java/.
file(GLOB FX_UI_CONTROLS_SAMPLES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/samples/*.cpp)
add_executable(fx-ui-controls src/DemoApp.cpp ${FX_UI_CONTROLS_SAMPLES})
target_link_libraries(fx-ui-controls PRIVATE cnaui::cnaui)
target_compile_definitions(fx-ui-controls PRIVATE FX_UI_CONTROLS_RESOURCES="${CMAKE_CURRENT_SOURCE_DIR}/java")
cna_deploy_runtime(fx-ui-controls)
