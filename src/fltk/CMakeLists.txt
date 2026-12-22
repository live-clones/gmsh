# Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
#
# See the LICENSE.txt file in the Gmsh root directory for license information.
# Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

set(SRC
  FlGui.cpp
    gmshScheme.cpp
    desktop.cpp
    icons.cpp
    graphicWindow.cpp
    fltkActions.cpp
    fileActions.cpp
      openglWindow.cpp
    optionWindow.cpp
      colorbarWindow.cpp
    drawContextFltkStringTexture.cpp
    gamepadWindow.cpp
    fieldWindow.cpp
    pluginWindow.cpp
    statisticsWindow.cpp
    visibilityWindow.cpp
    highOrderToolsWindow.cpp
    clippingWindow.cpp
    manipWindow.cpp
    midsurfacerWindow.cpp
    plateSolverWindow.cpp
    contextWindow.cpp
    editorWindow.cpp
    onelabContextWindow.cpp
    onelabGroup.cpp
    onelabActions.cpp
    onelabParameters.cpp
    helpWindow.cpp
    fileDialogs.cpp
    extraDialogs.cpp
    windowPlacement.cpp
    widthRules.cpp
    toolDock.cpp
    paletteWindow.cpp
    targetList.cpp
    classificationEditor.cpp
    partitionDialog.cpp
    inputValue.cpp
    viewButton.cpp solverButton.cpp
    Navigator.cpp
)

file(GLOB HDR RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} *.h)
append_gmsh_src(src/fltk "${SRC};${HDR}")
