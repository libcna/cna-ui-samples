# SPDX-License-Identifier: BSD-3-Clause
# hellofx of openjfx/samples (BSD 3-Clause, Copyright (c) 2019, Gluon, see LICENSE), ported to CNAUI; the original Java
# sources are in java/, its FXML document and style sheet in resources/.
add_executable(hellofx src/MainApp.cpp)
target_link_libraries(hellofx PRIVATE cnaui::cnaui)
target_compile_definitions(hellofx PRIVATE HELLOFX_RESOURCES="${CMAKE_CURRENT_SOURCE_DIR}/resources")
cna_deploy_runtime(hellofx)
