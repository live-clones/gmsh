// Mid-surface of the Doghouse with Plugin(MatGmsh), the recipe of gmshMat and
// of Tools > Midsurfacer: the skin is meshed at the size of Doghouse.geo, then
// the plugin computes the filtered MAT, extends all its branches at once and
// meshes the result in a discrete model of its own, "MAT mid-surface", shown
// with the part (the raw, filtered and extended MAT are hidden views colored
// by branch). The message console reports the certificate of the interior
// tetrahedra and the model. Needs a Gmsh built with ENABLE_MATGMSH.
Include "Doghouse.geo";
Mesh 2;
Plugin(MatGmsh).Thickness = 4;
Plugin(MatGmsh).MeshMidsurface = -1;
Plugin(MatGmsh).Run;
