/* Author: John Burkardt
 * Link:
 * https://people.sc.fsu.edu/~jburkardt/cpp_src/row_echelon_integer/row_echelon_integer.html
 * License: The computer code and data files made available on this web page are
 * distributed under the GNU LGPL license.
 *          https://www.gnu.org/licenses/lgpl-3.0.en.html */

#include <cmath>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <iomanip>
#include <iostream>

using namespace std;

#include "row_echelon_integer.hpp"

//****************************************************************************80

int i4_gcd(int i, int j)

//****************************************************************************80
//
//  Purpose:
//
//    I4_GCD finds the greatest common divisor of two I4's.
//
//  Discussion:
//
//    Note that only the absolute values of I and J are
//    considered, so that the result is always nonnegative.
//
//    If I or J is 0, I4_GCD is returned as max ( 1, abs ( I ), abs ( J ) ).
//
//    If I and J have no common factor, I4_GCD is returned as 1.
//
//    Otherwise, using the Euclidean algorithm, I4_GCD is the
//    greatest common divisor of I and J.
//
//  Licensing:
//
//    This code is distributed under the GNU LGPL license.
//
//  Modified:
//
//    25 March 2004
//
//  Author:
//
//    John Burkardt
//
//  Parameters:
//
//    Input, int I, J, two numbers whose GCD is desired.
//
//    Output, int I4_GCD, the greatest common divisor of I and J.
//
{
  int p;
  int q;
  int r;
  //
  //  Return immediately if either I or J is zero.
  //
  if(i == 0) {
    q = i4_max(1, abs(j));
    return q;
  }
  else if(j == 0) {
    q = i4_max(1, abs(i));
    return q;
  }
  //
  //  Set IP to the larger of I and J, IQ to the smaller.
  //  This way, we can alter IP and IQ as we go.
  //
  p = i4_max(abs(i), abs(j));
  q = i4_min(abs(i), abs(j));
  //
  //  Carry out the Euclidean algorithm.
  //
  for(;;) {
    r = p % q;

    if(r == 0) { break; }
    p = q;
    q = r;
  }

  return q;
}
//****************************************************************************80

int i4_max(int i1, int i2)

//****************************************************************************80
//
//  Purpose:
//
//    I4_MAX returns the maximum of two I4's.
//
//  Licensing:
//
//    This code is distributed under the GNU LGPL license.
//
//  Modified:
//
//    13 October 1998
//
//  Author:
//
//    John Burkardt
//
//  Parameters:
//
//    Input, int I1, I2, are two integers to be compared.
//
//    Output, int I4_MAX, the larger of I1 and I2.
//
{
  int value;

  if(i2 < i1) { value = i1; }
  else {
    value = i2;
  }
  return value;
}
//****************************************************************************80

int i4_min(int i1, int i2)

//****************************************************************************80
//
//  Purpose:
//
//    I4_MIN returns the minimum of two I4's.
//
//  Licensing:
//
//    This code is distributed under the GNU LGPL license.
//
//  Modified:
//
//    13 October 1998
//
//  Author:
//
//    John Burkardt
//
//  Parameters:
//
//    Input, int I1, I2, two integers to be compared.
//
//    Output, int I4_MIN, the smaller of I1 and I2.
//
{
  int value;

  if(i1 < i2) { value = i1; }
  else {
    value = i2;
  }
  return value;
}
//****************************************************************************80

void i4mat_print(int m, int n, int a[], string title)

//****************************************************************************80
//
//  Purpose:
//
//    I4MAT_PRINT prints an I4MAT.
//
//  Discussion:
//
//    An I4MAT is an MxN array of I4's, stored by (I,J) -> [I+J*M].
//
//  Licensing:
//
//    This code is distributed under the GNU LGPL license.
//
//  Modified:
//
//    10 September 2009
//
//  Author:
//
//    John Burkardt
//
//  Parameters:
//
//    Input, int M, the number of rows in A.
//
//    Input, int N, the number of columns in A.
//
//    Input, int A[M*N], the M by N matrix.
//
//    Input, string TITLE, a title.
//
{
  i4mat_print_some(m, n, a, 1, 1, m, n, title);

  return;
}
//****************************************************************************80

void i4mat_print_some(int m, int n, int a[], int ilo, int jlo, int ihi, int jhi,
                      string title)

//****************************************************************************80
//
//  Purpose:
//
//    I4MAT_PRINT_SOME prints some of an I4MAT.
//
//  Discussion:
//
//    An I4MAT is an MxN array of I4's, stored by (I,J) -> [I+J*M].
//
//  Licensing:
//
//    This code is distributed under the GNU LGPL license.
//
//  Modified:
//
//    20 August 2010
//
//  Author:
//
//    John Burkardt
//
//  Parameters:
//
//    Input, int M, the number of rows of the matrix.
//    M must be positive.
//
//    Input, int N, the number of columns of the matrix.
//    N must be positive.
//
//    Input, int A[M*N], the matrix.
//
//    Input, int ILO, JLO, IHI, JHI, designate the first row and
//    column, and the last row and column to be printed.
//
//    Input, string TITLE, a title.
//
{
#define INCX 10

  int i;
  int i2hi;
  int i2lo;
  int j;
  int j2hi;
  int j2lo;

  cout << "\n";
  cout << title << "\n";

  if(m <= 0 || n <= 0) {
    cout << "\n";
    cout << "  (None)\n";
    return;
  }
  //
  //  Print the columns of the matrix, in strips of INCX.
  //
  for(j2lo = jlo; j2lo <= jhi; j2lo = j2lo + INCX) {
    j2hi = j2lo + INCX - 1;
    if(n < j2hi) { j2hi = n; }
    if(jhi < j2hi) { j2hi = jhi; }

    cout << "\n";
    //
    //  For each column J in the current range...
    //
    //  Write the header.
    //
    cout << "  Col:";
    for(j = j2lo; j <= j2hi; j++) { cout << "  " << setw(6) << j - 1; }
    cout << "\n";
    cout << "  Row\n";
    cout << "\n";
    //
    //  Determine the range of the rows in this strip.
    //
    if(1 < ilo) { i2lo = ilo; }
    else {
      i2lo = 1;
    }
    if(ihi < m) { i2hi = ihi; }
    else {
      i2hi = m;
    }

    for(i = i2lo; i <= i2hi; i++) {
      //
      //  Print out (up to INCX) entries in row I, that lie in the current
      //  strip.
      //
      cout << setw(5) << i - 1 << ":";
      for(j = j2lo; j <= j2hi; j++) {
        cout << "  " << setw(6) << a[i - 1 + (j - 1) * m];
      }
      cout << "\n";
    }
  }

  return;
#undef INCX
}
//****************************************************************************80

int i4mat_ref(int m, int n, int a[])

//****************************************************************************80
//
//  Purpose:
//
//    I4MAT_REF computes the integer row echelon form (IREF) of an I4MAT.
//
//  Discussion:
//
//    If a matrix A contains only integer entries, then when it is reduced
//    to row echelon form, it is likely that many entries will no longer
//    be integers, due to the elimination process.
//
//    In some cases, tiny arithmetic errors in this elimination process can
//    result in spurious, tiny nonzero values which can invalidate the
//    calculation, particular if the elimination is being done in an effort
//    to determine the rank of the matrix.  These serious errors can easily
//    occur in very small matrices, such as of size 7x10.
//
//    If we, instead, insist on using only integer operations on an integer
//    matrix, we can guarantee that tiny roundoff errors will not cause
//    such problems.  On the other hand, as the elimination process proceeds,
//    we may instead calculate integer matrix entries of increasingly
//    large, and then ultimately meaningless magnitude.  I imagine this is
//    likely to happen for moderate size matrices of order 50x50, say, but
//    this is a huge improvement over the unreliability of the real
//    arithmetic case.
//
//
//    Thus, we define "integer row echelon form" (IREF).
//
//
//    A matrix is in integer row echelon form if:
//
//    * The leading nonzero in each row is positive.
//
//    * Each row has no common factor greater than 1.
//
//    * The leading nonzero in each row occurs in a column to
//      the right of the leading nonzero in the previous row.
//
//    * Rows which are entirely zero occur last.
//
//  Example:
//
//    Input matrix:
//
//     1    3    0    2    6    3    1
//    -2   -6    0   -2   -8    3    1
//     3    9    0    0    6    6    2
//    -1   -3    0    1    0    9    3
//
//    Output matrix:
//
//     1    3    0    2    6    3    1
//     0    0    0    2    4    9    3
//     0    0    0    0    0    3    1
//     0    0    0    0    0    0    0
//
//  Licensing:
//
//    This code is distributed under the GNU LGPL license.
//
//  Modified:
//
//    26 August 2018
//
//  Author:
//
//    John Burkardt
//
//  Parameters:
//
//    Input, int M, N, the number of rows and columns of
//    the matrix A.
//
//    Input/output, int A[M*N].  On input, the matrix to be
//    analyzed.  On output, the IREF form of the matrix.
//
//    Output, int I4MAT_REF, the pseudo-determinant.
//
{
  int det;
  int i;
  int j;
  int lead;
  int r;
  int *row;
  int t;

  det = 1;
  lead = 0;

  row = new int[n];

  for(r = 0; r < m; r++) {
    if(n - 1 < lead) { break; }
    //
    //  Start I at row R, and search for nonzero pivot entry A(I,LEAD).
    //
    i = r;

    while(a[i + lead * m] == 0) {
      i = i + 1;
      //
      //  If reach last row, reset I to R, and increment LEAD.
      //
      if(m - 1 < i) {
        i = r;
        lead = lead + 1;
        //
        //  If reach last column, we can find no more pivots.
        //
        if(n - 1 < lead) {
          lead = -1;
          break;
        }
      }
    }

    if(lead < 0) { break; }
    //
    //  Move pivot I into row R.
    //
    if(i != r) {
      for(j = 0; j < n; j++) {
        t = a[i + j * m];
        a[i + j * m] = a[r + j * m];
        a[r + j * m] = t;
      }
    }
    //
    //  Ensure pivot is positive.
    //
    if(a[r + lead * m] < 0) {
      for(j = 0; j < n; j++) { a[r + j * m] = -a[r + j * m]; }
      det = -det;
    }
    //
    //  Update the pseudo-determinant.
    //
    det = det * a[r + lead * m];
    //
    //  Remove any common factor from row R.
    //
    for(j = 0; j < n; j++) { row[j] = a[r + j * m]; }
    i4vec_red(n, row);
    for(j = 0; j < n; j++) { a[r + j * m] = row[j]; }
    //
    //  Use a multiple of A(R,LEAD) to eliminate A(R+1:M,LEAD).
    //
    for(i = r + 1; i < m; i++) {
      t = a[i + lead * m];
      for(j = 0; j < n; j++) {
        a[i + j * m] = a[r + lead * m] * a[i + j * m] - t * a[r + j * m];
      }

      for(j = 0; j < n; j++) { row[j] = a[i + j * m]; }
      i4vec_red(n, row);
      for(j = 0; j < n; j++) { a[i + j * m] = row[j]; }
    }
    lead = lead + 1;
  }

  delete[] row;

  return det;
}
//****************************************************************************80

int i4vec_red(int n, int a[])

//****************************************************************************80
//
//  Purpose:
//
//    I4VEC_RED divides out common factors in an I4VEC.
//
//  Discussion:
//
//    An I4VEC is a vector of I4's.
//
//  Licensing:
//
//    This code is distributed under the GNU LGPL license.
//
//  Modified:
//
//    25 September 2005
//
//  Author:
//
//    John Burkardt
//
//  Parameters:
//
//    Input, int N, the number of entries in the vector.
//
//    Input/output, int A[N], the vector to be reduced.
//    On output, the entries have no common factor
//    greater than 1.
//
//    Output, int I4VEC_RED, the common factor that was divided out.
//
{
  int factor;
  int i;
  //
  //  Find the smallest nonzero value.
  //
  factor = 0;

  for(i = 0; i < n; i++) {
    if(a[i] != 0) {
      if(factor == 0) { factor = abs(a[i]); }
      else if(abs(a[i]) < factor) {
        factor = abs(a[i]);
      }
    }
  }

  if(factor == 0) { return factor; }
  //
  //  Find the greatest common factor of the entire vector.
  //
  for(i = 0; i < n; i++) { factor = i4_gcd(a[i], factor); }

  if(factor == 1) { return factor; }
  //
  //  Divide out the common factor.
  //
  for(i = 0; i < n; i++) { a[i] = a[i] / factor; }

  return factor;
}
//****************************************************************************80

