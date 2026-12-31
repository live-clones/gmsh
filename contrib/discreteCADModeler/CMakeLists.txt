# Gmsh Discrete CAD Modeler - Copyright (C) 2026-2027 C. Geuzaine and J.-F.
# Remacle
#
# This program is free software: you can redistribute it and/or modify it under
# the terms of the GNU Affero General Public License as published by the Free
# Software Foundation, either version 3 of the License, or (at your option) any
# later version.
#
# This program is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
# FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more
# details.
#
# You should have received a copy of the GNU Affero General Public License
# along with this program.  If not, see <http://www.gnu.org/licenses/>.

set(SRC
  DiscreteCADModeler.cpp
  DiscreteCADFillet.cpp
  DiscreteCADHeal.cpp
  DiscreteCADWinding.cpp
  DiscreteCADMeshBoolean.cpp
  DiscreteCADArrangement.cpp
  DiscreteCADRecognition.cpp
  DiscreteCADGrazer.cpp
)

if(HAVE_PLUGINS)
  list(APPEND SRC DiscreteCADWindingPlugin.cpp)
endif()

file(GLOB_RECURSE HDR RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} *.h)
append_gmsh_src(contrib/discreteCADModeler "${SRC};${HDR}")
