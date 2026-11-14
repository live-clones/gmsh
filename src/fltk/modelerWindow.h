// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#ifndef MODELER_WINDOW_H
#define MODELER_WINDOW_H

// The discrete modeler of the graphical interface: the tools of the discrete
// CAD modeler (primitives; triangulations loaded, healed, classified and
// their analytic surfaces recognized; booleans and fillets), the history of
// the model read from its script (see scriptFeatures.h), each feature with
// its fields to change, suppressed or removed (the steps of the import with
// what they did, shown in views; heal with the ruler of its tolerance, the
// zipping within the tolerance at its cursor shown as it is dragged), and the
// script, the feature chosen marked in it; a tool window docked in the main
// window
void showModeler();

// the history and the script shown again, if the window is shown (the model
// was read again)
void updateModeler();

#endif
