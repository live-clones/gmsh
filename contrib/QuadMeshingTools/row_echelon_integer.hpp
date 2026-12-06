/* Author: John Burkardt
 * Link: https://people.sc.fsu.edu/~jburkardt/cpp_src/row_echelon_integer/row_echelon_integer.html 
 * License: The computer code and data files made available on this web page are distributed under the GNU LGPL license.
 *          https://www.gnu.org/licenses/lgpl-3.0.en.html */

#include <string>

int i4_gcd ( int i, int j );
int i4_max ( int i1, int i2 );
int i4_min ( int i1, int i2 );
void i4mat_print ( int m, int n, int a[], std::string title );
void i4mat_print_some ( int m, int n, int a[], int ilo, int jlo, int ihi,
  int jhi, std::string title );
int i4mat_ref ( int m, int n, int a[] );
int i4vec_red ( int n, int a[] );

