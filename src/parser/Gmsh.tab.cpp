/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.3"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Using locations.  */
#define YYLSP_NEEDED 0

/* Substitute the variable and function names.  */
#define yyparse gmsh_yyparse
#define yylex   gmsh_yylex
#define yyerror gmsh_yyerror
#define yylval  gmsh_yylval
#define yychar  gmsh_yychar
#define yydebug gmsh_yydebug
#define yynerrs gmsh_yynerrs


/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     tDOUBLE = 258,
     tSTRING = 259,
     tBIGSTR = 260,
     tEND = 261,
     tAFFECT = 262,
     tDOTS = 263,
     tSCOPE = 264,
     tPi = 265,
     tMPI_Rank = 266,
     tMPI_Size = 267,
     tEuclidean = 268,
     tCoordinates = 269,
     tTestLevel = 270,
     tExp = 271,
     tLog = 272,
     tLog10 = 273,
     tSqrt = 274,
     tSin = 275,
     tAsin = 276,
     tCos = 277,
     tAcos = 278,
     tTan = 279,
     tRand = 280,
     tStep = 281,
     tAtan = 282,
     tAtan2 = 283,
     tSinh = 284,
     tCosh = 285,
     tTanh = 286,
     tFabs = 287,
     tAbs = 288,
     tFloor = 289,
     tCeil = 290,
     tRound = 291,
     tMin = 292,
     tMax = 293,
     tFmod = 294,
     tModulo = 295,
     tHypot = 296,
     tList = 297,
     tLinSpace = 298,
     tLogSpace = 299,
     tListFromFile = 300,
     tCatenary = 301,
     tPrintf = 302,
     tError = 303,
     tWarning = 304,
     tStr = 305,
     tSprintf = 306,
     tStrCat = 307,
     tStrPrefix = 308,
     tStrRelative = 309,
     tStrReplace = 310,
     tAbsolutePath = 311,
     tDirName = 312,
     tStrSub = 313,
     tStrLen = 314,
     tFind = 315,
     tStrFind = 316,
     tStrCmp = 317,
     tStrChoice = 318,
     tUpperCase = 319,
     tLowerCase = 320,
     tLowerCaseIn = 321,
     tTextAttributes = 322,
     tBoundingBox = 323,
     tDraw = 324,
     tSetChanged = 325,
     tToday = 326,
     tFixRelativePath = 327,
     tCurrentDirectory = 328,
     tCurrentFileName = 329,
     tSyncModel = 330,
     tNewModel = 331,
     tMass = 332,
     tCenterOfMass = 333,
     tMatrixOfInertia = 334,
     tOnelabAction = 335,
     tOnelabRun = 336,
     tCodeName = 337,
     tCpu = 338,
     tMemory = 339,
     tTotalMemory = 340,
     tCreateTopology = 341,
     tCreateGeometry = 342,
     tClassifySurfaces = 343,
     tRenumberMeshNodes = 344,
     tRenumberMeshElements = 345,
     tCreateMeshEdges = 346,
     tCreateMeshFaces = 347,
     tDistanceFunction = 348,
     tDefineConstant = 349,
     tUndefineConstant = 350,
     tDefineNumber = 351,
     tDefineStruct = 352,
     tNameStruct = 353,
     tDimNameSpace = 354,
     tAppend = 355,
     tDefineString = 356,
     tSetNumber = 357,
     tSetTag = 358,
     tSetString = 359,
     tPoint = 360,
     tCircle = 361,
     tEllipse = 362,
     tCurve = 363,
     tSphere = 364,
     tPolarSphere = 365,
     tSurface = 366,
     tSpline = 367,
     tVolume = 368,
     tBox = 369,
     tCylinder = 370,
     tCone = 371,
     tTorus = 372,
     tEllipsoid = 373,
     tQuadric = 374,
     tShapeFromFile = 375,
     tRectangle = 376,
     tDisk = 377,
     tWire = 378,
     tGeoEntity = 379,
     tNormal = 380,
     tCurvature = 381,
     tCharacteristic = 382,
     tLength = 383,
     tParametric = 384,
     tElliptic = 385,
     tRefineMesh = 386,
     tRecombineMesh = 387,
     tAdaptMesh = 388,
     tTransformMesh = 389,
     tRelocateMesh = 390,
     tReorientMesh = 391,
     tSetFactory = 392,
     tThruSections = 393,
     tWedge = 394,
     tFillet = 395,
     tChamfer = 396,
     tPlane = 397,
     tRuled = 398,
     tTransfinite = 399,
     tPhysical = 400,
     tCompound = 401,
     tPeriodic = 402,
     tParent = 403,
     tUsing = 404,
     tPlugin = 405,
     tDegenerated = 406,
     tRecursive = 407,
     tSewing = 408,
     tRotate = 409,
     tTranslate = 410,
     tSymmetry = 411,
     tDilate = 412,
     tExtrude = 413,
     tAffine = 414,
     tClosest = 415,
     tBooleanUnion = 416,
     tBooleanIntersection = 417,
     tBooleanDifference = 418,
     tBooleanSection = 419,
     tBooleanFragments = 420,
     tThickSolid = 421,
     tRecombine = 422,
     tSmoother = 423,
     tSplit = 424,
     tDelete = 425,
     tCoherence = 426,
     tHealShapes = 427,
     tIntersect = 428,
     tMeshAlgorithm = 429,
     tReverseMesh = 430,
     tMeshSize = 431,
     tMeshSizeFromBoundary = 432,
     tLayers = 433,
     tScaleLast = 434,
     tHole = 435,
     tAlias = 436,
     tAliasWithOptions = 437,
     tCopyOptions = 438,
     tQuadTriAddVerts = 439,
     tQuadTriNoNewVerts = 440,
     tRecombLaterals = 441,
     tTransfQuadTri = 442,
     tText2D = 443,
     tText3D = 444,
     tInterpolationScheme = 445,
     tTime = 446,
     tCombine = 447,
     tBSpline = 448,
     tBezier = 449,
     tNurbs = 450,
     tNurbsOrder = 451,
     tNurbsKnots = 452,
     tColor = 453,
     tColorTable = 454,
     tFor = 455,
     tIn = 456,
     tEndFor = 457,
     tIf = 458,
     tElseIf = 459,
     tElse = 460,
     tEndIf = 461,
     tExit = 462,
     tAbort = 463,
     tField = 464,
     tReturn = 465,
     tCall = 466,
     tSlide = 467,
     tMacro = 468,
     tShow = 469,
     tHide = 470,
     tGetValue = 471,
     tGetStringValue = 472,
     tGetEnv = 473,
     tGetString = 474,
     tGetNumber = 475,
     tUnique = 476,
     tSetMaxTag = 477,
     tHomology = 478,
     tCohomology = 479,
     tBetti = 480,
     tExists = 481,
     tFileExists = 482,
     tGetForced = 483,
     tGetForcedStr = 484,
     tGMSH_MAJOR_VERSION = 485,
     tGMSH_MINOR_VERSION = 486,
     tGMSH_PATCH_VERSION = 487,
     tGmshExecutableName = 488,
     tSetPartition = 489,
     tNameToString = 490,
     tStringToName = 491,
     tUnsplitWindow = 492,
     tAFFECTDIVIDE = 493,
     tAFFECTTIMES = 494,
     tAFFECTMINUS = 495,
     tAFFECTPLUS = 496,
     tOR = 497,
     tAND = 498,
     tNOTEQUAL = 499,
     tEQUAL = 500,
     tGREATERGREATER = 501,
     tLESSLESS = 502,
     tGREATEROREQUAL = 503,
     tLESSOREQUAL = 504,
     UNARYPREC = 505,
     tMINUSMINUS = 506,
     tPLUSPLUS = 507,
     NOUSING = 508
   };
#endif
/* Tokens.  */
#define tDOUBLE 258
#define tSTRING 259
#define tBIGSTR 260
#define tEND 261
#define tAFFECT 262
#define tDOTS 263
#define tSCOPE 264
#define tPi 265
#define tMPI_Rank 266
#define tMPI_Size 267
#define tEuclidean 268
#define tCoordinates 269
#define tTestLevel 270
#define tExp 271
#define tLog 272
#define tLog10 273
#define tSqrt 274
#define tSin 275
#define tAsin 276
#define tCos 277
#define tAcos 278
#define tTan 279
#define tRand 280
#define tStep 281
#define tAtan 282
#define tAtan2 283
#define tSinh 284
#define tCosh 285
#define tTanh 286
#define tFabs 287
#define tAbs 288
#define tFloor 289
#define tCeil 290
#define tRound 291
#define tMin 292
#define tMax 293
#define tFmod 294
#define tModulo 295
#define tHypot 296
#define tList 297
#define tLinSpace 298
#define tLogSpace 299
#define tListFromFile 300
#define tCatenary 301
#define tPrintf 302
#define tError 303
#define tWarning 304
#define tStr 305
#define tSprintf 306
#define tStrCat 307
#define tStrPrefix 308
#define tStrRelative 309
#define tStrReplace 310
#define tAbsolutePath 311
#define tDirName 312
#define tStrSub 313
#define tStrLen 314
#define tFind 315
#define tStrFind 316
#define tStrCmp 317
#define tStrChoice 318
#define tUpperCase 319
#define tLowerCase 320
#define tLowerCaseIn 321
#define tTextAttributes 322
#define tBoundingBox 323
#define tDraw 324
#define tSetChanged 325
#define tToday 326
#define tFixRelativePath 327
#define tCurrentDirectory 328
#define tCurrentFileName 329
#define tSyncModel 330
#define tNewModel 331
#define tMass 332
#define tCenterOfMass 333
#define tMatrixOfInertia 334
#define tOnelabAction 335
#define tOnelabRun 336
#define tCodeName 337
#define tCpu 338
#define tMemory 339
#define tTotalMemory 340
#define tCreateTopology 341
#define tCreateGeometry 342
#define tClassifySurfaces 343
#define tRenumberMeshNodes 344
#define tRenumberMeshElements 345
#define tCreateMeshEdges 346
#define tCreateMeshFaces 347
#define tDistanceFunction 348
#define tDefineConstant 349
#define tUndefineConstant 350
#define tDefineNumber 351
#define tDefineStruct 352
#define tNameStruct 353
#define tDimNameSpace 354
#define tAppend 355
#define tDefineString 356
#define tSetNumber 357
#define tSetTag 358
#define tSetString 359
#define tPoint 360
#define tCircle 361
#define tEllipse 362
#define tCurve 363
#define tSphere 364
#define tPolarSphere 365
#define tSurface 366
#define tSpline 367
#define tVolume 368
#define tBox 369
#define tCylinder 370
#define tCone 371
#define tTorus 372
#define tEllipsoid 373
#define tQuadric 374
#define tShapeFromFile 375
#define tRectangle 376
#define tDisk 377
#define tWire 378
#define tGeoEntity 379
#define tNormal 380
#define tCurvature 381
#define tCharacteristic 382
#define tLength 383
#define tParametric 384
#define tElliptic 385
#define tRefineMesh 386
#define tRecombineMesh 387
#define tAdaptMesh 388
#define tTransformMesh 389
#define tRelocateMesh 390
#define tReorientMesh 391
#define tSetFactory 392
#define tThruSections 393
#define tWedge 394
#define tFillet 395
#define tChamfer 396
#define tPlane 397
#define tRuled 398
#define tTransfinite 399
#define tPhysical 400
#define tCompound 401
#define tPeriodic 402
#define tParent 403
#define tUsing 404
#define tPlugin 405
#define tDegenerated 406
#define tRecursive 407
#define tSewing 408
#define tRotate 409
#define tTranslate 410
#define tSymmetry 411
#define tDilate 412
#define tExtrude 413
#define tAffine 414
#define tClosest 415
#define tBooleanUnion 416
#define tBooleanIntersection 417
#define tBooleanDifference 418
#define tBooleanSection 419
#define tBooleanFragments 420
#define tThickSolid 421
#define tRecombine 422
#define tSmoother 423
#define tSplit 424
#define tDelete 425
#define tCoherence 426
#define tHealShapes 427
#define tIntersect 428
#define tMeshAlgorithm 429
#define tReverseMesh 430
#define tMeshSize 431
#define tMeshSizeFromBoundary 432
#define tLayers 433
#define tScaleLast 434
#define tHole 435
#define tAlias 436
#define tAliasWithOptions 437
#define tCopyOptions 438
#define tQuadTriAddVerts 439
#define tQuadTriNoNewVerts 440
#define tRecombLaterals 441
#define tTransfQuadTri 442
#define tText2D 443
#define tText3D 444
#define tInterpolationScheme 445
#define tTime 446
#define tCombine 447
#define tBSpline 448
#define tBezier 449
#define tNurbs 450
#define tNurbsOrder 451
#define tNurbsKnots 452
#define tColor 453
#define tColorTable 454
#define tFor 455
#define tIn 456
#define tEndFor 457
#define tIf 458
#define tElseIf 459
#define tElse 460
#define tEndIf 461
#define tExit 462
#define tAbort 463
#define tField 464
#define tReturn 465
#define tCall 466
#define tSlide 467
#define tMacro 468
#define tShow 469
#define tHide 470
#define tGetValue 471
#define tGetStringValue 472
#define tGetEnv 473
#define tGetString 474
#define tGetNumber 475
#define tUnique 476
#define tSetMaxTag 477
#define tHomology 478
#define tCohomology 479
#define tBetti 480
#define tExists 481
#define tFileExists 482
#define tGetForced 483
#define tGetForcedStr 484
#define tGMSH_MAJOR_VERSION 485
#define tGMSH_MINOR_VERSION 486
#define tGMSH_PATCH_VERSION 487
#define tGmshExecutableName 488
#define tSetPartition 489
#define tNameToString 490
#define tStringToName 491
#define tUnsplitWindow 492
#define tAFFECTDIVIDE 493
#define tAFFECTTIMES 494
#define tAFFECTMINUS 495
#define tAFFECTPLUS 496
#define tOR 497
#define tAND 498
#define tNOTEQUAL 499
#define tEQUAL 500
#define tGREATERGREATER 501
#define tLESSLESS 502
#define tGREATEROREQUAL 503
#define tLESSOREQUAL 504
#define UNARYPREC 505
#define tMINUSMINUS 506
#define tPLUSPLUS 507
#define NOUSING 508




/* Copy the first part of user declarations.  */
#line 1 "Gmsh.y"

// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <sstream>
#include <map>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include "GmshConfig.h"
#include "GmshMessage.h"
#include "fullMatrix.h"
#include "MallocUtils.h"
#include "ListUtils.h"
#include "TreeUtils.h"
#include "StringUtils.h"
#include "Numeric.h"
#include "Context.h"
#include "GModel.h"
#include "GModelIO_GEO.h"
#include "GModelIO_OCC.h"
#if defined(HAVE_DISCRETECAD)
#include "DiscreteCADModeler.h"
#endif
#include "GeoDefines.h"
#include "ExtrudeParams.h"
#include "Options.h"
#include "Parser.h"
#include "OpenFile.h"
#include "CommandLine.h"
#include "FunctionManager.h"
#include "ColorTable.h"
#include "OS.h"
#include "CreateFile.h"
#include "gmshSurface.h"
#include "fullMatrix.h"

#if defined(HAVE_MESH)
#include "Field.h"
#include "BackgroundMesh.h"
#include "HighOrder.h"
#include "meshGRegion.h"
#endif

#if defined(HAVE_POST)
#include "PView.h"
#include "PViewDataList.h"
#endif

#if defined(HAVE_PLUGINS)
#include "PluginManager.h"
#endif

#if defined(HAVE_OPENGL)
#include "drawContext.h"
#endif

#include "GuiListener.h"

#if defined(HAVE_POPPLER)
#include "gmshPopplerWrapper.h"
#endif

#define MAX_RECUR_TESTS 100
#define MAX_RECUR_LOOPS 100

// global parser variables
std::string gmsh_yyname;
int gmsh_yyerrorstate = 0;
int gmsh_yyviewindex = 0;
std::map<std::string, gmsh_yysymbol> gmsh_yysymbols;
std::map<std::string, std::vector<std::string> > gmsh_yystringsymbols;
std::string gmsh_yyfactory;
NameSpaces gmsh_yynamespaces;

// static parser variables (accessible only in this file)
#if defined(HAVE_POST)
static PViewDataList *ViewData = 0;
#endif
static std::vector<double> ViewCoord;
static std::vector<double> *ViewValueList = 0;
static std::vector<std::string> ViewStrings;
static std::vector<double> ViewTime;
static ExtrudeParams extr;
static gmshSurface *myGmshSurface = 0;
static int statusImbricatedTests[MAX_RECUR_TESTS];
static int ImbricatedLoop = 0, ImbricatedTest = 0;
static fpos_t yyposImbricatedLoopsTab[MAX_RECUR_LOOPS];
static int yylinenoImbricatedLoopsTab[MAX_RECUR_LOOPS];
static double LoopControlVariablesTab[MAX_RECUR_LOOPS][3];
static std::string LoopControlVariablesNameTab[MAX_RECUR_LOOPS];
static std::string struct_name, struct_namespace;
static int dim_entity;

static std::map<std::string, std::vector<double> > floatOptions;
static std::map<std::string, std::vector<std::string> > charOptions;
static int flag_Enum, member_ValMax;

void init_options(int member_ValMax_ = 0)
{
  floatOptions.clear(); charOptions.clear();
  flag_Enum = 0; member_ValMax = member_ValMax_;
}

// parser functions defined at the end of this file
void yyerror(const char *s);
void yymsg(int level, const char *fmt, ...);
char *strsave(char *ptr);
void skip(const char *skip, const char *until);
void skipTest(const char *skip, const char *until,
              const char *until2, int l_until2_sub, int *type_until2);
void assignVariable(const std::string &name, int index, int assignType,
                    double value);
void assignVariables(const std::string &name, List_T *indices, int assignType,
                     List_T *values);
void incrementVariable(const std::string &name, int index, double value);
int printListOfDouble(const char *format, List_T *list, std::string &buffer);
fullMatrix<double> ListOfListOfDouble2Matrix(List_T *list);
void ListOfDouble2Vector(List_T *list, std::vector<int> &v);
void ListOfDouble2Vector(List_T *list, std::vector<double> &v);
void ListOfShapes2VectorOfPairs(List_T *list, std::vector<std::pair<int, int> > &v);
void VectorOfPairs2ListOfShapes(const std::vector<std::pair<int, int> > &v, List_T *list);
void DiscreteShapeFromFile(const char *fileName, double angle,
                           double curveAngle, double tolerance,
                           List_T *shapes);
void addPeriodicEdge(int, int, const std::vector<double>&);
void addPeriodicFace(int, int, const std::map<int, int>&);
void addPeriodicFace(int, int, const std::vector<double>&);
void computeAffineTransformation(SPoint3&, SPoint3&, double, SPoint3&,
                                 std::vector<double>&);
void addEmbedded(int dim, std::vector<int> tags, int dim2, int tag2);
void removeEmbedded(const std::vector<std::pair<int, int> > &dimTags, int dim);
void getAllElementaryTags(int dim, List_T *in);
void getAllPhysicalTags(int dim, List_T *in);
void getElementaryTagsForPhysicalGroups(int dim, List_T *in, List_T *out);
void getElementaryTagsForPhysicalNames(int dim, List_T *in, List_T *out);
void getElementaryTagsInBoundingBox(int dim, double x1, double y1, double z1,
                                    double x2, double y2, double z2, List_T *out);
void getParentTags(int dim, List_T *in, List_T *out);
void getBoundingBox(int dim, List_T *in, List_T *out);
void setVisibility(int dim, int visible, bool recursive);
void setVisibility(const std::vector<std::pair<int, int> > &dimTags, int visible,
                   bool recursive);
void setColor(const std::vector<std::pair<int, int> > &dimTags, unsigned int val,
              bool recursive);

double treat_Struct_FullName_Float
  (char* c1, char* c2, int type_var = 1, int index = 0,
   double val_default = 0., int type_treat = 0);
double treat_Struct_FullName_dot_tSTRING_Float
  (char* c1, char* c2, char* c3, int index = 0,
   double val_default = 0., int type_treat = 0);
List_T * treat_Struct_FullName_dot_tSTRING_ListOfFloat
  (char* c1, char* c2, char* c3);
int treat_Struct_FullName_dot_tSTRING_Float_getDim
  (char* c1, char* c2, char* c3);
char* treat_Struct_FullName_String
  (char* c1, char* c2, int type_var = 1, int index = 0,
   char* val_default = nullptr, int type_treat = 0);
char* treat_Struct_FullName_dot_tSTRING_String
  (char* c1, char* c2, char* c3, int index = 0,
   char* val_default = nullptr, int type_treat = 0);
List_T * treat_Struct_FullName_dot_tSTRING_ListOfString
  (char* c1, char* c2, char* c3);

struct doubleXstring{
  double d;
  char *s;
};

#if defined(HAVE_DISCRETECAD)
// the discrete CAD modeler, if it is the factory
static DiscreteCAD_Internals *discreteFactory()
{
  return gmsh_yyfactory == "Discrete" ?
    GModel::current()->getDiscreteCADInternals() : nullptr;
}
#endif

// synchronize the CAD kernels that changed with the model: OpenCASCADE and
// the discrete CAD modeler, then (unless geo is false) the built-in kernel
static void syncCAD(bool geo = true)
{
  GModel *m = GModel::current();
  if(m->getOCCInternals() && m->getOCCInternals()->getChanged())
    m->getOCCInternals()->synchronize(m);
  m->synchronizeDiscreteCADInternals();
  if(geo && m->getGEOInternals()->getChanged())
    m->getGEOInternals()->synchronize(m);
}

// the QuadTri structured/unstructured coupling was removed in Gmsh 5: the
// default 3D mesh algorithm makes the interface conformal with pyramids
// the result of an extrusion, in the list of its input shapes
static List_T *extrudeOutput(bool r, List_T *shapes,
                             const std::vector<std::pair<int, int> > &out)
{
  if(!r) yymsg(0, "Could not extrude shapes");
  List_Reset(shapes);
  VectorOfPairs2ListOfShapes(out, shapes);
  return shapes;
}

static void quadTriIgnored()
{
  static bool done = false;
  if(done) return;
  done = true;
  yymsg(1, "QuadTriAddVerts, QuadTriNoNewVerts and TransfQuadTri are ignored "
        "since Gmsh 5: structured and unstructured volumes are connected by "
        "pyramids");
}

// the center of the sphere of a built-in surface filling: {-2, center} for
// "In Sphere", or a single point (as "In Sphere" was parsed before)
static int surfaceSphereCenter(List_T *constraints)
{
  double d;
  int n = List_Nbr(constraints);
  if(n == 2) {
    List_Read(constraints, 0, &d);
    if(d != -2) return -1;
    List_Read(constraints, 1, &d);
    return (int)d;
  }
  if(n == 1) {
    List_Read(constraints, 0, &d);
    return (int)d;
  }
  return -1;
}



/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif

#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 237 "Gmsh.y"
{
  char *c;
  int i;
  unsigned int u;
  double d;
  double v[5];
  Shape s;
  List_T *l;
  struct TwoChar c2;
}
/* Line 193 of yacc.c.  */
#line 857 "Gmsh.tab.cpp"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif



/* Copy the second part of user declarations.  */


/* Line 216 of yacc.c.  */
#line 870 "Gmsh.tab.cpp"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int i)
#else
static int
YYID (i)
    int i;
#endif
{
  return i;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss;
  YYSTYPE yyvs;
  };

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack)					\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack, Stack, yysize);				\
	Stack = &yyptr->Stack;						\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  5
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   18088

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  276
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  118
/* YYNRULES -- Number of rules.  */
#define YYNRULES  654
/* YYNRULES -- Number of states.  */
#define YYNSTATES  2276

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   508

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint16 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,   260,     2,   272,     2,   257,   259,     2,
     265,   266,   255,   253,   275,   254,   271,   256,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     247,     2,   248,   242,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,   267,     2,   268,   264,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,   269,   258,   270,   273,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,   118,   119,   120,   121,   122,   123,   124,
     125,   126,   127,   128,   129,   130,   131,   132,   133,   134,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,   163,   164,
     165,   166,   167,   168,   169,   170,   171,   172,   173,   174,
     175,   176,   177,   178,   179,   180,   181,   182,   183,   184,
     185,   186,   187,   188,   189,   190,   191,   192,   193,   194,
     195,   196,   197,   198,   199,   200,   201,   202,   203,   204,
     205,   206,   207,   208,   209,   210,   211,   212,   213,   214,
     215,   216,   217,   218,   219,   220,   221,   222,   223,   224,
     225,   226,   227,   228,   229,   230,   231,   232,   233,   234,
     235,   236,   237,   238,   239,   240,   241,   243,   244,   245,
     246,   249,   250,   251,   252,   261,   262,   263,   274
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     5,     8,     9,    12,    14,    16,    18,
      24,    26,    28,    30,    32,    34,    36,    38,    40,    42,
      44,    46,    48,    50,    52,    54,    56,    58,    64,    70,
      76,    84,    92,   100,   108,   118,   125,   132,   139,   148,
     149,   152,   155,   158,   161,   164,   167,   169,   173,   175,
     179,   180,   181,   192,   194,   198,   199,   213,   215,   219,
     220,   236,   245,   260,   261,   268,   270,   272,   274,   276,
     278,   280,   282,   284,   286,   288,   290,   292,   294,   296,
     298,   300,   302,   308,   314,   317,   325,   333,   338,   342,
     349,   359,   367,   374,   382,   389,   394,   403,   413,   423,
     430,   440,   447,   457,   463,   472,   481,   493,   500,   510,
     516,   524,   534,   544,   554,   562,   572,   582,   583,   585,
     586,   590,   596,   597,   607,   608,   620,   626,   627,   637,
     638,   642,   646,   652,   658,   659,   662,   663,   665,   667,
     671,   674,   677,   680,   683,   685,   690,   693,   696,   697,
     700,   702,   706,   709,   712,   715,   718,   721,   723,   725,
     729,   730,   736,   742,   748,   749,   752,   753,   756,   764,
     772,   780,   791,   802,   811,   820,   828,   836,   848,   856,
     865,   874,   883,   893,   902,   911,   915,   920,   931,   939,
     947,   955,   963,   971,   979,   987,   995,  1003,  1011,  1021,
    1029,  1037,  1046,  1055,  1068,  1069,  1079,  1081,  1083,  1085,
    1087,  1092,  1094,  1096,  1098,  1103,  1105,  1107,  1112,  1114,
    1116,  1118,  1123,  1129,  1141,  1147,  1157,  1167,  1175,  1183,
    1188,  1198,  1209,  1219,  1221,  1223,  1224,  1227,  1234,  1242,
    1250,  1258,  1265,  1273,  1278,  1284,  1290,  1297,  1304,  1308,
    1313,  1317,  1323,  1330,  1336,  1341,  1345,  1350,  1354,  1359,
    1365,  1370,  1376,  1380,  1386,  1394,  1402,  1406,  1409,  1417,
    1421,  1424,  1428,  1431,  1434,  1437,  1440,  1456,  1459,  1462,
    1470,  1473,  1483,  1495,  1498,  1503,  1506,  1509,  1512,  1515,
    1518,  1521,  1527,  1536,  1548,  1555,  1564,  1573,  1584,  1586,
    1589,  1592,  1594,  1598,  1602,  1607,  1612,  1614,  1616,  1617,
    1625,  1626,  1640,  1641,  1657,  1658,  1666,  1676,  1686,  1689,
    1693,  1704,  1718,  1719,  1725,  1731,  1733,  1736,  1737,  1739,
    1745,  1753,  1756,  1759,  1763,  1766,  1770,  1780,  1787,  1789,
    1791,  1793,  1795,  1797,  1798,  1801,  1805,  1809,  1814,  1824,
    1829,  1836,  1845,  1856,  1871,  1872,  1876,  1877,  1879,  1881,
    1883,  1884,  1887,  1888,  1891,  1892,  1895,  1901,  1908,  1916,
    1923,  1929,  1936,  1940,  1949,  1956,  1965,  1974,  1980,  1985,
    1992,  2004,  2016,  2035,  2054,  2067,  2080,  2093,  2104,  2109,
    2114,  2119,  2124,  2129,  2136,  2139,  2143,  2150,  2153,  2155,
    2157,  2159,  2162,  2168,  2176,  2187,  2189,  2193,  2196,  2199,
    2202,  2206,  2210,  2214,  2218,  2222,  2226,  2230,  2234,  2238,
    2242,  2246,  2250,  2254,  2258,  2262,  2266,  2270,  2274,  2280,
    2285,  2290,  2295,  2300,  2305,  2310,  2315,  2320,  2325,  2330,
    2335,  2342,  2347,  2352,  2357,  2362,  2367,  2372,  2377,  2382,
    2389,  2396,  2403,  2408,  2415,  2422,  2424,  2426,  2428,  2430,
    2432,  2434,  2436,  2438,  2440,  2442,  2444,  2445,  2452,  2454,
    2459,  2466,  2468,  2473,  2478,  2483,  2490,  2496,  2504,  2513,
    2524,  2529,  2534,  2541,  2546,  2550,  2553,  2559,  2565,  2569,
    2575,  2582,  2591,  2598,  2607,  2614,  2619,  2627,  2634,  2641,
    2648,  2653,  2660,  2665,  2666,  2669,  2670,  2673,  2674,  2682,
    2684,  2688,  2690,  2693,  2694,  2698,  2700,  2703,  2706,  2710,
    2714,  2726,  2736,  2744,  2752,  2754,  2758,  2760,  2762,  2765,
    2769,  2774,  2780,  2783,  2787,  2792,  2794,  2798,  2800,  2803,
    2807,  2811,  2817,  2822,  2827,  2830,  2835,  2838,  2842,  2848,
    2852,  2857,  2863,  2869,  2875,  2881,  2888,  2900,  2912,  2922,
    2933,  2939,  2941,  2943,  2945,  2949,  2955,  2963,  2968,  2973,
    2978,  2985,  2992,  3001,  3010,  3015,  3030,  3035,  3040,  3042,
    3044,  3048,  3052,  3054,  3058,  3068,  3076,  3078,  3084,  3088,
    3095,  3097,  3101,  3103,  3105,  3110,  3115,  3119,  3125,  3132,
    3141,  3148,  3153,  3159,  3161,  3166,  3168,  3170,  3172,  3174,
    3179,  3186,  3191,  3198,  3204,  3212,  3217,  3222,  3227,  3236,
    3241,  3246,  3251,  3256,  3265,  3274,  3281,  3286,  3293,  3298,
    3300,  3302,  3307,  3312,  3313,  3320,  3325,  3328,  3333,  3338,
    3340,  3342,  3346,  3348,  3350,  3354,  3358,  3362,  3368,  3376,
    3382,  3388,  3397,  3399,  3401
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int16 yyrhs[] =
{
     277,     0,    -1,   278,    -1,     1,     6,    -1,    -1,   278,
     279,    -1,   281,    -1,   282,    -1,   303,    -1,   137,   265,
     383,   266,     6,    -1,   322,    -1,   328,    -1,   331,    -1,
     332,    -1,   333,    -1,   334,    -1,   338,    -1,   349,    -1,
     350,    -1,   357,    -1,   358,    -1,   337,    -1,   336,    -1,
     335,    -1,   360,    -1,   248,    -1,   249,    -1,    47,   265,
     383,   266,     6,    -1,    49,   265,   383,   266,     6,    -1,
      48,   265,   383,   266,     6,    -1,    47,   265,   383,   266,
     280,   383,     6,    -1,    47,   265,   383,   275,   378,   266,
       6,    -1,    49,   265,   383,   275,   378,   266,     6,    -1,
      48,   265,   383,   275,   378,   266,     6,    -1,    47,   265,
     383,   275,   378,   266,   280,   383,     6,    -1,   393,   383,
     269,   283,   270,     6,    -1,   181,     4,   267,   361,   268,
       6,    -1,   182,     4,   267,   361,   268,     6,    -1,   183,
       4,   267,   361,   275,   361,   268,     6,    -1,    -1,   283,
     286,    -1,   283,   290,    -1,   283,   293,    -1,   283,   295,
      -1,   283,   296,    -1,   283,   337,    -1,   361,    -1,   284,
     275,   361,    -1,   361,    -1,   285,   275,   361,    -1,    -1,
      -1,     4,   287,   265,   284,   266,   288,   269,   285,   270,
       6,    -1,   383,    -1,   289,   275,   383,    -1,    -1,   188,
     265,   361,   275,   361,   275,   361,   266,   291,   269,   289,
     270,     6,    -1,   383,    -1,   292,   275,   383,    -1,    -1,
     189,   265,   361,   275,   361,   275,   361,   275,   361,   266,
     294,   269,   292,   270,     6,    -1,   190,   269,   373,   270,
     269,   373,   270,     6,    -1,   190,   269,   373,   270,   269,
     373,   270,   269,   373,   270,   269,   373,   270,     6,    -1,
      -1,   191,   297,   269,   285,   270,     6,    -1,     7,    -1,
     241,    -1,   240,    -1,   239,    -1,   238,    -1,   263,    -1,
     262,    -1,   265,    -1,   267,    -1,   266,    -1,   268,    -1,
       4,    -1,    37,    -1,    38,    -1,    26,    -1,   114,    -1,
     115,    -1,    94,   267,   305,   268,     6,    -1,    95,   267,
     309,   268,     6,    -1,   366,     6,    -1,   102,   300,   384,
     275,   361,   301,     6,    -1,   104,   300,   384,   275,   384,
     301,     6,    -1,   393,   298,   374,     6,    -1,   393,   299,
       6,    -1,   393,   300,   301,   298,   374,     6,    -1,   393,
     300,   269,   378,   270,   301,   298,   374,     6,    -1,   393,
     267,   361,   268,   298,   361,     6,    -1,   393,   267,   361,
     268,   299,     6,    -1,   393,   265,   361,   266,   298,   361,
       6,    -1,   393,   265,   361,   266,   299,     6,    -1,   393,
       7,   384,     6,    -1,   393,   300,   301,     7,    50,   300,
     301,     6,    -1,   393,   300,   301,     7,    50,   300,   388,
     301,     6,    -1,   393,   300,   301,   241,    50,   300,   388,
     301,     6,    -1,   393,   271,   302,     7,   384,     6,    -1,
     393,   267,   361,   268,   271,   302,     7,   384,     6,    -1,
     393,   271,   302,   298,   361,     6,    -1,   393,   267,   361,
     268,   271,   302,   298,   361,     6,    -1,   393,   271,   302,
     299,     6,    -1,   393,   267,   361,   268,   271,   302,   299,
       6,    -1,   393,   271,   198,   271,   302,     7,   380,     6,
      -1,   393,   267,   361,   268,   271,   198,   271,   302,     7,
     380,     6,    -1,   393,   271,   199,     7,   381,     6,    -1,
     393,   267,   361,   268,   271,   199,     7,   381,     6,    -1,
     393,   209,     7,   374,     6,    -1,   209,   267,   361,   268,
       7,   302,     6,    -1,   209,   267,   361,   268,   271,   302,
       7,   361,     6,    -1,   209,   267,   361,   268,   271,   302,
       7,   384,     6,    -1,   209,   267,   361,   268,   271,   302,
       7,   375,     6,    -1,   209,   267,   361,   268,   271,   302,
       6,    -1,   150,   265,     4,   266,   271,   302,     7,   374,
       6,    -1,   150,   265,     4,   266,   271,   302,     7,   384,
       6,    -1,    -1,   275,    -1,    -1,   305,   304,   393,    -1,
     305,   304,   393,     7,   361,    -1,    -1,   305,   304,   393,
       7,   269,   374,   306,   311,   270,    -1,    -1,   305,   304,
     393,   300,   301,     7,   269,   374,   307,   311,   270,    -1,
     305,   304,   393,     7,   384,    -1,    -1,   305,   304,   393,
       7,   269,   384,   308,   315,   270,    -1,    -1,   309,   304,
     383,    -1,   361,     7,   384,    -1,   310,   275,   361,     7,
     384,    -1,   377,     7,   393,   265,   266,    -1,    -1,   275,
     313,    -1,    -1,   313,    -1,   314,    -1,   313,   275,   314,
      -1,     4,   374,    -1,    37,   361,    -1,    38,   361,    -1,
      26,   361,    -1,     4,    -1,     4,   269,   310,   270,    -1,
       4,   384,    -1,     4,   387,    -1,    -1,   275,   316,    -1,
     317,    -1,   316,   275,   317,    -1,     4,   361,    -1,     4,
     384,    -1,   213,   384,    -1,     4,   389,    -1,     4,   387,
      -1,   361,    -1,   384,    -1,   384,   275,   361,    -1,    -1,
     201,   109,   269,   361,   270,    -1,   149,   105,   269,   378,
     270,    -1,   149,   124,   269,   378,   270,    -1,    -1,   142,
     371,    -1,    -1,   149,   153,    -1,   105,   265,   361,   266,
       7,   371,     6,    -1,   108,   265,   361,   266,     7,   374,
       6,    -1,   112,   265,   361,   266,     7,   374,     6,    -1,
     146,   112,   265,   361,   266,     7,   374,   149,   361,     6,
      -1,   146,   193,   265,   361,   266,     7,   374,   149,   361,
       6,    -1,   106,   265,   361,   266,     7,   374,   320,     6,
      -1,   107,   265,   361,   266,     7,   374,   320,     6,    -1,
     193,   265,   361,   266,     7,   374,     6,    -1,   194,   265,
     361,   266,     7,   374,     6,    -1,   195,   265,   361,   266,
       7,   374,   197,   374,   196,   361,     6,    -1,   123,   265,
     361,   266,     7,   374,     6,    -1,   108,     4,   265,   361,
     266,     7,   374,     6,    -1,   142,   111,   265,   361,   266,
       7,   374,     6,    -1,   111,   265,   361,   266,     7,   374,
     319,     6,    -1,   143,   111,   265,   361,   266,     7,   374,
     319,     6,    -1,   193,   111,   265,   361,   266,     7,   374,
       6,    -1,   194,   111,   265,   361,   266,     7,   374,     6,
      -1,    13,    14,     6,    -1,    14,   111,   361,     6,    -1,
     129,   111,   265,   361,   266,     7,     5,     5,     5,     6,
      -1,   109,   265,   361,   266,     7,   374,     6,    -1,   110,
     265,   361,   266,     7,   374,     6,    -1,   114,   265,   361,
     266,     7,   374,     6,    -1,   117,   265,   361,   266,     7,
     374,     6,    -1,   121,   265,   361,   266,     7,   374,     6,
      -1,   122,   265,   361,   266,     7,   374,     6,    -1,   115,
     265,   361,   266,     7,   374,     6,    -1,   116,   265,   361,
     266,     7,   374,     6,    -1,   139,   265,   361,   266,     7,
     374,     6,    -1,   166,   265,   361,   266,     7,   374,     6,
      -1,   111,     4,   265,   361,   266,     7,   374,   321,     6,
      -1,   113,   265,   361,   266,     7,   374,     6,    -1,   138,
     265,   361,   266,     7,   374,     6,    -1,   143,   138,   265,
     361,   266,     7,   374,     6,    -1,   146,   325,   265,   361,
     266,     7,   374,     6,    -1,   146,   325,   265,   361,   266,
       7,   374,     4,   269,   373,   270,     6,    -1,    -1,   145,
     324,   323,   265,   318,   266,   298,   374,     6,    -1,   105,
      -1,   108,    -1,   111,    -1,   113,    -1,   124,   269,   361,
     270,    -1,   108,    -1,   111,    -1,   113,    -1,   124,   269,
     361,   270,    -1,   108,    -1,   111,    -1,   124,   269,   361,
     270,    -1,   105,    -1,   108,    -1,   111,    -1,   124,   269,
     361,   270,    -1,   155,   371,   269,   329,   270,    -1,   154,
     269,   371,   275,   371,   275,   361,   270,   269,   329,   270,
      -1,   156,   371,   269,   329,   270,    -1,   157,   269,   371,
     275,   361,   270,   269,   329,   270,    -1,   157,   269,   371,
     275,   371,   270,   269,   329,   270,    -1,   159,   269,   378,
     270,   269,   329,   270,    -1,   160,   269,   378,   270,   269,
     329,   270,    -1,     4,   269,   329,   270,    -1,   173,   108,
     269,   378,   270,   111,   269,   361,   270,    -1,   169,   108,
     269,   361,   270,   105,   269,   378,   270,     6,    -1,   169,
     108,   265,   361,   266,   269,   378,   270,     6,    -1,   330,
      -1,   328,    -1,    -1,   330,   322,    -1,   330,   324,   269,
     378,   270,     6,    -1,   330,   145,   324,   269,   378,   270,
       6,    -1,   330,   145,   324,   269,   379,   270,     6,    -1,
     330,   148,   324,   269,   378,   270,     6,    -1,   330,   324,
     269,     8,   270,     6,    -1,   330,   145,   324,   269,     8,
     270,     6,    -1,   170,   269,   330,   270,    -1,   152,   170,
     269,   330,   270,    -1,   170,     4,   269,   330,   270,    -1,
     170,   209,   267,   361,   268,     6,    -1,   170,     4,   267,
     361,   268,     6,    -1,   170,   393,     6,    -1,   170,     4,
       4,     6,    -1,   170,    97,     6,    -1,   198,   380,   269,
     330,   270,    -1,   152,   198,   380,   269,   330,   270,    -1,
     234,   361,   269,   330,   270,    -1,   214,   269,     8,   270,
      -1,   214,     5,     6,    -1,   215,   269,     8,   270,    -1,
     215,     5,     6,    -1,   214,   269,   330,   270,    -1,   152,
     214,   269,   330,   270,    -1,   215,   269,   330,   270,    -1,
     152,   215,   269,   330,   270,    -1,   393,   384,     6,    -1,
      81,   265,   390,   266,     6,    -1,   393,   393,   267,   361,
     268,   383,     6,    -1,   393,   393,   393,   267,   361,   268,
       6,    -1,   393,   361,     6,    -1,   237,     6,    -1,   150,
     265,     4,   266,   271,     4,     6,    -1,   192,     4,     6,
      -1,   207,     6,    -1,   207,   361,     6,    -1,   208,     6,
      -1,    75,     6,    -1,    76,     6,    -1,    68,     6,    -1,
      68,   269,   361,   275,   361,   275,   361,   275,   361,   275,
     361,   275,   361,   270,     6,    -1,    69,     6,    -1,    70,
       6,    -1,    86,   269,   361,   275,   361,   270,     6,    -1,
      86,     6,    -1,    88,   269,   361,   275,   361,   275,   361,
     270,     6,    -1,    88,   269,   361,   275,   361,   275,   361,
     275,   361,   270,     6,    -1,    87,     6,    -1,    87,   269,
     330,   270,    -1,    89,     6,    -1,    90,     6,    -1,    91,
       6,    -1,    92,     6,    -1,   131,     6,    -1,   132,     6,
      -1,   134,   269,   378,   270,     6,    -1,   134,   269,   378,
     270,   269,   329,   270,     6,    -1,   212,   265,   269,   378,
     270,   275,   384,   275,   384,   266,     6,    -1,   200,   265,
     361,     8,   361,   266,    -1,   200,   265,   361,     8,   361,
       8,   361,   266,    -1,   200,     4,   201,   269,   361,     8,
     361,   270,    -1,   200,     4,   201,   269,   361,     8,   361,
       8,   361,   270,    -1,   202,    -1,   213,     4,    -1,   213,
     384,    -1,   210,    -1,   211,   393,     6,    -1,   211,   384,
       6,    -1,   203,   265,   361,   266,    -1,   204,   265,   361,
     266,    -1,   205,    -1,   206,    -1,    -1,   158,   371,   269,
     330,   339,   345,   270,    -1,    -1,   158,   269,   371,   275,
     371,   275,   361,   270,   269,   330,   340,   345,   270,    -1,
      -1,   158,   269,   371,   275,   371,   275,   371,   275,   361,
     270,   269,   330,   341,   345,   270,    -1,    -1,   158,   269,
     330,   342,   344,   270,   343,    -1,   158,   269,   330,   270,
     149,   125,   269,   361,   270,    -1,   158,   269,   330,   270,
     149,   123,   269,   361,   270,    -1,   138,   374,    -1,   143,
     138,   374,    -1,   140,   269,   378,   270,   269,   378,   270,
     269,   378,   270,    -1,   141,   269,   378,   270,   269,   378,
     270,   269,   378,   270,   269,   378,   270,    -1,    -1,   149,
     123,   269,   361,   270,    -1,   149,   125,   269,   361,   270,
      -1,   346,    -1,   344,   346,    -1,    -1,   344,    -1,   178,
     269,   361,   270,     6,    -1,   178,   269,   374,   275,   374,
     270,     6,    -1,   179,     6,    -1,   167,     6,    -1,   167,
     361,     6,    -1,   353,     6,    -1,   353,   186,     6,    -1,
     180,   265,   361,   266,     7,   374,   149,   361,     6,    -1,
     149,     4,   267,   361,   268,     6,    -1,   161,    -1,   162,
      -1,   163,    -1,   164,    -1,   165,    -1,    -1,   170,     6,
      -1,   152,   170,     6,    -1,   170,   361,     6,    -1,   152,
     170,   361,     6,    -1,   347,   269,   330,   348,   270,   269,
     330,   348,   270,    -1,   120,   265,   383,   266,    -1,   120,
     265,   383,   275,   361,   266,    -1,   120,   265,   383,   275,
     361,   275,   361,   266,    -1,   120,   265,   383,   275,   361,
     275,   361,   275,   361,   266,    -1,   347,   265,   361,   266,
       7,   269,   330,   348,   270,   269,   330,   348,   270,     6,
      -1,    -1,   149,     4,   361,    -1,    -1,     4,    -1,   184,
      -1,   185,    -1,    -1,     7,   374,    -1,    -1,     7,   361,
      -1,    -1,   159,   374,    -1,   176,   376,     7,   361,     6,
      -1,   127,   128,   376,     7,   361,     6,    -1,   144,   108,
     376,     7,   361,   351,     6,    -1,   144,   111,   376,   354,
     352,     6,    -1,   144,   113,   376,   354,     6,    -1,   144,
     269,   330,   270,   354,     6,    -1,   187,   376,     6,    -1,
     103,   324,   265,   361,   275,   361,   266,     6,    -1,   222,
     324,   265,   361,   266,     6,    -1,   174,   111,   269,   378,
     270,     7,   361,     6,    -1,   177,   111,   269,   378,   270,
       7,   361,     6,    -1,   167,   111,   376,   355,     6,    -1,
     167,   113,   376,     6,    -1,   168,   111,   376,     7,   361,
       6,    -1,   147,   108,   269,   378,   270,     7,   269,   378,
     270,   356,     6,    -1,   147,   111,   269,   378,   270,     7,
     269,   378,   270,   356,     6,    -1,   147,   108,   269,   378,
     270,     7,   269,   378,   270,   154,   269,   371,   275,   371,
     275,   361,   270,     6,    -1,   147,   111,   269,   378,   270,
       7,   269,   378,   270,   154,   269,   371,   275,   371,   275,
     361,   270,     6,    -1,   147,   108,   269,   378,   270,     7,
     269,   378,   270,   155,   371,     6,    -1,   147,   111,   269,
     378,   270,     7,   269,   378,   270,   155,   371,     6,    -1,
     147,   111,   361,   269,   378,   270,     7,   361,   269,   378,
     270,     6,    -1,   324,   269,   378,   270,   201,   324,   269,
     361,   270,     6,    -1,   175,   326,   376,     6,    -1,   135,
     327,   376,     6,    -1,   136,   113,   374,     6,    -1,   151,
     108,   374,     6,    -1,   146,   325,   374,     6,    -1,   146,
     325,   374,   174,   361,     6,    -1,   171,     6,    -1,   171,
       4,     6,    -1,   171,   105,   269,   378,   270,     6,    -1,
     172,     6,    -1,   223,    -1,   224,    -1,   225,    -1,   359,
       6,    -1,   359,   269,   374,   270,     6,    -1,   359,   269,
     374,   275,   374,   270,     6,    -1,   359,   265,   374,   266,
     269,   374,   275,   374,   270,     6,    -1,   362,    -1,   265,
     361,   266,    -1,   254,   361,    -1,   253,   361,    -1,   260,
     361,    -1,   361,   254,   361,    -1,   361,   253,   361,    -1,
     361,   255,   361,    -1,   361,   256,   361,    -1,   361,   258,
     361,    -1,   361,   259,   361,    -1,   361,   257,   361,    -1,
     361,   264,   361,    -1,   361,   247,   361,    -1,   361,   248,
     361,    -1,   361,   252,   361,    -1,   361,   251,   361,    -1,
     361,   246,   361,    -1,   361,   245,   361,    -1,   361,   244,
     361,    -1,   361,   243,   361,    -1,   361,   249,   361,    -1,
     361,   250,   361,    -1,   361,   242,   361,     8,   361,    -1,
      26,   300,   361,   301,    -1,    16,   300,   361,   301,    -1,
      17,   300,   361,   301,    -1,    18,   300,   361,   301,    -1,
      19,   300,   361,   301,    -1,    20,   300,   361,   301,    -1,
      21,   300,   361,   301,    -1,    22,   300,   361,   301,    -1,
      23,   300,   361,   301,    -1,    24,   300,   361,   301,    -1,
      27,   300,   361,   301,    -1,    28,   300,   361,   275,   361,
     301,    -1,    29,   300,   361,   301,    -1,    30,   300,   361,
     301,    -1,    31,   300,   361,   301,    -1,    32,   300,   361,
     301,    -1,    33,   300,   361,   301,    -1,    34,   300,   361,
     301,    -1,    35,   300,   361,   301,    -1,    36,   300,   361,
     301,    -1,    39,   300,   361,   275,   361,   301,    -1,    40,
     300,   361,   275,   361,   301,    -1,    41,   300,   361,   275,
     361,   301,    -1,    25,   300,   361,   301,    -1,    38,   300,
     361,   275,   361,   301,    -1,    37,   300,   361,   275,   361,
     301,    -1,     3,    -1,    10,    -1,    15,    -1,    11,    -1,
      12,    -1,   230,    -1,   231,    -1,   232,    -1,    83,    -1,
      84,    -1,    85,    -1,    -1,    96,   300,   361,   363,   311,
     301,    -1,   366,    -1,   220,   300,   383,   301,    -1,   220,
     300,   383,   275,   361,   301,    -1,   368,    -1,   393,   267,
     361,   268,    -1,   393,   265,   361,   266,    -1,   226,   265,
     368,   266,    -1,   226,   265,   368,   271,   302,   266,    -1,
     228,   265,   368,   364,   266,    -1,   228,   265,   368,   271,
     302,   364,   266,    -1,   228,   265,   368,   300,   361,   301,
     364,   266,    -1,   228,   265,   368,   271,   302,   300,   361,
     301,   364,   266,    -1,   227,   265,   384,   266,    -1,   272,
     393,   300,   301,    -1,   272,   368,   271,   302,   300,   301,
      -1,    99,   300,   393,   301,    -1,    99,   300,   301,    -1,
     393,   299,    -1,   393,   267,   361,   268,   299,    -1,   393,
     265,   361,   266,   299,    -1,   393,   271,   302,    -1,   393,
       9,   393,   271,   302,    -1,   393,   271,   302,   265,   361,
     266,    -1,   393,     9,   393,   271,   302,   265,   361,   266,
      -1,   393,   271,   302,   267,   361,   268,    -1,   393,     9,
     393,   271,   302,   267,   361,   268,    -1,   393,   267,   361,
     268,   271,   302,    -1,   393,   271,   302,   299,    -1,   393,
     267,   361,   268,   271,   302,   299,    -1,   216,   265,   383,
     275,   361,   266,    -1,    60,   265,   374,   275,   374,   266,
      -1,    61,   300,   383,   275,   383,   301,    -1,    59,   300,
     383,   301,    -1,    62,   300,   383,   275,   383,   301,    -1,
      67,   265,   390,   266,    -1,    -1,   275,   361,    -1,    -1,
     275,   383,    -1,    -1,    97,   368,   370,   367,   267,   312,
     268,    -1,   393,    -1,   393,     9,   393,    -1,   100,    -1,
     100,   361,    -1,    -1,   265,   369,   266,    -1,   372,    -1,
     254,   371,    -1,   253,   371,    -1,   371,   254,   371,    -1,
     371,   253,   371,    -1,   269,   361,   275,   361,   275,   361,
     275,   361,   275,   361,   270,    -1,   269,   361,   275,   361,
     275,   361,   275,   361,   270,    -1,   269,   361,   275,   361,
     275,   361,   270,    -1,   265,   361,   275,   361,   275,   361,
     266,    -1,   374,    -1,   373,   275,   374,    -1,   361,    -1,
     377,    -1,   269,   270,    -1,   269,   378,   270,    -1,   254,
     269,   378,   270,    -1,   361,   255,   269,   378,   270,    -1,
     269,   270,    -1,   269,   378,   270,    -1,   254,   269,   378,
     270,    -1,   374,    -1,   269,     8,   270,    -1,     5,    -1,
     254,   377,    -1,   361,   255,   377,    -1,   361,     8,   361,
      -1,   361,     8,   361,     8,   361,    -1,   105,   269,   361,
     270,    -1,   105,   269,     8,   270,    -1,   105,     5,    -1,
     325,   269,     8,   270,    -1,   325,     5,    -1,   145,   324,
     376,    -1,   145,   324,   269,   379,   270,    -1,   148,   324,
     374,    -1,   324,   201,    68,   374,    -1,    68,   324,   269,
     378,   270,    -1,    77,   325,   269,   361,   270,    -1,    78,
     325,   269,   361,   270,    -1,    79,   325,   269,   361,   270,
      -1,   129,    68,   326,   269,   361,   270,    -1,   125,   111,
     269,   361,   270,   129,   269,   361,   275,   361,   270,    -1,
     126,   111,   269,   361,   270,   129,   269,   361,   275,   361,
     270,    -1,   126,   108,   269,   361,   270,   129,   269,   361,
     270,    -1,   129,   105,   269,   361,   270,   201,   111,   269,
     361,   270,    -1,   198,   325,   269,   361,   270,    -1,   328,
      -1,   338,    -1,   349,    -1,   393,   300,   301,    -1,   393,
     271,   302,   300,   301,    -1,   393,     9,   393,   271,   302,
     300,   301,    -1,    42,   267,   393,   268,    -1,    42,   267,
     377,   268,    -1,    42,   265,   377,   266,    -1,    42,   300,
     269,   378,   270,   301,    -1,   393,   300,   269,   378,   270,
     301,    -1,    43,   300,   361,   275,   361,   275,   361,   301,
      -1,    44,   300,   361,   275,   361,   275,   361,   301,    -1,
      45,   300,   383,   301,    -1,    46,   300,   361,   275,   361,
     275,   361,   275,   361,   275,   361,   275,   361,   301,    -1,
     221,   300,   377,   301,    -1,    33,   300,   377,   301,    -1,
     361,    -1,   377,    -1,   378,   275,   361,    -1,   378,   275,
     377,    -1,   384,    -1,   379,   275,   384,    -1,   269,   361,
     275,   361,   275,   361,   275,   361,   270,    -1,   269,   361,
     275,   361,   275,   361,   270,    -1,   393,    -1,     4,   271,
     198,   271,     4,    -1,   269,   382,   270,    -1,   393,   267,
     361,   268,   271,   199,    -1,   380,    -1,   382,   275,   380,
      -1,   384,    -1,   393,    -1,   393,   267,   361,   268,    -1,
     393,   265,   361,   266,    -1,   393,   271,   302,    -1,   393,
       9,   393,   271,   302,    -1,   393,   271,   302,   265,   361,
     266,    -1,   393,     9,   393,   271,   302,   265,   361,   266,
      -1,   393,   267,   361,   268,   271,     4,    -1,   324,   269,
     361,   270,    -1,   145,   324,   269,   361,   270,    -1,     5,
      -1,   235,   267,   393,   268,    -1,    71,    -1,   233,    -1,
      80,    -1,    82,    -1,   218,   265,   383,   266,    -1,   217,
     265,   383,   275,   383,   266,    -1,   219,   300,   383,   301,
      -1,   219,   300,   383,   275,   383,   301,    -1,   229,   265,
     368,   365,   266,    -1,   229,   265,   368,   271,   302,   365,
     266,    -1,    52,   300,   390,   301,    -1,    53,   265,   383,
     266,    -1,    54,   265,   383,   266,    -1,    55,   265,   383,
     275,   383,   275,   383,   266,    -1,    50,   300,   390,   301,
      -1,    64,   300,   383,   301,    -1,    65,   300,   383,   301,
      -1,    66,   300,   383,   301,    -1,    63,   300,   361,   275,
     383,   275,   383,   301,    -1,    58,   300,   383,   275,   361,
     275,   361,   301,    -1,    58,   300,   383,   275,   361,   301,
      -1,    51,   300,   383,   301,    -1,    51,   300,   383,   275,
     378,   301,    -1,    72,   300,   383,   301,    -1,    73,    -1,
      74,    -1,    57,   300,   383,   301,    -1,    56,   300,   383,
     301,    -1,    -1,   101,   300,   384,   385,   315,   301,    -1,
      98,   300,   386,   301,    -1,   272,   361,    -1,   393,     9,
     272,   361,    -1,    50,   300,   389,   301,    -1,   390,    -1,
     389,    -1,   269,   390,   270,    -1,   383,    -1,   391,    -1,
     390,   275,   383,    -1,   390,   275,   391,    -1,   393,   265,
     266,    -1,   393,   271,   302,   265,   266,    -1,   393,     9,
     393,   271,   302,   265,   266,    -1,     4,   273,   269,   361,
     270,    -1,   392,   273,   269,   361,   270,    -1,   236,   267,
     383,   268,   273,   269,   361,   270,    -1,     4,    -1,   392,
      -1,   236,   267,   383,   268,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   347,   347,   348,   353,   355,   359,   360,   361,   362,
     393,   394,   395,   396,   397,   398,   401,   402,   403,   404,
     405,   406,   407,   408,   409,   413,   417,   424,   429,   434,
     439,   453,   466,   479,   492,   520,   534,   547,   560,   579,
     584,   585,   586,   587,   588,   589,   593,   595,   600,   602,
     608,   627,   607,   640,   645,   654,   653,   666,   671,   680,
     679,   692,   709,   732,   731,   749,   750,   751,   752,   753,
     757,   758,   764,   764,   766,   766,   771,   772,   773,   774,
     775,   776,   782,   783,   784,   785,   790,   796,   857,   872,
     900,   909,   914,   922,   927,   935,   944,   949,   961,   978,
     984,   993,  1011,  1029,  1038,  1050,  1055,  1063,  1083,  1106,
    1126,  1134,  1151,  1169,  1207,  1228,  1250,  1264,  1264,  1266,
    1268,  1277,  1287,  1286,  1307,  1306,  1324,  1334,  1333,  1347,
    1349,  1357,  1363,  1368,  1395,  1397,  1400,  1402,  1406,  1407,
    1411,  1423,  1427,  1431,  1435,  1448,  1462,  1470,  1483,  1485,
    1489,  1490,  1495,  1503,  1512,  1520,  1534,  1552,  1556,  1567,
    1576,  1579,  1587,  1591,  1603,  1606,  1613,  1616,  1622,  1645,
    1661,  1677,  1694,  1711,  1748,  1792,  1808,  1824,  1856,  1872,
    1893,  1909,  1959,  1973,  1994,  2015,  2021,  2027,  2034,  2074,
    2089,  2120,  2153,  2185,  2219,  2253,  2287,  2311,  2337,  2357,
    2373,  2391,  2409,  2421,  2435,  2434,  2464,  2466,  2468,  2470,
    2472,  2480,  2482,  2484,  2486,  2494,  2496,  2498,  2506,  2508,
    2510,  2512,  2522,  2538,  2554,  2570,  2586,  2602,  2619,  2645,
    2683,  2704,  2725,  2751,  2752,  2757,  2760,  2764,  2781,  2801,
    2821,  2841,  2860,  2887,  2919,  2951,  2963,  2969,  2984,  3015,
    3027,  3036,  3043,  3055,  3075,  3079,  3084,  3088,  3093,  3100,
    3107,  3114,  3126,  3187,  3205,  3230,  3245,  3284,  3288,  3300,
    3332,  3336,  3340,  3345,  3353,  3358,  3364,  3369,  3375,  3383,
    3394,  3402,  3406,  3410,  3414,  3421,  3425,  3429,  3433,  3437,
    3445,  3450,  3470,  3496,  3512,  3529,  3546,  3568,  3590,  3625,
    3633,  3641,  3647,  3654,  3661,  3681,  3707,  3719,  3731,  3730,
    3751,  3750,  3773,  3772,  3793,  3792,  3846,  3862,  3878,  3895,
    3912,  3948,  3977,  3981,  3985,  3992,  3995,  4001,  4004,  4011,
    4019,  4038,  4042,  4046,  4050,  4054,  4058,  4067,  4080,  4081,
    4082,  4083,  4084,  4088,  4089,  4090,  4091,  4092,  4095,  4134,
    4150,  4156,  4162,  4171,  4208,  4211,  4224,  4227,  4235,  4236,
    4240,  4243,  4249,  4252,  4259,  4262,  4269,  4292,  4311,  4355,
    4400,  4440,  4460,  4465,  4472,  4483,  4498,  4513,  4541,  4565,
    4589,  4621,  4649,  4675,  4701,  4727,  4753,  4775,  4787,  4833,
    4883,  4894,  4906,  4912,  4924,  4931,  4946,  4955,  4977,  4978,
    4979,  4983,  4989,  5001,  5019,  5047,  5048,  5049,  5050,  5051,
    5052,  5053,  5054,  5055,  5062,  5063,  5064,  5065,  5066,  5067,
    5068,  5069,  5070,  5071,  5072,  5073,  5074,  5075,  5076,  5077,
    5078,  5079,  5080,  5081,  5082,  5083,  5084,  5085,  5086,  5087,
    5088,  5089,  5090,  5091,  5092,  5093,  5094,  5095,  5096,  5097,
    5098,  5099,  5100,  5101,  5102,  5111,  5112,  5113,  5114,  5115,
    5116,  5117,  5118,  5119,  5120,  5121,  5126,  5125,  5133,  5137,
    5142,  5147,  5151,  5155,  5159,  5163,  5167,  5171,  5175,  5179,
    5183,  5189,  5204,  5208,  5214,  5219,  5238,  5258,  5279,  5283,
    5287,  5291,  5295,  5299,  5303,  5308,  5318,  5328,  5333,  5344,
    5353,  5358,  5363,  5391,  5392,  5398,  5399,  5405,  5404,  5427,
    5429,  5434,  5436,  5442,  5443,  5448,  5452,  5456,  5460,  5464,
    5471,  5475,  5479,  5483,  5490,  5495,  5502,  5507,  5511,  5515,
    5519,  5527,  5538,  5542,  5546,  5557,  5561,  5565,  5579,  5587,
    5595,  5602,  5612,  5635,  5640,  5646,  5651,  5657,  5668,  5674,
    5680,  5694,  5700,  5712,  5726,  5739,  5765,  5784,  5800,  5815,
    5831,  5848,  5858,  5868,  5878,  5890,  5894,  5899,  5911,  5915,
    5919,  5923,  5941,  5949,  5957,  5986,  5996,  6012,  6023,  6028,
    6032,  6036,  6048,  6053,  6060,  6064,  6076,  6093,  6103,  6107,
    6122,  6127,  6134,  6138,  6143,  6157,  6171,  6175,  6179,  6183,
    6187,  6195,  6201,  6210,  6214,  6218,  6226,  6232,  6238,  6242,
    6249,  6257,  6264,  6273,  6277,  6281,  6296,  6310,  6324,  6336,
    6352,  6361,  6370,  6380,  6391,  6399,  6407,  6411,  6429,  6436,
    6442,  6448,  6455,  6463,  6462,  6472,  6496,  6498,  6504,  6509,
    6511,  6516,  6521,  6526,  6528,  6532,  6544,  6558,  6562,  6569,
    6577,  6585,  6596,  6598,  6601
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "tDOUBLE", "tSTRING", "tBIGSTR", "tEND",
  "tAFFECT", "tDOTS", "tSCOPE", "tPi", "tMPI_Rank", "tMPI_Size",
  "tEuclidean", "tCoordinates", "tTestLevel", "tExp", "tLog", "tLog10",
  "tSqrt", "tSin", "tAsin", "tCos", "tAcos", "tTan", "tRand", "tStep",
  "tAtan", "tAtan2", "tSinh", "tCosh", "tTanh", "tFabs", "tAbs", "tFloor",
  "tCeil", "tRound", "tMin", "tMax", "tFmod", "tModulo", "tHypot", "tList",
  "tLinSpace", "tLogSpace", "tListFromFile", "tCatenary", "tPrintf",
  "tError", "tWarning", "tStr", "tSprintf", "tStrCat", "tStrPrefix",
  "tStrRelative", "tStrReplace", "tAbsolutePath", "tDirName", "tStrSub",
  "tStrLen", "tFind", "tStrFind", "tStrCmp", "tStrChoice", "tUpperCase",
  "tLowerCase", "tLowerCaseIn", "tTextAttributes", "tBoundingBox", "tDraw",
  "tSetChanged", "tToday", "tFixRelativePath", "tCurrentDirectory",
  "tCurrentFileName", "tSyncModel", "tNewModel", "tMass", "tCenterOfMass",
  "tMatrixOfInertia", "tOnelabAction", "tOnelabRun", "tCodeName", "tCpu",
  "tMemory", "tTotalMemory", "tCreateTopology", "tCreateGeometry",
  "tClassifySurfaces", "tRenumberMeshNodes", "tRenumberMeshElements",
  "tCreateMeshEdges", "tCreateMeshFaces", "tDistanceFunction",
  "tDefineConstant", "tUndefineConstant", "tDefineNumber", "tDefineStruct",
  "tNameStruct", "tDimNameSpace", "tAppend", "tDefineString", "tSetNumber",
  "tSetTag", "tSetString", "tPoint", "tCircle", "tEllipse", "tCurve",
  "tSphere", "tPolarSphere", "tSurface", "tSpline", "tVolume", "tBox",
  "tCylinder", "tCone", "tTorus", "tEllipsoid", "tQuadric",
  "tShapeFromFile", "tRectangle", "tDisk", "tWire", "tGeoEntity",
  "tNormal", "tCurvature", "tCharacteristic", "tLength", "tParametric",
  "tElliptic", "tRefineMesh", "tRecombineMesh", "tAdaptMesh",
  "tTransformMesh", "tRelocateMesh", "tReorientMesh", "tSetFactory",
  "tThruSections", "tWedge", "tFillet", "tChamfer", "tPlane", "tRuled",
  "tTransfinite", "tPhysical", "tCompound", "tPeriodic", "tParent",
  "tUsing", "tPlugin", "tDegenerated", "tRecursive", "tSewing", "tRotate",
  "tTranslate", "tSymmetry", "tDilate", "tExtrude", "tAffine", "tClosest",
  "tBooleanUnion", "tBooleanIntersection", "tBooleanDifference",
  "tBooleanSection", "tBooleanFragments", "tThickSolid", "tRecombine",
  "tSmoother", "tSplit", "tDelete", "tCoherence", "tHealShapes",
  "tIntersect", "tMeshAlgorithm", "tReverseMesh", "tMeshSize",
  "tMeshSizeFromBoundary", "tLayers", "tScaleLast", "tHole", "tAlias",
  "tAliasWithOptions", "tCopyOptions", "tQuadTriAddVerts",
  "tQuadTriNoNewVerts", "tRecombLaterals", "tTransfQuadTri", "tText2D",
  "tText3D", "tInterpolationScheme", "tTime", "tCombine", "tBSpline",
  "tBezier", "tNurbs", "tNurbsOrder", "tNurbsKnots", "tColor",
  "tColorTable", "tFor", "tIn", "tEndFor", "tIf", "tElseIf", "tElse",
  "tEndIf", "tExit", "tAbort", "tField", "tReturn", "tCall", "tSlide",
  "tMacro", "tShow", "tHide", "tGetValue", "tGetStringValue", "tGetEnv",
  "tGetString", "tGetNumber", "tUnique", "tSetMaxTag", "tHomology",
  "tCohomology", "tBetti", "tExists", "tFileExists", "tGetForced",
  "tGetForcedStr", "tGMSH_MAJOR_VERSION", "tGMSH_MINOR_VERSION",
  "tGMSH_PATCH_VERSION", "tGmshExecutableName", "tSetPartition",
  "tNameToString", "tStringToName", "tUnsplitWindow", "tAFFECTDIVIDE",
  "tAFFECTTIMES", "tAFFECTMINUS", "tAFFECTPLUS", "'?'", "tOR", "tAND",
  "tNOTEQUAL", "tEQUAL", "'<'", "'>'", "tGREATERGREATER", "tLESSLESS",
  "tGREATEROREQUAL", "tLESSOREQUAL", "'+'", "'-'", "'*'", "'/'", "'%'",
  "'|'", "'&'", "'!'", "UNARYPREC", "tMINUSMINUS", "tPLUSPLUS", "'^'",
  "'('", "')'", "'['", "']'", "'{'", "'}'", "'.'", "'#'", "'~'", "NOUSING",
  "','", "$accept", "All", "GeoFormatItems", "GeoFormatItem", "SendToFile",
  "Printf", "View", "Views", "ElementCoords", "ElementValues", "Element",
  "@1", "@2", "Text2DValues", "Text2D", "@3", "Text3DValues", "Text3D",
  "@4", "InterpolationMatrix", "Time", "@5", "NumericAffectation",
  "NumericIncrement", "LP", "RP", "tSTRING_Reserved", "Affectation",
  "Comma", "DefineConstants", "@6", "@7", "@8", "UndefineConstants",
  "Enumeration", "FloatParameterOptionsOrNone",
  "FloatParameterOptionsOrNone_NoComma", "FloatParameterOptions",
  "FloatParameterOption", "CharParameterOptionsOrNone",
  "CharParameterOptions", "CharParameterOption",
  "PhysicalId_per_dim_entity", "SurfaceConstraints", "CircleOptions",
  "LoopOptions", "Shape", "@9", "GeoEntity", "GeoEntity123", "GeoEntity12",
  "GeoEntity012", "Transform", "MultipleShape", "ListOfShapes", "Delete",
  "Colorify", "SetPartition", "Visibility", "Command", "Slide", "Loop",
  "Extrude", "@10", "@11", "@12", "@13", "ExtrudeUsing",
  "ExtrudeParameters", "OptExtrudeParameters", "ExtrudeParameter",
  "BooleanOperator", "BooleanOption", "Boolean", "BooleanShape",
  "TransfiniteType", "TransfiniteArrangement", "QuadTriKeyword",
  "TransfiniteCorners", "RecombineAngle", "PeriodicTransform",
  "Constraints", "Coherence", "HomologyCommand", "Homology", "FExpr",
  "FExpr_Single", "@14", "GetForced_Default", "GetForcedStr_Default",
  "DefineStruct", "@15", "Struct_FullName", "Append", "AppendOrNot",
  "VExpr", "VExpr_Single", "RecursiveListOfListOfDouble", "ListOfDouble",
  "ListOfDoubleWithBraces", "ListOfDoubleOrAll", "FExpr_Multi",
  "RecursiveListOfDouble", "ListOfPhysicalNames", "ColorExpr",
  "ListOfColor", "RecursiveListOfColor", "StringExprVar", "StringExpr",
  "@16", "NameStruct_Arg", "Str_BracedRecursiveListOfStringExprVar",
  "BracedOrNotRecursiveListOfStringExprVar",
  "BracedRecursiveListOfStringExprVar", "RecursiveListOfStringExprVar",
  "MultiStringExprVar", "StringIndex", "String__Index", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   311,   312,   313,   314,
     315,   316,   317,   318,   319,   320,   321,   322,   323,   324,
     325,   326,   327,   328,   329,   330,   331,   332,   333,   334,
     335,   336,   337,   338,   339,   340,   341,   342,   343,   344,
     345,   346,   347,   348,   349,   350,   351,   352,   353,   354,
     355,   356,   357,   358,   359,   360,   361,   362,   363,   364,
     365,   366,   367,   368,   369,   370,   371,   372,   373,   374,
     375,   376,   377,   378,   379,   380,   381,   382,   383,   384,
     385,   386,   387,   388,   389,   390,   391,   392,   393,   394,
     395,   396,   397,   398,   399,   400,   401,   402,   403,   404,
     405,   406,   407,   408,   409,   410,   411,   412,   413,   414,
     415,   416,   417,   418,   419,   420,   421,   422,   423,   424,
     425,   426,   427,   428,   429,   430,   431,   432,   433,   434,
     435,   436,   437,   438,   439,   440,   441,   442,   443,   444,
     445,   446,   447,   448,   449,   450,   451,   452,   453,   454,
     455,   456,   457,   458,   459,   460,   461,   462,   463,   464,
     465,   466,   467,   468,   469,   470,   471,   472,   473,   474,
     475,   476,   477,   478,   479,   480,   481,   482,   483,   484,
     485,   486,   487,   488,   489,   490,   491,   492,   493,   494,
     495,   496,    63,   497,   498,   499,   500,    60,    62,   501,
     502,   503,   504,    43,    45,    42,    47,    37,   124,    38,
      33,   505,   506,   507,    94,    40,    41,    91,    93,   123,
     125,    46,    35,   126,   508,    44
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint16 yyr1[] =
{
       0,   276,   277,   277,   278,   278,   279,   279,   279,   279,
     279,   279,   279,   279,   279,   279,   279,   279,   279,   279,
     279,   279,   279,   279,   279,   280,   280,   281,   281,   281,
     281,   281,   281,   281,   281,   282,   282,   282,   282,   283,
     283,   283,   283,   283,   283,   283,   284,   284,   285,   285,
     287,   288,   286,   289,   289,   291,   290,   292,   292,   294,
     293,   295,   295,   297,   296,   298,   298,   298,   298,   298,
     299,   299,   300,   300,   301,   301,   302,   302,   302,   302,
     302,   302,   303,   303,   303,   303,   303,   303,   303,   303,
     303,   303,   303,   303,   303,   303,   303,   303,   303,   303,
     303,   303,   303,   303,   303,   303,   303,   303,   303,   303,
     303,   303,   303,   303,   303,   303,   303,   304,   304,   305,
     305,   305,   306,   305,   307,   305,   305,   308,   305,   309,
     309,   310,   310,   310,   311,   311,   312,   312,   313,   313,
     314,   314,   314,   314,   314,   314,   314,   314,   315,   315,
     316,   316,   317,   317,   317,   317,   317,   318,   318,   318,
     319,   319,   319,   319,   320,   320,   321,   321,   322,   322,
     322,   322,   322,   322,   322,   322,   322,   322,   322,   322,
     322,   322,   322,   322,   322,   322,   322,   322,   322,   322,
     322,   322,   322,   322,   322,   322,   322,   322,   322,   322,
     322,   322,   322,   322,   323,   322,   324,   324,   324,   324,
     324,   325,   325,   325,   325,   326,   326,   326,   327,   327,
     327,   327,   328,   328,   328,   328,   328,   328,   328,   328,
     328,   328,   328,   329,   329,   330,   330,   330,   330,   330,
     330,   330,   330,   331,   331,   331,   331,   331,   331,   331,
     331,   332,   332,   333,   334,   334,   334,   334,   334,   334,
     334,   334,   335,   335,   335,   335,   335,   335,   335,   335,
     335,   335,   335,   335,   335,   335,   335,   335,   335,   335,
     335,   335,   335,   335,   335,   335,   335,   335,   335,   335,
     335,   335,   335,   336,   337,   337,   337,   337,   337,   337,
     337,   337,   337,   337,   337,   337,   337,   337,   339,   338,
     340,   338,   341,   338,   342,   338,   338,   338,   338,   338,
     338,   338,   343,   343,   343,   344,   344,   345,   345,   346,
     346,   346,   346,   346,   346,   346,   346,   346,   347,   347,
     347,   347,   347,   348,   348,   348,   348,   348,   349,   349,
     349,   349,   349,   350,   351,   351,   352,   352,   353,   353,
     354,   354,   355,   355,   356,   356,   357,   357,   357,   357,
     357,   357,   357,   357,   357,   357,   357,   357,   357,   357,
     357,   357,   357,   357,   357,   357,   357,   357,   357,   357,
     357,   357,   357,   357,   358,   358,   358,   358,   359,   359,
     359,   360,   360,   360,   360,   361,   361,   361,   361,   361,
     361,   361,   361,   361,   361,   361,   361,   361,   361,   361,
     361,   361,   361,   361,   361,   361,   361,   361,   361,   361,
     361,   361,   361,   361,   361,   361,   361,   361,   361,   361,
     361,   361,   361,   361,   361,   361,   361,   361,   361,   361,
     361,   361,   361,   361,   361,   362,   362,   362,   362,   362,
     362,   362,   362,   362,   362,   362,   363,   362,   362,   362,
     362,   362,   362,   362,   362,   362,   362,   362,   362,   362,
     362,   362,   362,   362,   362,   362,   362,   362,   362,   362,
     362,   362,   362,   362,   362,   362,   362,   362,   362,   362,
     362,   362,   362,   364,   364,   365,   365,   367,   366,   368,
     368,   369,   369,   370,   370,   371,   371,   371,   371,   371,
     372,   372,   372,   372,   373,   373,   374,   374,   374,   374,
     374,   374,   375,   375,   375,   376,   376,   376,   377,   377,
     377,   377,   377,   377,   377,   377,   377,   377,   377,   377,
     377,   377,   377,   377,   377,   377,   377,   377,   377,   377,
     377,   377,   377,   377,   377,   377,   377,   377,   377,   377,
     377,   377,   377,   377,   377,   377,   377,   377,   378,   378,
     378,   378,   379,   379,   380,   380,   380,   380,   381,   381,
     382,   382,   383,   383,   383,   383,   383,   383,   383,   383,
     383,   383,   383,   384,   384,   384,   384,   384,   384,   384,
     384,   384,   384,   384,   384,   384,   384,   384,   384,   384,
     384,   384,   384,   384,   384,   384,   384,   384,   384,   384,
     384,   384,   384,   385,   384,   384,   386,   386,   387,   388,
     388,   389,   390,   390,   390,   390,   391,   391,   391,   392,
     392,   392,   393,   393,   393
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     1,     2,     0,     2,     1,     1,     1,     5,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     5,     5,     5,
       7,     7,     7,     7,     9,     6,     6,     6,     8,     0,
       2,     2,     2,     2,     2,     2,     1,     3,     1,     3,
       0,     0,    10,     1,     3,     0,    13,     1,     3,     0,
      15,     8,    14,     0,     6,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     5,     5,     2,     7,     7,     4,     3,     6,
       9,     7,     6,     7,     6,     4,     8,     9,     9,     6,
       9,     6,     9,     5,     8,     8,    11,     6,     9,     5,
       7,     9,     9,     9,     7,     9,     9,     0,     1,     0,
       3,     5,     0,     9,     0,    11,     5,     0,     9,     0,
       3,     3,     5,     5,     0,     2,     0,     1,     1,     3,
       2,     2,     2,     2,     1,     4,     2,     2,     0,     2,
       1,     3,     2,     2,     2,     2,     2,     1,     1,     3,
       0,     5,     5,     5,     0,     2,     0,     2,     7,     7,
       7,    10,    10,     8,     8,     7,     7,    11,     7,     8,
       8,     8,     9,     8,     8,     3,     4,    10,     7,     7,
       7,     7,     7,     7,     7,     7,     7,     7,     9,     7,
       7,     8,     8,    12,     0,     9,     1,     1,     1,     1,
       4,     1,     1,     1,     4,     1,     1,     4,     1,     1,
       1,     4,     5,    11,     5,     9,     9,     7,     7,     4,
       9,    10,     9,     1,     1,     0,     2,     6,     7,     7,
       7,     6,     7,     4,     5,     5,     6,     6,     3,     4,
       3,     5,     6,     5,     4,     3,     4,     3,     4,     5,
       4,     5,     3,     5,     7,     7,     3,     2,     7,     3,
       2,     3,     2,     2,     2,     2,    15,     2,     2,     7,
       2,     9,    11,     2,     4,     2,     2,     2,     2,     2,
       2,     5,     8,    11,     6,     8,     8,    10,     1,     2,
       2,     1,     3,     3,     4,     4,     1,     1,     0,     7,
       0,    13,     0,    15,     0,     7,     9,     9,     2,     3,
      10,    13,     0,     5,     5,     1,     2,     0,     1,     5,
       7,     2,     2,     3,     2,     3,     9,     6,     1,     1,
       1,     1,     1,     0,     2,     3,     3,     4,     9,     4,
       6,     8,    10,    14,     0,     3,     0,     1,     1,     1,
       0,     2,     0,     2,     0,     2,     5,     6,     7,     6,
       5,     6,     3,     8,     6,     8,     8,     5,     4,     6,
      11,    11,    18,    18,    12,    12,    12,    10,     4,     4,
       4,     4,     4,     6,     2,     3,     6,     2,     1,     1,
       1,     2,     5,     7,    10,     1,     3,     2,     2,     2,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     5,     4,
       4,     4,     4,     4,     4,     4,     4,     4,     4,     4,
       6,     4,     4,     4,     4,     4,     4,     4,     4,     6,
       6,     6,     4,     6,     6,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     0,     6,     1,     4,
       6,     1,     4,     4,     4,     6,     5,     7,     8,    10,
       4,     4,     6,     4,     3,     2,     5,     5,     3,     5,
       6,     8,     6,     8,     6,     4,     7,     6,     6,     6,
       4,     6,     4,     0,     2,     0,     2,     0,     7,     1,
       3,     1,     2,     0,     3,     1,     2,     2,     3,     3,
      11,     9,     7,     7,     1,     3,     1,     1,     2,     3,
       4,     5,     2,     3,     4,     1,     3,     1,     2,     3,
       3,     5,     4,     4,     2,     4,     2,     3,     5,     3,
       4,     5,     5,     5,     5,     6,    11,    11,     9,    10,
       5,     1,     1,     1,     3,     5,     7,     4,     4,     4,
       6,     6,     8,     8,     4,    14,     4,     4,     1,     1,
       3,     3,     1,     3,     9,     7,     1,     5,     3,     6,
       1,     3,     1,     1,     4,     4,     3,     5,     6,     8,
       6,     4,     5,     1,     4,     1,     1,     1,     1,     4,
       6,     4,     6,     5,     7,     4,     4,     4,     8,     4,
       4,     4,     4,     8,     8,     6,     4,     6,     4,     1,
       1,     4,     4,     0,     6,     4,     2,     4,     4,     1,
       1,     3,     1,     1,     3,     3,     3,     5,     7,     5,
       5,     8,     1,     1,     4
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       0,     0,     0,     2,     3,     1,   652,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   206,     0,     0,   207,     0,     0,   208,     0,   209,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   338,   339,   340,
     341,   342,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   298,     0,     0,   306,   307,     0,
       0,     0,   301,     0,     0,     0,     0,     0,     0,   398,
     399,   400,     0,     0,     0,     5,     6,     7,     8,    10,
       0,    11,    12,    13,    14,    15,    23,    22,    21,    16,
       0,    17,    18,    19,    20,     0,    24,     0,   653,     0,
     235,     0,     0,     0,     0,     0,     0,   275,     0,   277,
     278,   273,   274,     0,   280,     0,   283,   235,     0,   285,
     286,   287,   288,   119,   129,   652,   513,   509,    72,    73,
       0,   206,   207,   208,   209,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   289,
     290,     0,   218,   219,   220,     0,     0,     0,     0,   455,
     456,   458,   459,   457,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   463,   464,   465,     0,     0,   206,
     211,   212,   213,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   460,   461,
     462,     0,     0,     0,     0,     0,     0,     0,     0,   561,
     562,     0,   563,   526,   405,   468,   471,   318,   527,   509,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   235,
     204,   211,   212,     0,   213,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   515,     0,     0,   235,     0,     0,     0,     0,
       0,     0,     0,     0,   652,     0,     0,   235,     0,     0,
     394,     0,   397,     0,     0,   215,   216,     0,     0,   537,
       0,     0,   535,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   652,     0,     0,   586,     0,
       0,     0,     0,   270,     0,     0,     0,   509,   272,     0,
     603,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   605,     0,   629,   630,   607,   608,
       0,     0,     0,     0,     0,     0,   606,     0,     0,     0,
       0,   299,   300,     0,   235,     0,   235,     0,     0,     0,
     267,     0,     0,   235,   401,     0,     0,    84,     0,    65,
       0,     0,    69,    68,    67,    66,    71,    70,    72,    73,
       0,     0,     0,     0,     0,     0,     0,   592,   509,     0,
     234,     0,   233,     0,   185,     0,     0,   592,   593,     0,
       0,     0,   642,     0,   643,   593,     0,     0,     0,   117,
     117,     0,   507,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     578,   579,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    72,    73,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   544,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   408,
       0,   407,   538,   409,     0,   528,     0,     0,   509,     0,
     546,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    72,    73,     0,   485,     0,     0,     0,
       0,     0,     0,     0,   319,     0,   360,   360,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     235,     0,   235,   235,     0,   517,   516,     0,     0,     0,
       0,   235,   235,     0,     0,     0,     0,   314,     0,   235,
       0,     0,     0,   362,     0,     0,     0,     0,     0,     0,
     235,   250,     0,     0,   248,   395,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   372,   269,
       0,     0,     0,     0,     0,     0,     0,   235,     0,     0,
       0,     0,     0,   407,   271,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   303,   302,     0,   255,     0,     0,   257,     0,
       0,     0,   235,     0,     0,     0,   343,     0,     0,     0,
       0,     0,     0,     0,     0,    76,    79,    77,    78,    80,
      81,     0,     0,     0,     0,    88,    74,    75,     0,     0,
       0,   266,    39,   262,     0,     0,     0,     0,     0,   229,
       0,     0,     0,     0,     0,   236,     0,     0,   186,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   284,     0,     0,   118,
       0,     0,     0,   511,     0,     0,   510,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   349,     0,     0,     0,     0,
     210,     0,     0,     0,     0,     0,     0,   389,   390,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     509,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   466,   484,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   547,   549,     0,
       0,     0,     0,     0,     0,   503,     0,   406,   529,     0,
       0,     0,     0,   540,     0,   425,   424,   423,   422,   418,
     419,   426,   427,   421,   420,   411,   410,     0,   412,   539,
     413,   416,   414,   415,   417,   510,     0,     0,   488,     0,
     564,     0,     0,     0,     0,     0,     0,     0,     0,   356,
       0,   360,     0,     0,     0,     0,     0,   392,     0,     0,
       0,     0,     0,   391,     0,   235,     0,     0,     0,     0,
       0,   519,   518,     0,     0,     0,     0,     0,     0,     0,
     308,     0,     0,     0,     0,     0,   378,     0,     0,     0,
     249,     0,     0,     0,   243,     0,     0,     0,     0,   388,
     406,   536,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   304,   305,     0,
     412,   510,   488,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   633,     0,     0,     0,   505,     0,     0,   254,   258,
     256,   260,     0,     0,   654,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    95,     0,     0,   406,     0,     0,
       0,    65,     0,     0,    87,     0,    65,    66,     0,     0,
       0,   510,     0,     0,   488,     0,     0,     0,   204,     0,
       0,     0,   649,    27,    25,    26,     0,     0,     0,     0,
       0,   596,    29,     0,    28,     0,     0,   263,   644,   645,
       0,   646,   596,     0,     0,    82,   120,    83,   130,   512,
     514,   136,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   291,   235,   580,   581,
     221,     9,   430,   431,   432,   433,   434,   435,   436,   437,
     438,   452,   429,   439,     0,   441,   442,   443,   444,   445,
     577,   446,   447,   448,     0,     0,     0,     0,     0,   569,
     568,   567,     0,     0,     0,   574,     0,   500,     0,     0,
       0,   502,     0,     0,     0,     0,   134,   483,   543,   542,
     214,     0,     0,     0,     0,     0,     0,   582,     0,     0,
       0,   469,   576,   474,     0,   480,     0,     0,     0,     0,
     530,     0,     0,   481,   550,   545,     0,     0,     0,     0,
     473,   472,    72,    73,   495,     0,     0,     0,     0,     0,
       0,     0,   406,   354,   361,   357,     0,   370,     0,     0,
     157,   158,     0,   214,     0,   406,     0,     0,     0,     0,
       0,   244,     0,   259,   261,     0,     0,     0,   222,   224,
       0,     0,     0,     0,     0,     0,     0,     0,   358,   359,
       0,   325,     0,     0,   327,   235,   235,     0,   363,   377,
       0,     0,     0,     0,   245,     0,     0,     0,     0,   217,
     366,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   251,     0,     0,     0,     0,     0,     0,     0,
     619,     0,   626,   615,   616,   617,     0,   632,   631,     0,
       0,   620,   621,   622,   628,   636,   635,     0,   148,     0,
     609,     0,   611,     0,     0,     0,   604,     0,     0,   253,
       0,     0,     0,     0,   344,     0,     0,     0,   402,     0,
     650,     0,   109,    65,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   103,     0,     0,     0,     0,
     601,    50,     0,     0,     0,    63,     0,    40,    41,    42,
      43,    44,    45,     0,   473,   472,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   595,   594,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     144,     0,     0,     0,     0,   137,   138,     0,     0,     0,
       0,   164,   164,     0,     0,     0,     0,     0,   160,     0,
       0,     0,     0,     0,     0,   350,     0,     0,     0,     0,
     367,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   551,   552,   553,   554,
       0,     0,     0,     0,     0,     0,     0,   548,     0,   560,
       0,     0,     0,   503,   504,     0,   476,     0,     0,   541,
     428,   531,   489,   487,     0,   486,     0,     0,   565,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   369,   371,
       0,     0,     0,     0,     0,   393,     0,     0,     0,    76,
       0,   252,     0,     0,     0,     0,     0,     0,     0,     0,
     332,     0,     0,   331,     0,   322,   326,   334,     0,     0,
     328,     0,     0,     0,     0,   379,     0,     0,   247,   246,
     396,     0,     0,     0,    36,    37,     0,     0,     0,     0,
       0,     0,   587,     0,     0,     0,   294,   489,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   505,
     506,   613,     0,   374,     0,     0,   235,   345,     0,   346,
     235,     0,     0,   602,     0,    94,     0,     0,     0,     0,
      92,     0,   590,     0,   107,     0,    99,   101,     0,     0,
       0,    89,     0,     0,     0,     0,     0,    35,   489,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,     0,   597,     0,     0,    33,    32,
       0,   597,   647,   279,     0,     0,   121,   126,     0,     0,
       0,   140,   146,   147,   143,   141,   142,   508,     0,    85,
       0,    86,   168,     0,     0,     0,     0,   169,   188,   189,
     166,     0,     0,     0,   170,   199,   190,   194,   195,   191,
       0,   192,   193,   178,     0,     0,   440,   454,   453,   449,
     450,   451,   570,     0,     0,     0,   498,   499,   501,   135,
     467,     0,     0,     0,   555,     0,   583,   497,   470,   475,
       0,     0,   503,   200,   482,    72,    73,     0,   494,   490,
     492,   571,   196,     0,     0,     0,   160,     0,     0,   368,
       0,   159,     0,     0,     0,     0,     0,     0,   268,     0,
       0,     0,     0,   235,   235,     0,     0,     0,   333,   526,
       0,     0,     0,   315,   335,     0,     0,   309,   227,   228,
     197,     0,     0,     0,     0,     0,     0,     0,   175,     0,
     176,     0,     0,     0,     0,     0,     0,   110,   114,     0,
     627,     0,     0,   625,     0,   637,     0,     0,   149,   150,
     634,   610,   612,     0,     0,     0,     0,   343,   347,   343,
       0,   403,    93,     0,     0,    65,     0,     0,    91,     0,
     588,     0,     0,     0,     0,     0,     0,   640,   639,     0,
       0,     0,     0,     0,   524,     0,     0,    76,   264,   490,
     265,     0,     0,     0,     0,     0,     0,   241,   237,     0,
       0,   600,   598,     0,     0,     0,     0,   122,   127,     0,
       0,     0,   578,   579,   139,   373,   165,   173,   174,   179,
       0,     0,     0,     0,     0,   181,   351,     0,     0,   292,
       0,     0,     0,     0,     0,     0,     0,     0,   477,     0,
       0,     0,   566,   496,     0,     0,   180,     0,   201,   355,
       0,     0,     0,     0,   202,     0,     0,     0,     0,     0,
       0,   523,   522,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   375,
     376,    38,   183,   184,     0,   585,     0,     0,   296,   295,
       0,     0,     0,     0,     0,     0,     0,     0,   152,   153,
     156,   155,   154,     0,   614,     0,   651,     0,     0,     0,
       0,     0,     0,     0,     0,   104,   105,   591,     0,     0,
       0,    96,     0,     0,     0,    46,     0,     0,     0,     0,
       0,    48,     0,   242,   238,   239,   240,    34,     0,     0,
     648,   281,     0,   134,   148,     0,     0,   145,     0,     0,
       0,   167,   198,     0,     0,     0,     0,     0,   572,   573,
       0,     0,     0,     0,     0,   503,   478,   491,   493,     0,
       0,   182,   205,     0,     0,     0,   364,   364,     0,   115,
     116,   235,     0,   225,   226,   317,   316,     0,   329,     0,
       0,     0,     0,   235,     0,   232,     0,   230,     0,     0,
       0,     0,   532,     0,   111,   113,   112,   618,   624,   623,
     151,     0,     0,     0,   348,     0,     0,   108,   100,   102,
       0,    90,   641,    97,    98,    51,     0,     0,     0,     0,
     525,     0,     0,   491,   599,     0,     0,     0,     0,   124,
     638,     0,   131,     0,     0,     0,     0,   352,   187,     0,
       0,   558,     0,     0,     0,   320,     0,   171,   172,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   521,
       0,   337,     0,     0,     0,     0,   310,     0,   231,     0,
     584,   297,     0,   533,     0,   387,   235,   404,     0,   589,
       0,    47,     0,     0,     0,    64,    49,     0,   282,   123,
     128,   134,     0,     0,   162,   163,   161,     0,     0,     0,
     559,   479,     0,     0,     0,     0,   365,   380,     0,     0,
     381,     0,   223,     0,   330,     0,   323,   324,   327,   235,
     177,   534,   293,   343,   106,     0,     0,     0,     0,     0,
       0,   132,   133,     0,   556,   557,     0,   203,     0,   384,
       0,   385,   386,   520,     0,     0,   312,     0,     0,    55,
       0,    61,     0,     0,   125,     0,   321,     0,     0,   336,
     311,   327,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   353,    52,     0,    59,     0,   276,   575,     0,
       0,   313,     0,    53,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    56,    54,     0,    57,     0,   382,
     383,     0,     0,    62,    60,    58
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     2,     3,   125,  1116,   126,   127,  1100,  1984,  1990,
    1407,  1632,  2150,  2252,  1408,  2234,  2266,  1409,  2254,  1410,
    1411,  1636,   461,   626,   627,  1189,  1738,   128,   820,   489,
    2003,  2161,  2004,   490,  1871,  1491,  1444,  1445,  1446,  1596,
    1808,  1809,  1269,  1693,  1684,  1881,   795,   639,   297,   298,
     368,   216,   299,   471,   472,   132,   133,   134,   135,   136,
     137,   138,   300,  1304,  2188,  2231,   998,  1773,  1560,  1561,
    1301,   301,  1079,   302,   142,  1527,  1266,  1302,   969,  1005,
    2123,   143,   144,   145,   146,   303,   304,  1216,  1239,  1365,
     305,   825,   306,   824,   492,   655,   342,  1843,   372,  1953,
     373,   308,   596,  1226,   387,  1391,  1623,   482,   477,  1358,
    1059,  1673,  1836,  1837,  1044,   484,   148,   397
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -2155
static const yytype_int16 yypact[] =
{
   13202,    61,    43, 13415, -2155, -2155,   -98,   108,    46,   -86,
     -73,   -60,    32,   163,   232,   238,   253,     2,    34,    36,
     145,   331,   337,   427,   480,   275,   278,    17,   411,   488,
     411,   240,   291,   305,    56,   319,   374,    64,   391,   410,
     423,   462,   468,   493,   496,   511,   528,   563,   381,   685,
     718,   877,   887,   632,   533,   795,   650,  7297,   654,   670,
     677,   842,   -62,   -63,   488,    24,   -26,   692,   852,   -72,
     704,  -138,  -138,   705,   242,   712,   715, -2155, -2155, -2155,
   -2155, -2155,   722,    82,   859,   888,    47,    51,   974,   890,
     889,   138,  6508,   891,   995,   997,   999,  6508,  1001,   -75,
     -74,   742,    19,    68, -2155,   752,   753, -2155, -2155, 10636,
    1013,   759, -2155,  1325,   755, 13671,    22,    25,   488, -2155,
   -2155, -2155, 12307,   760,  1022, -2155, -2155, -2155, -2155, -2155,
     765, -2155, -2155, -2155, -2155, -2155, -2155, -2155, -2155, -2155,
     505, -2155, -2155, -2155, -2155,    11, -2155,  1029,   763,  5049,
     358,   768,  1035, 12307, 13607, 13607, 13607, -2155, 12307, -2155,
   -2155, -2155, -2155, 13607, -2155, 12307, -2155, -2155, 12307, -2155,
   -2155, -2155, -2155, -2155, -2155,   769,   778,  1036, -2155, -2155,
    7434, -2155, -2155, -2155, -2155,   779,  7434, 12307, 12307, 12307,
     783, 12307, 12307, 12307,   784, 12307, 12307, 12307, 12307, 12307,
   12307, 12307, 13607, 12307, 12307, 12307, 12307,  6508,   785, -2155,
   -2155,  9659, -2155, -2155, -2155,   782,  6508,  7560, 13607, -2155,
   -2155, -2155, -2155, -2155,   411,   411,   411,   411,   411,   411,
     411,   411,   411,   411,   411,   411,   411,   411,   411,   411,
     411,   411,   411,   411,   411,   411,   411,   411,   411,   411,
     450,   411,   411,   411,   411,   411,   787,   411,   411,   788,
     488,   455,   455,   455, -2155, -2155, -2155,   411,   411,    26,
     854,   856,   860,   791,   951,     1,   -12,  7560,   926,   488,
     488,   455,   800,   411,   411,   802,   803,   807, -2155, -2155,
   -2155, 12307,  7823, 12307, 12307,  8086,    17,   873,    27, -2155,
   -2155,   804, -2155,  5659, -2155, -2155, -2155, -2155, -2155,   104,
   12307,  9659,  9659,   813,   815,  8349,  6508,  6508,  6508, -2155,
   -2155, -2155, -2155,   816, -2155,   814,   820,  8612,   817, 10726,
    1084,  7560,   821,    19,   822,   823,  -138,  -138,  -138, 12307,
   12307,   283, -2155,   401,  -138, 10989,   405,  9659,  9659, 12307,
    6508,  6508,  6508,   580,    12,  1083,   826, -2155,  1088,  1090,
   -2155,   828, -2155,   829,   830, -2155, -2155,   831,  6508, -2155,
   12307,  6771, -2155,  1094,   833,   838,   843,   844,  1103,  1106,
     851, 12307,   853, 12307, 12307,    80, 12307,   848, -2155,   918,
   12307, 12307, 12307, -2155,   411, 12307,  2063,   111, -2155, 12307,
   -2155,   411,   411,   411,   855,   861,   862,   411,   411,   411,
     411,   411,   411,   411, -2155,   411, -2155, -2155, -2155, -2155,
     411,   411,   863,   864,   411,   865, -2155,   858,  1115,  1125,
     866, -2155, -2155,  1127,  1126,  1130,  1129,   875, 15808, 13607,
   -2155,  9659, 12307, -2155, -2155,  7560,  7560, -2155,   869,  7434,
     488,  1134, -2155, -2155, -2155, -2155, -2155, -2155, 12307, 12307,
     419,  7560,  1136,   421,   876,  2396,   880,  1151,    35,   892,
   -2155,   893, 13805, 12307, -2155,  2446,  -107, -2155,    92,   -14,
     169,  8807, -2155,   227, -2155,   112,  9070,  4710,  9328,  -101,
       9,  1062, -2155,    17,   894, 12307,   895, 16324, 16349, 16374,
   12307, 16399, 16424, 16449, 12307, 16474, 16499, 16524, 16549, 16574,
   16599, 16624,   260, 16649, 16674, 16699, 11292,  1157, 12307,  9659,
    5917, -2155,  -206, 12307,  1160,  1161,   902, 12307, 12307, 12307,
   12307, 12307, 12307, 12307, 12307, 12307, 12307, 12307, 12307, 12307,
   12307, 12307, 12307, 12307,  9659, 12307, 12307, 12307, 12307, 12307,
   12307, 12307, 12307,  9659,  9659,   903, 12307, 12307, 13607, 12307,
   13607,  7560, 13607, 13607, 13607,   904,   905,   909,   910, 12307,
      86, -2155, 11079, 12307,   911,   913,   914,   138,   915,  7560,
    7034,  7560,   916, 13607, 13607,  9659,    17,  7434,    17,   922,
    9659,   922, -2155,   922, 16724, -2155,   -54,   917,   105,  1121,
   -2155,  1182, 12307, 12307, 12307, 12307, 12307, 12307, 12307, 12307,
   12307, 12307, 12307, 12307, 12307, 12307,  8875, 12307, 12307, 12307,
   12307, 12307,    17, 12307, 12307,    58, -2155,   546, 16749,   189,
     519, 12307, 12307, 12307, -2155,  1185,  1188,  1188,  5250,   931,
   12307, 12307, 12307, 12307,    23,  9659,  9659, 15836,   932,  1191,
   -2155,   930, -2155, -2155,  -188, -2155, -2155,  9591,  9948,  -138,
    -138,   358,   358,  -146, 10989, 10989, 12307, 10691,   -90, -2155,
     521,   525, 16774,  1195,  1197,  1201, 12307, 12307,  1198, 12307,
   -2155, -2155, 12307, 11044, -2155, -2155,  9659,  9659,  9659, 12307,
    1203, 16799,   940, 12307,  9659, 12307, 12307, 12307, -2155, -2155,
   12307, 16824, 12307, 16849, 16874,  1014, 10310, -2155,   942,  6177,
   16899, 16924, 12307,   922, -2155, 12307,    17, 12307, 12307,    58,
   15919, 13607, 13607, 13607, 13607, 13607, 13607, 13607, 13607, 13607,
   12307, 13607, 13607, 13607, 13607,    15,  7434, 13607, 13607, 13607,
      17,    17, -2155, -2155,  9659, -2155,   943, 12383, -2155,   944,
   12488, 12307, -2155,   947,   529, 16949, 13669,   950,   531, 12307,
    1211,   949,  7560, 16974, 15946, -2155, -2155, -2155, -2155, -2155,
   -2155,   948,  1215,   187,  1217, -2155, -2155, -2155,  9659,   181,
   12307, -2155, -2155, -2155,    17, 12307, 12307,    58,   957, -2155,
     961,   -59,   488,    24,   488, -2155,   959, 11647, -2155,   160,
    9659,    17, 12307, 12307,    58,  1224,  9659,  1225,  9659, 12307,
    1226, 13607,    17, 11337,    58, 12307, -2155, 12307,  1227, -2155,
      17,  1228, 13607, 12307,   969,   970, -2155, 12307, 10668,  7434,
    1229,  1232,  1233, 16999,  1234,  1235,  1236, 17024,  1237,  1238,
    1239,  1240,  1241,  1242,  1243, -2155, 12307,  1244,  1245,  1246,
   -2155, 12307, 17049,  9659,    41,  9659, 11906, -2155, -2155,  1251,
   15892, 15892, 15892, 15892, 15892, 15892, 15892, 15892, 15892, 15892,
   15892, 15892, 11021, 15892, 15892, 15892, 15892,  1017,   711, 15892,
   15892, 15892, 11368, 12977, 13201, 13602, 13730,  5917,   992,  1009,
      93,  9659, 13764, 13798,   711, 13832,   711,  1005,  1007,  1011,
     320,  9659, 12307, 12307, 12307, 17824, -2155,   711,  1018, 12165,
   14648, 12307, 12307, 12307,  1015, 12307,  5445, -2155, -2155, 12307,
    1012,   173,   711,   512,  1024,  -126,   532,  1284, -2155,    58,
     711,  7560,  1023,  6440,  6703,   376,   498,   447,   447,   350,
     350,   350,   350,   350,   350,   508,   508,  9659,   -40, -2155,
     -40,   -40,   922,   922,   922,  1021, 17074, 15973,   506,  9659,
   -2155,  1287,  1026,  1027, 17099, 17124, 17149, 12307,  7560,  1293,
    1292,  1188, 10378, 17174, 14677, 17199, 17224, -2155, 12307,   541,
     548,  9659,  1028, -2155, 12550, -2155, 12655, 12717,  -138, 12307,
   12307, -2155, -2155,  1030,  1031, 10989,  3399,  1153,    -2,  -138,
   13805,  1034,  1037,  1300, 12307,  1302, -2155, 12307, 17249, 14706,
   -2155, 16000, 12822, 16027, -2155,   551,   555,   557, 14735, -2155,
   -2155, -2155,  3158,   569, 16054, 16081, 13866, 17274,  1304, 17299,
    1305,  1306,  1043, 12307, 12884, 12307, 12307, -2155, -2155, 15892,
     -40,  1044,   517,    28,   231,   264,   231,  1050,  1051,  1045,
     711,   711,  1046, 13900,   711,   711,   711,   711, 12307,   711,
    1313, -2155,  1049,  1061,   272,   -68,  1060,   585, -2155, -2155,
   -2155, -2155, 17324, 12989,  1058,  1131,  1326,  1164, 11434,  1065,
    1067,  1331,  7560, 14764, -2155, 12307,  1333,   191,    79,    58,
      21,  7434, 12307,  1334, -2155,   587,  1291,  1294,  7560, 14793,
      37,  1071, 17349, 16108,   445, 12307, 12307,  1080,  1077,  1085,
    1079,  9138, -2155, -2155, -2155, -2155, 13607,   336,  1078, 17374,
   16135,  1086, -2155,   370, -2155,   398, 13934, -2155, -2155, -2155,
    1081, -2155,  1089, 14822, 13968, -2155,    71, -2155, -2155, 17824,
   -2155,   124, 15892, 12307,   711,  -138,  7560,  7560,  1346,  7560,
    7560,  7560,  1348,  7560,  7560,  7560,  7560,  7560,  7560,  7560,
    7493,  7560,  7560,  7560,  3196,  1350, -2155,   358,  5917, -2155,
   -2155, -2155, -2155, -2155, -2155, -2155, -2155, -2155, -2155, -2155,
   -2155, -2155, -2155, -2155, 12307, -2155, -2155, -2155, -2155, -2155,
   -2155, -2155, -2155, -2155, 12307, 12307, 12307, 12307, 12307, -2155,
   -2155, -2155,   589, 12307, 12307, -2155, 12307, -2155,  7560, 13607,
   13607, -2155,   591, 14851, 14880, 14909,  1087, -2155, -2155, -2155,
    1158, 14938, 14967, 14996, 12307, 15025,   593, -2155, 15054, 12307,
   12307, -2155, -2155, -2155,    58, -2155,    58, 12307, 12307,  1097,
   -2155,  7560,   411, -2155, -2155, -2155, 12307, 12307,   597,    58,
     353,   184, 12307, 12307, -2155,   711,   601,  7560,  9659,  9659,
    1357,  1358,  1359,  2176, -2155, -2155,  1361, -2155,  1362,  1104,
   17824,  1098,  1365, -2155,  1378,  1379,  3312,  1385,  1387,   603,
      66, -2155, 13051, -2155, -2155,   -53, 14002, 14036, -2155, -2155,
   15083,  -179,   728,  1391, 11692,  1100,  1394,  1137, -2155, -2155,
     -61, -2155,    16,   162,    -2,   358,   358,  7560, 17824, -2155,
    3343,  1132,  1298,  1398, -2155,  1400,  1403,  1299,  1404, -2155,
   -2155,  1406,  1408,  1409, 12307,  1411,  7560,  1413,  7560,  7560,
    1412, 14070, -2155,  6966,  1938,    58, 12307, 12307,    58,    58,
   -2155,  9659, -2155, -2155, -2155, -2155, 13607, -2155, -2155, 12307,
   13607, -2155, -2155, -2155, -2155, 17824, -2155,  1149,  1147, 13607,
   -2155, 13607, -2155,    58, 13607,  1159, -2155,  1152,  1418, -2155,
    1162,   488,  1163, 11789, -2155,  3531,  1165,  7560, -2155,  1166,
   -2155, 15112, -2155, -2155, 12307,  1422,   483, 12307,  1423,  1426,
      19,  1424,  1168,  1432,  3681, -2155,   711,   411,   411,  1433,
   -2155, -2155,  1175,  1176,  1173, -2155,  1438, -2155, -2155, -2155,
   -2155, -2155, -2155,    58,   417,   958, 12307, 16162, 17399, 12307,
    5724, 12307,  9659,  1177,   607,  1440,   164,    58, -2155,  1180,
   12307,  1442,  1446, 12307,    58, 11951,  1447, 12307,  9917,   711,
    5982, 12307, 12307, 12307,  1189,  1181, -2155,  1452, 17424,  1454,
     127,  1319,  1319,  7560,  1456,  1457,  1458,  7560,   -96,  1459,
    1460,  1461,  1463,  1465,  1466, -2155, 12307,  1471,  1472,  1474,
   -2155,  1481,  1218, 15892, 15892, 15892, 15892, 15892, 15892,   711,
   14104, 14138, 14172,  1221,   711,   711, -2155, -2155, -2155, -2155,
     124,   711,  1360,  1363,  1364, 15141,  1289, -2155,  7434, -2155,
   17449, 15892,  1230,  -194, 17824, 15892, -2155,  1485,   711, 17824,
   17824, -2155,   680, -2155,    58, -2155, 17474, 16189, -2155,   711,
    1489,   609,   610,  7560,  7560,  7560,  1493,  1492, -2155, -2155,
     333, 12307,  7560,  7560,  7560, -2155,  1231,  1247,  1494,  1496,
    1499, -2155, 12307, 12307, 12307,  1248,  1249,  1250,  1254,  1258,
   -2155,  3734,  7560, -2155, 12307,  1354, -2155, -2155,  1501, 10989,
      -2,  1256,  1257,  1262,  1502, -2155,  9659,  1259, -2155, -2155,
   -2155,  1264, 12307, 12307, -2155, -2155, 16216,  7560,  1503,  7560,
    1504,  1316, -2155, 12307, 12307, 12307, -2155,   726,  1509,   656,
     385,  1260,  2975,  1261, 12307,     7,   711,  1268,   711,  1263,
   -2155, -2155,  7434, -2155, 12307,  1270, -2155, -2155,  4034, -2155,
   -2155,  1265,  1531, -2155,  4109, -2155,  1274,  1534,   222,  4178,
   -2155,    19, -2155,   611, -2155, 12307, -2155, -2155,   333,  1907,
    2293, -2155,  1282, 12307, 12307,  7560,  1279, -2155,   325,   414,
    1544, 17499,  1545,  1284, 17524,  1283,   617,   619, 17549,   620,
    1546,  1549, -2155, -2155, 13607,  1297,  1552, 17574, -2155, -2155,
   14206,  1301, -2155, -2155,  5177,  6245, 17824, -2155,  1550,   411,
    8086, -2155, -2155, -2155, 17824, 17824, 17824, -2155,   124, -2155,
    1558, -2155, -2155,  -138,  1559,  1561,  1562, -2155, -2155, -2155,
    1420,     6,  1462,  1564, -2155, -2155, -2155, -2155, -2155, -2155,
    7756, -2155, -2155, -2155,  1568,  1569, -2155, -2155, -2155, -2155,
   -2155, -2155, -2155, 12307, 12307, 12307, -2155, -2155, -2155,  1181,
   -2155,  1308,  1309,  1310, -2155,  1469, -2155, -2155, -2155, -2155,
   12307,  1315,  1307, -2155, -2155, 12307, 12307,   711,   353, -2155,
   -2155, -2155, -2155,  1314,  1317,  1578,   -96,  1579, 12307, -2155,
    7560, 17824,  1441,  1443,   988,  9659,  9659, 12307, -2155,  6245,
   15170, 17599,  8018,   358,   358, 12307, 12307, 12307, -2155,   147,
    1312, 17624,   872, -2155, -2155, 15199,   247, -2155, -2155, -2155,
   -2155,   621,  9659, 12307,  4390,  4413,  1583,  1585, -2155,  1587,
   -2155,  7560,  8281,   224, 17649, 12307, 12307, -2155, -2155, 10016,
   -2155, 13607, 12307, -2155, 13607, 17824, 10279,  7434,  1320, -2155,
   -2155, -2155, -2155,  1328,  1321, 15228, 12307, 13669, -2155, 13669,
    7560, -2155, -2155,    58,    21,  7434, 12307,  1591, -2155,  1592,
   -2155,    19, 16243,  7560, 13607,  1593,   711, -2155,  1330,   711,
   12307, 14240, 14274,   627, -2155, 12307, 12307,  1332, -2155,  1337,
   -2155,  1359,  1594,  1597,  1601,  1379,  1602, -2155, -2155,  1603,
   12307, -2155, -2155, 12307, 12048,  1604, 12307, -2155, -2155,  1342,
    2293,   629,  5383,  1605, -2155, -2155,   486, -2155, -2155, -2155,
    1464,  1607,  1345,  1347,  1351, -2155, -2155, 12307,  1610, -2155,
   15892, 15892, 14308, 12307, 12307, 12307,  1352, 15892, -2155,  1353,
   17674, 16270, -2155, -2155,  9659,  9659, -2155,  1616, -2155, 17824,
    1617, 12307, 12307,  1355, -2155,   635,   637, 15864,  1622,  1623,
    1366, -2155, -2155, 12307,  1367,  1368, 15257, 15286, 16297,  1624,
    7560,  1626,  1370,  1371,  1388, 12307,  1625,   639, 15315, -2155,
   -2155, -2155, -2155, -2155,  1467, -2155, 12307, 12307, -2155, -2155,
   12210,  9396,  4548,  1628,  1630,  1390, 15892,   711, 17824, -2155,
   -2155, -2155, -2155,     7, -2155,  7434, -2155, 15344,  1395,  1396,
    1399,  1654,  1658,  1666,  4667, -2155, -2155, -2155,  1402,  1668,
     641, -2155,  1669,  1672,   402, 17824, 12307, 12307,  1410,  7560,
     647, 17824, 17699, -2155, -2155, -2155, -2155, -2155, 17724, 14342,
   -2155, -2155, 15373,  1087,  1147,  7560,   711, -2155, 12307,  7434,
      17, -2155, -2155,  9659,  9659, 12307, 17749,  1675, -2155, -2155,
   12307, 14376, 15402, 14410, 12307,  1307, -2155, -2155, -2155,   648,
     651, -2155, -2155,  4715,  4742,  7560,   631,   633,  9659, -2155,
   -2155,   358,  8544, -2155, -2155, -2155, -2155,  1676, -2155,  1414,
    7560, 12307, 12307, -2155, 15431, -2155,  1677, -2155, 12307, 15460,
   15489,  9659, -2155,   655, -2155, -2155, -2155, -2155, -2155, -2155,
   -2155,  1419,  1680,  1434, -2155,  1681,    19, -2155, -2155, -2155,
    1508, -2155, -2155, -2155, -2155, -2155, 12307, 14444, 14478,  7560,
   -2155,  1682, 12307,  1439, -2155, 12307,  1685,  1425,  1444, -2155,
   -2155,  5089, -2155,  1445,   657,   659, 15518, -2155, -2155, 14512,
   12307, -2155, 12307, 15547,  1450, -2155,  1448, -2155, -2155,   663,
    1449,  -138,  7560,  1703,  1451,  -138,  1705,   665,  1453, -2155,
   12307, -2155,  1706,  1570, 15576, 15605, 13805,  1455, -2155,  4767,
   -2155, -2155,   666, -2155,  1715, -2155, -2155, -2155,  1716, -2155,
    1468, 17824, 12307, 12307,   667, -2155, 17824, 14546, -2155, -2155,
   -2155,  1087,  7434,  1470, -2155, -2155, -2155, 12307, 15634, 15663,
   -2155, -2155,  9659,  1719,  -138,   132, -2155, -2155,  -138,   134,
   -2155,  1720, -2155, 15692, -2155, 12307, -2155, -2155,    -2, -2155,
   -2155, -2155, -2155, 13669, -2155, 12307, 17774, 14580,    57, 12307,
    1475, -2155, -2155, 14614, -2155, -2155,   673, -2155,   250, -2155,
     290, -2155, -2155, -2155,  4996,  1476, 13805,  1478,   679, -2155,
   12307, -2155,  7560, 15721, -2155, 12307, -2155,  -138,  -138, -2155,
   -2155,    -2,  1721,  1722,  1473, 17799,   691,  1723, 15892,   300,
     335,  1479, -2155, -2155, 13607, -2155,  1486, -2155, -2155, 12307,
   12307, -2155,   694, -2155,  1488,  7560, 15750, 15779,  1724, 13607,
   13607,   697,  1725,  1727, -2155, -2155,   701, -2155,  1728, -2155,
   -2155,  1729, 13607, -2155, -2155, -2155
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -2155, -2155, -2155, -2155,   312, -2155, -2155, -2155, -2155,  -455,
   -2155, -2155, -2155, -2155, -2155, -2155, -2155, -2155, -2155, -2155,
   -2155, -2155,  -753,  -136,  4460,  3701,  -380, -2155,  1269, -2155,
   -2155, -2155, -2155, -2155, -2155, -1975, -2155,   251,    72,  -250,
   -2155,  -205, -2155,    14,   309, -2155,  1759, -2155,   921,   -51,
    1187, -2155,     4,  -657,  -161, -2155, -2155, -2155, -2155, -2155,
   -2155,   669,  1762, -2155, -2155, -2155, -2155, -2155,   772, -2154,
   -1282,  1763, -1809,  1768, -2155, -2155, -2155, -2155,  -625, -2155,
    -265, -2155, -2155, -2155, -2155,  2288, -2155, -2155, -1501,   174,
    1771, -2155,   -24, -2155, -2155,   -13, -2155, -1989,   543, -2155,
     -82,  2775,  2994,   355,  -332,   -48, -2155,   109,    74, -2155,
   -2155,   -29,   148, -1773,  -154,   971, -2155,    -3
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -601
static const yytype_int16 yytable[] =
{
     149,   651,  1731,   176,   993,   994,   487,   131,  1968,   483,
    1969,  1806,   970,   462,   327,   378,   678,   444,  1556,   175,
    1092,   175,  1557,   385,   177,   175,  1098,   433,  2097,   977,
     435,   571,   600,  1961,  2215,  1338,   380,   382,   157,   175,
     164,  1401,   166,     5,   784,   316,  2119,  1166,   317,   314,
     318,   354,   314,  1691,   309,   359,   577,   360,   341,   343,
     190,   346,   765,  2221,   854,   659,   660,     4,   194,   855,
    1539,   178,   389,   179,   659,   660,   315,  2241,  1438,  1107,
     773,  1237,   328,   358,   766,   329,  1383,   988,  1293,   309,
     175,  1546,   766,   578,   309,   767,   768,  2006,   332,   388,
    2154,   801,   622,   767,   768,  1692,  1294,   659,   660,   575,
     429,  1882,   576,   622,   493,   337,   338,  1295,  1296,  1297,
     716,   812,   152,  1298,  1299,   517,   333,   339,  1440,   995,
    1883,   340,   321,  1682,   524,   322,   323,   324,  2209,   178,
    2211,   179,   334,   335,   355,  1236,   468,  1293,   325,  1237,
    1441,   478,   478,   478,   470,   602,   361,   153,   638,   799,
     485,  1442,  1443,   659,   660,  1294,  1113,   818,   800,   159,
    1653,   150,   769,   770,   819,   151,  1295,  1296,  1297,   154,
     769,   770,  1298,  1299,   667,   999,  2200,   428,  1096,   432,
     381,   383,   155,   350,  1091,   351,   683,   978,  1383,   478,
     659,   660,  1558,  1363,   309,   156,   319,  1364,   309,  1555,
     566,   567,   568,   309,   309,   478,   928,   326,   619,   620,
    1807,   855,  1542,   467,   621,  1402,  1403,  1404,  1405,  1825,
     582,  1899,  1947,  2236,   635,   636,   637,   103,   160,   104,
     105,   106,   107,   108,   161,   958,   365,   112,   113,   366,
     115,   123,   805,   123,   494,   123,   356,   123,   466,   162,
     496,   806,   367,   476,   479,   480,  2261,   163,   673,   674,
     675,   123,   597,   747,   309,   750,   445,   821,  1556,   679,
     446,   680,   756,   123,   819,   151,   690,  1058,   386,   309,
    1390,   434,   309,   598,   436,   572,   601,   456,   457,  1339,
     785,   158,   786,   165,  -593,   167,   787,  1406,   309,   309,
    1167,   512,   309,   309,   309,   309,   357,   452,   453,   454,
     455,   191,   123,   654,   309,   656,  2222,   526,   309,   195,
     388,   663,   668,   390,  1384,  1387,   178,   169,   179,  1042,
    1383,   456,   457,   170,   309,   309,  1268,   309,   309,   309,
    1386,   705,   776,   151,   777,   456,   457,   802,   623,   803,
     624,  1201,   469,   804,   625,   309,   456,   457,   309,   623,
     178,   624,   179,   456,   457,   625,   717,   813,   718,   803,
     659,   660,   719,   814,  2217,   659,   660,   659,   660,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   616,   617,   618,   619,   620,  1104,  1114,  1115,
     900,   621,  1114,  1115,   168,   659,   660,  1929,  1847,   452,
     453,   454,  1097,   765,  1121,   452,   453,   454,   455,   452,
     453,   454,   455,   171,  1132,   807,   478,  1559,   309,   776,
     766,   777,   309,   309,   808,   766,   456,   457,  1230,   456,
     457,   767,   768,   456,   457,  1514,   767,   768,   309,   962,
     452,   453,   454,   455,   855,   788,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,   456,   457,   172,   765,   621,   984,
     826,   986,   987,   810,  1948,   337,   338,   776,   917,   777,
     659,   660,   811,   659,   660,   187,   811,   339,  1000,   766,
    1472,   345,    70,    71,    72,    73,   309,    75,    76,  1012,
     767,   768,  1935,   760,  2114,  2227,   845,    85,   769,   770,
     776,    89,   777,   769,   770,   846,   659,   660,   776,  1341,
     777,   309,   173,   659,   660,   174,  1034,  1361,   753,  1242,
     309,   890,   661,   659,   660,   478,   188,   478,   309,   478,
     478,   485,   923,   321,   925,  2228,   322,   907,   324,  1046,
     189,   452,   453,   454,   455,  2249,   309,   309,   309,   325,
     478,   478,   309,   177,   192,   177,  1211,   309,   659,   660,
    1846,  1073,  1796,   181,  -597,   811,   182,   769,   770,   183,
     307,   184,  1426,   614,   615,   715,   617,   618,   619,   620,
    2250,   855,    48,   309,   621,   456,   457,   771,   772,   955,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,  1431,  1093,   212,   193,
     621,   213,   309,   309,   214,   855,   991,   992,  1562,  1563,
     206,   776,   656,   777,   659,   660,   196,   215,   659,   660,
     855,   924,  1798,  1799,  1432,   470,   470,   894,  2085,   896,
     662,   898,   899,   855,   669,   197,   178,  2086,   179,   456,
     457,  1616,  1617,   309,   309,   309,  -595,   776,   198,   777,
     778,   309,   920,   921,   608,   609,   610,   611,   612,   613,
     614,   615,   715,   617,   618,   619,   620,   456,   457,  1389,
    1416,   621,  1337,  1041,  -596,   553,  1065,   554,   485,   478,
     485,   478,   478,   478,   478,   478,   478,   199,   478,   478,
     478,   478,  1060,   200,   478,   478,   478,   177,  1066,   659,
     660,   309,  1109,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,   201,   309,
     525,   202,   621,   715,   617,   618,   619,   620,   456,   457,
     442,  1252,   621,  1253,   443,   309,   203,  1750,  1233,   456,
     457,  1101,  1336,  1234,  1337,  2120,  2121,  2124,  2125,   963,
    2122,  1001,  2122,   204,   855,  1002,   855,   309,  1118,  1075,
     855,  1081,  1240,   309,   855,   309,  1082,   855,   485,  1130,
    1061,  1277,   776,   207,   777,   959,   855,  1136,  1278,   478,
     307,  1316,  1254,   855,  1282,  1317,   855,  1318,   205,   208,
     855,  1045,   855,  1047,  1048,  1049,  1050,  1051,  1052,  1321,
    1054,  1055,  1056,  1057,   855,   676,  1062,  1063,  1064,   677,
     309,  1547,   309,  1548,  1502,  1367,  1503,  1396,   634,  1479,
     855,  1486,   855,  1497,   855,  1826,   855,  1511,  1498,  1512,
     644,  1519,   855,  1538,   649,  1833,   855,  1651,   855,  1743,
    1744,  1830,   855,   209,   855,   855,  1831,  1853,   309,  1854,
    1856,  1936,   855,   210,  1498,   855,   855,  1988,   309,  2007,
    1540,   211,  1989,  1144,  2008,  2036,  1254,  2037,   217,  2056,
     855,  2082,   855,   309,   855,   218,   811,  2091,  2115,   310,
    1128,  2116,  2092,   855,   130,  2143,   855,  2164,   309,  2165,
     855,  1138,   855,  2173,   855,  2181,  2191,  2198,  1989,   311,
     855,   855,  1989,  2226,   309,  1735,   312,  1736,   855,  2233,
     185,  1385,  1388,   313,  2092,  1587,   309,   330,  1588,  1589,
     331,  2246,   175,   400,  2258,   309,  1989,  2268,  1254,  2259,
     352,  2271,  1989,   336,   344,  1285,  2272,   776,   309,   777,
     362,   347,  1291,  1599,   348,   320,  1303,   349,   757,   758,
    1227,  1795,  1913,  1796,  1914,  1932,   353,  1933,   363,   375,
     364,   376,   374,   377,   774,   379,  1618,   384,   401,   402,
     403,   404,   405,   406,   407,   408,   409,   391,   392,   398,
     430,   410,   411,   412,   413,   602,   399,   439,   440,   414,
     415,   416,   417,  1638,   441,   447,   448,   473,   418,   437,
     419,   474,   151,   491,   495,   493,  1271,  1655,   500,   504,
     518,   523,   561,   564,  1661,  -207,   420,  -208,  1622,   421,
     573,  -209,   574,   181,   579,   583,   182,   586,   587,   183,
     464,   184,   588,   443,   599,   464,   464,   464,   631,   309,
     632,   640,    48,   641,   464,   642,   645,  1392,   648,   681,
     650,   652,   653,   682,   684,   309,   685,   686,   687,   688,
     689,   693,   694,   450,   897,   695,  1924,  1925,   309,   698,
     696,   697,   699,   478,  1513,  1515,   700,   707,   702,   708,
     724,   742,   634,   464,   918,   741,   725,   726,   737,   738,
     740,   743,  1450,   745,   746,   744,   748,   749,   759,   464,
     751,   762,   775,   309,   309,   780,   309,   309,   309,   782,
     309,   309,   309,   309,   309,   309,   309,   783,   309,   309,
     309,   150,   823,   789,   851,  1393,   857,   858,   859,   827,
     829,   470,   891,   901,   902,   422,   423,   424,   903,   904,
     911,   565,   912,   913,   915,   919,   621,   425,   929,   931,
     932,   426,   967,   427,   123,   968,   972,   983,   982,   985,
     580,   581,  1004,  1006,  1010,   309,   478,   478,  1007,  1019,
    1021,  1035,  1032,  1068,  1070,  1074,  1080,  1084,  1085,  1089,
     456,   457,  1090,  1094,  1105,  1425,  1106,  -594,  1111,  1639,
    1122,  1124,  1127,  1135,  1137,  1140,  1145,  1141,   309,  1146,
    1147,  1149,  1150,  1151,  1153,  1154,  1155,  1156,  1157,  1158,
    1159,  1161,  1162,  1163,   309,   309,   309,  1171,  1199,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   853,   617,   618,   619,   620,  1200,  1513,  1515,
    1208,   621,  1209,   776,  1224,   777,  1210,  1229,  1218,  1829,
    1235,  1241,  1249,  1245,  1257,  1258,  1259,  1265,  1267,  1280,
    1288,  1289,  1292,  1305,   309,  1086,  1306,  1307,  1309,   470,
     470,  1326,  1328,  1329,  1330,  1335,  1344,  1345,  1484,  1485,
    1346,  1349,  1357,   309,  1359,   309,   309,  1360,  1366,   175,
     400,  1370,  1371,  1372,  1373,  1376,  1377,  1378,   309,  1382,
    1395,  1397,  1413,   478,  1398,  1419,  1420,   478,  1422,  1427,
    1421,  1430,  1434,  1453,  1435,  1457,   478,  1471,   478,  -210,
     464,   478,  1490,  1506,  1523,  1524,  1525,  1528,  1529,  1552,
    1530,   761,  1532,  1531,   309,   401,   402,   403,   404,   405,
     406,   407,   408,   409,  2128,  1533,  1534,   388,   410,   411,
     412,   413,  1536,   796,  1537,  1549,   414,   415,   416,   417,
    1553,  1566,  1554,  1567,  1568,   418,  1569,   419,   796,  1570,
    1571,  1572,   478,  1573,  1574,  1575,  1582,   309,  1577,   309,
    1579,  1594,  1595,   420,  1603,  1601,   421,  1602,  1615,  1620,
    1624,  1604,  1606,  1621,  1610,  1625,  1612,   309,  1626,  1631,
    1633,  1634,  1635,  1971,  1637,  1817,  1652,  1650,  1658,  1819,
     309,  1656,  1659,  1663,   309,  1591,  1678,  1677,  1679,  1593,
    1681,  1683,  1687,  1688,  1689,  1694,  1695,  1696,  1597,  1697,
    1598,  1698,  1699,  1600,  1244,  1838,  1838,  1701,  1702,   464,
    1703,   464,  1827,   464,   464,   464,  1704,  1716,  1705,  1721,
    1725,  1733,  1722,  1723,  1227,  1742,  1729,  1748,  1749,  1977,
    1755,  1757,  1758,  1772,   464,   464,  1759,  1774,  1780,  1788,
    1790,  1264,  1667,  1791,  1672,  1797,  1756,  1763,  1764,  1765,
     309,   309,   309,  1766,  1640,  1767,  1777,  1778,  1782,   309,
     309,   309,  1779,  1783,  1811,  1801,  1804,  1821,  1364,  1816,
    1820,  1824,   422,   423,   424,  1823,  1776,  1840,  1845,   309,
    1848,  1850,  1857,  1852,   425,  1858,  1861,  1869,   426,   796,
     427,   123,  1860,   309,  1875,  1877,  1864,  1878,  1879,  1880,
    1885,  1884,  1726,  1888,   309,  1889,   309,  1893,  1894,  1895,
    1896,  1898,  1237,  1904,  1906,  1908,  1905,  1930,   796,  1941,
    1911,  1942,  1912,  1943,  1964,  1963,  1965,  1975,  1976,  1981,
    1993,  -600,  1903,  1994,   796,   811,  -598,  1995,  1996,  1997,
    2001,  2005,  2010,  2012,  2013,  2017,  2014,  2011,   388,  2026,
    2015,  2024,  2031,  2032,  2035,  1379,   485,   485,  2039,  2040,
    2048,  2055,   309,  2050,  2065,  2041,  2066,  2043,  2044,  2051,
    2052,  1399,   464,   464,   464,   464,   464,   464,   464,   464,
     464,   478,   464,   464,   464,   464,  2067,  2053,   464,   464,
     464,  2076,   309,  2058,  2077,  2073,  2074,   309,   796,  2075,
    1876,   796,  2078,  2080,  2081,  2083,  1814,   796,  2084,  2089,
    1980,  2108,  2131,  2138,  2132,  2144,  2145,  2147,  2155,  1451,
    1452,  2158,  1454,  1455,  1456,  2159,  1458,  1459,  1460,  1461,
    1462,  1463,  1464,  2146,  1467,  1468,  1469,  2149,  -599,  2177,
    2163,  2180,  2184,  1108,  2160,  1110,  2171,  2172,  2174,  2185,
    2178,  2192,  2194,  2182,  2189,  2207,  2212,  2242,  2243,  2247,
    2264,  2269,   464,  2270,  2273,  2274,  2202,  2195,  1654,  1868,
    2218,  1719,  2244,   464,  2148,  2224,  2230,   309,  2232,  2251,
    1874,  1483,   309,   309,  2098,  2255,   309,  2260,  2070,   822,
    1907,  1685,   129,  1859,   914,   139,   140,   470,   470,  1412,
    1300,   141,  2126,  1813,   147,  1647,  1972,  1960,  1839,   309,
       0,     0,  1129,     0,  1507,     0,     0,     0,   309,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   478,     0,
    1520,   478,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   309,     0,     0,
       0,  1392,     0,     0,     0,     0,     0,     0,   388,     0,
     309,   485,     0,  1919,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1564,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   485,     0,  1578,
       0,  1580,  1581,  1954,     0,     0,     0,     0,     0,     0,
    1959,  1962,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  2136,     0,     0,     0,     0,     0,     0,  1973,
       0,   309,   309,     0,     0,   796,     0,   796,   796,     0,
    1955,   175,   400,  1957,     0,     0,     0,     0,     0,     0,
    1611,   796,     0,     0,     0,     0,     0,   309,     0,     0,
       0,     0,     0,   796,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1585,     0,   309,     0,
       0,     0,     0,     0,     0,   796,     0,   401,   402,   403,
     404,   405,   406,   407,   408,   409,     0,     0,     0,     0,
     410,   411,   412,   413,     0,     0,     0,     0,   414,   415,
     416,   417,     0,  1671,     0,  2193,   309,   418,     0,   419,
       0,     0,     0,     0,   796,     0,  1686,     0,     0,     0,
    1690,     0,   309,     0,     0,   420,     0,  2103,   421,     0,
     309,   309,   181,     0,     0,   182,     0,     0,   183,     0,
     184,     0,     0,     0,     0,     0,     0,     0,  2216,     0,
       0,    48,   309,     0,     0,   309,     0,   464,     0,  2071,
       0,     0,     0,     0,     0,   470,     0,   309,     0,     0,
       0,     0,   450,     0,     0,     0,     0,     0,   309,     0,
       0,     0,     0,     0,     0,     0,  1745,  1746,  1747,   714,
       0,     0,     0,   388,     0,  1752,  1753,  1754,     0,     0,
       0,     0,     0,  2102,     0,     0,   309,     0,     0,     0,
       0,     0,     0,     0,     0,  1770,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2175,     0,
       0,     0,  2179,     0,     0,     0,     0,     0,     0,   309,
    1787,     0,  1789,     0,   422,   423,   424,     0,     0,     0,
     464,   464,     0,     0,     0,     0,   425,     0,     0,     0,
     426,     0,   427,   123,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2208,     0,     0,     0,  2210,     0,     0,     0,   309,
       0,     0,     0,   776,     0,   777,  1834,     0,  1844,     0,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,   796,  1586,     0,     0,     0,  1867,     0,
       0,     0,     0,     0,  2239,  2240,     0,     0,     0,   309,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2201,     0,     0,     0,
       0,   478,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   309,     0,     0,     0,   478,   478,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   464,     0,   478,
       0,   464,     0,     0,     0,     0,     0,     0,     0,     0,
     464,     0,   464,     0,     0,   464,     0,     0,     0,     0,
       0,     0,  1605,  1910,     0,     0,     0,   175,   400,     0,
       0,     0,  1918,     0,     0,   603,   604,   605,   606,   607,
     608,   609,   610,   611,   612,   613,   614,   615,   715,   617,
     618,   619,   620,     0,     0,  1526,     0,   621,     0,     0,
       0,     0,     0,     0,  1944,     0,   464,     0,     0,     0,
       0,     0,     0,   401,   402,   403,   404,   405,   406,   407,
     408,   409,     0,  2253,     0,     0,   410,   411,   412,   413,
       0,     0,     0,  1970,   414,   415,   416,   417,  2265,  2267,
       0,     0,     0,   418,     0,   419,  1979,     0,     0,     0,
       0,  2275,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   420,     0,     0,   421,     0,     0,   396,   181,     0,
       0,   182,   781,     0,   183,     0,   184,     0,     0,     0,
     438,     0,     0,     0,     0,     0,     0,    48,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,   465,   450,     0,
     621,   475,     0,     0,     0,     0,   481,     0,     0,     0,
       0,     0,   798,   486,     0,     0,   488,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2049,     0,   497,   498,   499,     0,   501,
     502,   503,     0,   505,   506,   507,   508,   509,   510,   511,
       0,   513,   514,   515,   516,     0,     0,     0,     0,   520,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     422,   423,   424,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   425,     0,     0,     0,   426,     0,   427,   123,
       0,     0,  2090,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2099,     0,
     464,   464,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1834,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   464,     0,     0,  1844,   589,
     591,   593,   594,   520,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2133,     0,     0,     0,     0,   628,   520,
     520,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   647,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   657,   658,     0,
       0,     0,  1844,   658,     0,   520,   520,   672,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,   691,   520,
     621,     0,     0,     0,     0,  2176,     0,     0,     0,   701,
       0,   703,   704,     0,   706,     0,     0,     0,   709,   710,
     711,     0,     0,   713,     0,     0,     0,   720,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   464,     0,     0,   464,     0,     0,     0,   520,
     755,     0,     0,     0,     0,     0,     0,     0,   796,     0,
     796,     0,     0,     0,     0,     0,   763,   764,     0,     0,
       0,     0,     0,     0,     0,   464,     0,     0,     0,     0,
       0,   797,     0,     0,     0,  1844,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   828,     0,     0,     0,     0,   833,     0,
       0,   464,   837,     0,     0,     0,     0,     0,  1844,     0,
       0,     0,     0,     0,     0,     0,   852,   591,     0,     0,
       0,   856,     0,     0,     0,   860,   861,   862,   863,   864,
     865,   866,   867,   868,   869,   870,   871,   872,   873,   874,
     875,   876,   877,   879,   880,   881,   882,   883,   884,   885,
     886,   887,   887,     0,   892,   893,     0,   895,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   905,     0,     0,
     909,   910,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   887,     0,     0,     0,     0,   520,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     933,   934,   935,   936,   937,   938,   939,   940,   941,   942,
     943,   944,   945,   946,   948,   950,   951,   952,   953,   954,
       0,   956,   957,     0,     0,     0,     0,     0,     0,   964,
     965,   966,     0,     0,     0,     0,     0,     0,   973,   974,
     975,   976,     0,   520,   520,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   589,   713,   996,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1008,  1009,     0,  1011,     0,     0,
    1013,     0,     0,     0,   520,   520,   520,  1018,     0,     0,
       0,  1022,   520,  1024,  1025,  1026,   521,     0,  1027,     0,
    1029,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1039,     0,     0,  1040,     0,   956,   957,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1053,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   520,     0,     0,     0,     0,     0,     0,  1072,
       0,     0,     0,     0,     0,     0,     0,  1083,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   796,     0,     0,
       0,     0,     0,     0,     0,     0,   520,   592,  1099,     0,
     521,     0,     0,  1102,  1103,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   521,   521,   520,     0,
    1119,  1120,     0,     0,   520,     0,   520,  1126,     0,     0,
       0,  1119,     0,  1133,     0,  1134,     0,     0,     0,     0,
       0,  1139,     0,     0,   796,  1142,     0,     0,     0,     0,
       0,     0,   521,   521,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1160,     0,     0,   796,     0,  1164,
       0,   948,     0,  1168,     0,     0,   521,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1320,   464,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   520,
     464,   464,     0,     0,     0,     0,     0,     0,     0,   520,
    1213,  1214,  1215,   464,     0,     0,     0,     0,     0,  1221,
    1222,  1223,  1470,  1225,   520,   522,     0,  1228,     0,     0,
       0,     0,     0,     0,     0,     0,   521,   603,   604,   605,
     606,   607,   608,   609,   610,   611,   612,   613,   614,   615,
     715,   617,   618,   619,   620,   520,     0,     0,     0,   621,
       0,   776,     0,   777,     0,     0,     0,   520,     0,     0,
    1802,     0,     0,     0,     0,  1263,     0,     0,     0,     0,
    1270,     0,     0,     0,     0,     0,  1276,     0,     0,   520,
       0,     0,     0,     0,     0,     0,     0,  1286,  1287,     0,
       0,     0,     0,  1290,     0,     0,     0,     0,     0,     0,
       0,     0,  1308,     0,   592,  1310,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   629,   630,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1535,   878,
       0,  1331,     0,  1333,  1334,     0,     0,     0,   888,   889,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   670,   671,     0,     0,     0,  1355,     0,     0,  1565,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     922,     0,     0,     0,     0,   521,  1375,     0,     0,     0,
       0,     0,     0,  1381,     0,     0,     0,     0,     0,     0,
    1394,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   949,     0,  1417,  1418,     0,     0,     0,     0,   520,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
     521,   521,   621,     0,     0,     0,     0,     0,     0,     0,
       0,  1448,     0,     0,     0,   754,     0,     0,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,   521,   521,   521,     0,     0,     0,     0,     0,   521,
       0,     0,  1473,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1474,  1475,  1476,  1477,  1478,     0,     0,     0,
       0,  1480,  1481,     0,  1482,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1495,     0,     0,     0,     0,  1500,  1501,   521,
       0,     0,     0,     0,     0,  1504,  1505,     0,     0,     0,
       0,     0,     0,     0,  1509,  1510,     0,  1609,     0,     0,
    1516,  1517,     0,     0,     0,     0,   520,   520,     0,     0,
       0,     0,     0,   521,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   715,   617,   618,
     619,   620,     0,     0,     0,   521,   621,     0,     0,     0,
       0,   521,  1551,   521,   926,   603,   604,   605,   606,   607,
     608,   609,   610,   611,   612,   613,   614,   615,   715,   617,
     618,   619,   620,     0,     0,     0,     0,   621,     0,     0,
       0,     0,  1576,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1516,  1517,     0,     0,   949,   520,
    1169,     0,     0,     0,     0,     0,     0,  1592,     0,   979,
     980,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,  1608,     0,   621,     0,  1020,   521,     0,     0,     0,
       0,     0,  1614,     0,   989,  1619,   521,     0,     0,     0,
    1015,  1016,  1017,     0,     0,     0,     0,  1627,  1023,     0,
       0,   521,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1641,     0,     0,  1644,   520,  1648,
     520,     0,     0,     0,     0,     0,     0,     0,  1657,     0,
       0,  1660,   521,  1657,     0,  1664,  1666,     0,     0,  1674,
    1675,  1676,     0,     0,   521,     0,     0,     0,  1067,     0,
    1768,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1700,     0,   521,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1095,   603,   604,   605,   606,   607,   608,   609,
     610,   611,   612,   613,   614,   615,   715,   617,   618,   619,
     620,     0,     0,     0,  1117,   621,     0,     0,     0,     0,
    1123,     0,  1125,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1751,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1760,  1761,  1762,     0,     0,     0,     0,     0,     0,     0,
    1769,     0,  1771,     0,     0,     0,     0,  1775,     0,     0,
       0,     0,     0,     0,   520,     0,     0,     0,     0,     0,
    1784,  1785,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1792,  1793,  1794,     0,     0,     0,     0,     0,     0,
       0,     0,  1805,     0,     0,  1202,   521,     0,     0,     0,
       0,     0,  1815,     0,     0,  1212,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1832,     0,     0,     0,     0,     0,     0,
       0,  1841,  1842,   603,   604,   605,   606,   607,   608,   609,
     610,   611,   612,   613,   614,   615,   715,   617,   618,   619,
     620,  1248,     0,     0,     0,   621,     0,     0,     0,     0,
       0,     0,     0,  1256,     0,     0,     0,     0,  1872,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1279,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
       0,  1890,  1891,  1892,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1897,     0,
       0,     0,     0,  1900,  1901,     0,     0,     0,     0,     0,
       0,     0,     0,   521,   521,     0,  1909,     0,     0,     0,
    1818,     0,     0,   520,   520,  1917,     0,     0,     0,     0,
       0,     0,     0,  1926,  1927,  1928,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     520,  1938,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1900,  1901,     0,     0,  1952,     0,     0,
    1956,     0,     0,     0,  1958,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1967,  1424,     0,     0,     0,     0,
       0,     0,     0,     0,  1974,  1822,   521,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1985,     0,
       0,     0,     0,  1991,  1992,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1998,     0,
       0,  1999,  1998,     0,  2002,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   779,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2016,     0,     0,     0,     0,
       0,  2021,  2022,  2023,  1828,     0,     0,     0,     0,     0,
       0,     0,   520,   520,     0,   521,     0,   521,     0,  2033,
    2034,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2042,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2054,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2059,  2060,     0,     0,   713,   520,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1521,  1522,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   906,     0,     0,  2087,  2088,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,  2101,     0,   621,     0,
       0,   520,   520,  2106,     0,     0,     0,     0,  2109,     0,
       0,     0,  2113,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   520,     0,   960,     0,
       0,     0,     0,     0,     0,  1590,     0,     0,     0,  2134,
    2135,   521,     0,     0,     0,     0,  2139,     0,     0,   520,
       0,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,  2151,     0,     0,     0,     0,     0,
    2156,     0,     0,  2157,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1939,     0,  2168,     0,
    2169,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1646,     0,  1649,     0,  2183,  1940,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
    2196,  2197,   621,     0,     0,  1873,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2203,     0,     0,     0,     0,
     520,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2214,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1991,     0,     0,     0,  2223,   180,     0,
     186,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2235,     0,
       0,     0,     0,  2238,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     521,   521,     0,     0,     0,     0,     0,  2256,  2257,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2064,     0,     0,   521,     0,     0,
    1781,  1172,  1173,  1174,  1175,  1176,  1177,  1178,  1179,  1180,
    1181,  1182,  1183,     0,  1185,  1186,  1187,  1188,     0,  1190,
    1191,  1192,  1193,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1205,     0,  1207,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1217,   463,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1231,  1232,     0,     0,     0,     0,     0,     0,
       0,  1243,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,   603,   604,   605,   606,   607,
     608,   609,   610,   611,   612,   613,   614,   615,   715,   617,
     618,   619,   620,  2079,     0,     0,     0,   621,     0,   521,
     521,     0,     0,     0,   527,   528,   529,   530,   531,   532,
     533,   534,   535,   536,   537,   538,   539,   540,   541,   542,
     543,   544,   545,   546,   547,   548,   549,   550,   551,   552,
     555,   556,   557,   558,   559,   560,     0,   562,   563,     0,
       0,  2117,     0,     7,     8,     0,   521,   569,   570,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   584,   585,  1340,  1342,  1343,  2118,  1915,
    1916,  1347,  1348,     0,     0,  1351,  1352,  1353,  1354,     0,
    1356,     0,     0,     0,     0,  1362,     0,     0,     0,     0,
       0,     0,     0,  2190,     0,     0,  1937,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   521,   521,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,   521,     0,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,     0,     0,
       0,    45,    46,    47,    48,     0,   521,     0,     0,    50,
       0,     0,     0,  1447,     0,  1449,     0,     0,   790,    58,
       0,     0,    61,   791,   712,   792,   793,     0,   794,     0,
       0,   721,   722,   723,     0,     0,     0,   727,   728,   729,
     730,   731,   732,   733,     0,   734,    82,     0,     0,     0,
     735,   736,     0,     0,   739,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2029,  2030,
       0,     0,     0,    99,   100,   101,     0,     0,     0,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   715,   617,   618,   619,   620,     0,     0,     0,
       0,   621,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2063,     0,   521,     0,     0,
       0,     0,     0,     0,     0,     0,  1518,   603,   604,   605,
     606,   607,   608,   609,   610,   611,   612,   613,   614,   615,
     715,   617,   618,   619,   620,     0,     0,     0,     0,   621,
     816,     0,     0,     0,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   715,   617,   618,
     619,   620,  2229,     0,     0,     0,   621,  2104,  2105,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   715,   617,   618,   619,   620,     0,     0,     0,
       0,   621,  2127,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   219,   175,   400,  2142,   449,     0,   930,   220,
     221,   222,     0,     0,   223,   224,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   394,   242,   243,   244,   245,   246,   247,   248,
     249,     0,     0,     0,     0,     0,  2162,  1628,     0,   401,
     402,   403,   404,   405,   406,   407,   408,   409,   255,   256,
     257,   258,   410,   411,   412,   413,   259,     0,     0,     0,
     414,   415,   416,   417,     0,     0,     0,     0,     0,   418,
       0,   419,   264,   265,   266,     0,     0,     0,     0,     0,
    1668,     0,     0,     0,     0,   267,    27,   420,   268,     0,
     421,     0,     0,     0,   181,     0,     0,   182,     0,     0,
     183,     0,   184,     0,     0,     0,  2206,     0,     0,     0,
       0,     0,     0,    48,  1706,  1707,  1708,  1709,  1710,  1711,
    1712,     0,     0,     0,     0,  1717,  1718,     0,     0,     0,
       0,     0,  1720,     0,   450,     0,     0,     0,     0,     0,
       0,     0,  1728,     0,     0,     0,  1732,     0,     0,  1734,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1741,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,   451,     0,
     621,     0,     0,     7,     8,   282,   422,   423,   424,   283,
       0,     0,     0,     0,     0,   285,   286,   287,   425,   288,
     289,   290,   426,     0,   427,   123,     0,   452,   453,   454,
     455,  1800,     0,  1803,     0,     0,     0,  1810,     0,  1812,
       0,     0,   291,   395,     0,     0,     0,     0,     0,   293,
       0,   456,   457,     0,   458,     0,   459,     0,     0,     0,
     460,   296,     0,     0,     0,     0,     0,     0,     0,     0,
    1835,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,     0,     0,
       0,    45,    46,    47,    48,     0,     0,     0,     0,    50,
       0,     0,     0,     0,     0,  1238,     0,     0,   790,    58,
    2009,   602,    61,   791,     0,   792,   793,     0,   794,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    82,     0,  1255,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   715,   617,   618,   619,   620,     0,  1902,     0,
       0,   621,     0,    99,   100,   101,     0,  1865,   219,     6,
     400,     0,  1866,   692,     0,   220,   221,   222,     0,     0,
     223,   224,   225,   226,   227,   228,   229,   230,   231,   232,
     233,   234,   235,   236,   237,   238,   239,   240,   241,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,     0,     0,     0,   401,   402,   403,   404,   405,
     406,   407,   408,   409,   255,   256,   257,   258,   410,   411,
     412,   413,   259,   260,     0,     0,   414,   415,   416,   417,
     971,     0,   261,   262,   263,   418,     0,   419,   264,   265,
     266,     0,     0,     0,     0,     0,     0,  1982,     0,     0,
    1983,   267,    27,   420,   268,     0,   421,     0,     0,     0,
     269,     0,     0,   270,     0,     0,   271,     0,   272,     0,
       0,     0,     0,     0,     0,    44,     0,     0,     0,   273,
     274,   275,     0,     0,   276,     0,     0,     0,     0,     0,
       0,     0,     0,   277,     0,    59,    60,     0,   278,     0,
     279,  2018,  2019,   280,     0,     0,  1439,     0,  2025,    70,
      71,    72,    73,    74,    75,    76,    77,    78,    79,    80,
      81,     0,     0,     0,    85,     0,     0,     0,    89,     0,
       0,     0,     0,     0,     0,   603,   604,   605,   606,   607,
     608,   609,   610,   611,   612,   613,   614,   615,   853,   617,
     618,   619,   620,   281,     0,     0,     0,   621,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2068,  2069,     0,
       0,   282,   422,   423,   424,   283,   284,   602,     0,     0,
       0,   285,   286,   287,   425,   288,   289,   290,   426,     0,
     427,   123,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   291,   519,
       0,     0,  1508,     0,     0,   293,     0,  2100,     0,     0,
     370,     0,     0,     0,     0,   595,     0,   296,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   219,     6,   400,
       0,     0,  1645,     0,   220,   221,   222,     0,     0,   223,
     224,   225,   226,   227,   228,   229,   230,   231,   232,   233,
     234,   235,   236,   237,   238,   239,   240,   241,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,     0,     0,     0,   401,   402,   403,   404,   405,   406,
     407,   408,   409,   255,   256,   257,   258,   410,   411,   412,
     413,   259,   260,     0,     0,   414,   415,   416,   417,     0,
       0,   261,   262,   263,   418,     0,   419,   264,   265,   266,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     267,    27,   420,   268,     0,   421,     0,     0,     0,   269,
       0,     0,   270,     0,     0,   271,     0,   272,     0,     0,
       0,     0,     0,     0,    44,     0,     0,     0,   273,   274,
     275,     0,     0,   276,     0,     0,     0,  1629,  1630,     0,
       0,     0,   277,     0,    59,    60,     0,   278,     0,   279,
       0,     0,   280,     0,     0,     0,     0,     0,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
       0,     0,     0,    85,     0,     0,     0,    89,     0,     0,
       0,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   616,   617,   618,   619,   620,     0,
       0,     0,   281,   621,     0,   602,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2248,
     282,   422,   423,   424,   283,   284,     0,     0,     0,     0,
     285,   286,   287,   425,   288,   289,   290,   426,     0,   427,
     123,     0,     0,  1730,     0,     0,     0,     0,     0,     0,
       0,     0,  1737,     0,     0,     0,     0,   291,   519,     0,
       0,     0,     0,     0,   293,   219,     6,   400,     0,   370,
       0,     0,   220,   221,   222,     0,   296,   223,   224,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,     0,
       0,     0,  1669,   402,   403,   404,   405,   406,   407,   408,
     409,   255,   256,   257,   258,   410,   411,   412,   413,   259,
     260,     0,     0,   414,   415,   416,   417,     0,     0,   261,
     262,   263,   418,     0,   419,   264,   265,   266,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   267,    27,
     420,   268,     0,   421,     0,     0,     0,   269,     0,     0,
     270,     0,     0,   271,     0,   272,     0,     0,     0,     0,
       0,     0,    44,     0,     0,     0,   273,   274,   275,     0,
       0,   276,     0,     0,     0,     0,     0,     0,     0,     0,
     277,     0,    59,    60,     0,   278,     0,   279,     0,  1870,
     280,     0,     0,     0,     0,     0,    70,    71,    72,    73,
      74,    75,    76,    77,    78,    79,    80,    81,     0,     0,
       0,    85,     0,     0,     0,    89,     0,     0,     0,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   853,   617,   618,   619,   620,     0,     0,     0,
     281,   621,     0,     0,     0,  1036,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   282,   422,
     423,   424,   283,   284,     0,     0,     0,     0,   285,   286,
     287,   425,   288,   289,   290,   426,     0,   427,   123,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   291,   292,     0,     0,     0,
       0,     0,   293,     0,     0,     0,     0,   370,   219,     6,
     400,  1670,     0,     0,   296,   220,   221,   222,     0,     0,
     223,   224,   225,   226,   227,   228,   229,   230,   231,   232,
     233,   234,   235,   236,   237,   238,   239,   240,   241,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,     0,     0,     0,   401,   402,   403,   404,   405,
     406,   407,   408,   409,   255,   256,   257,   258,   410,   411,
     412,   413,   259,   260,     0,     0,   414,   415,   416,   417,
       0,     0,   261,   262,   263,   418,     0,   419,   264,   265,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   267,    27,   420,   268,     0,   421,     0,     0,     0,
     269,     0,     0,   270,     0,     0,   271,     0,   272,     0,
       0,     0,     0,     0,     0,    44,     0,     0,     0,   273,
     274,   275,     0,     0,   276,     0,     0,     0,     0,     0,
       0,     0,     0,   277,     0,    59,    60,     0,   278,     0,
     279,     0,     0,   280,     0,     0,     0,     0,     0,    70,
      71,    72,    73,    74,    75,    76,    77,    78,    79,    80,
      81,     0,     0,     0,    85,     0,     0,     0,    89,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   715,   617,   618,   619,   620,     0,     0,     0,
       0,   621,     0,   281,     0,     0,     0,     0,  1246,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   282,   422,   423,   424,   283,   284,     0,     0,     0,
       0,   285,   286,   287,   425,   288,   289,   290,   426,     0,
     427,   123,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   291,   292,
       0,     0,     0,     0,     0,   293,     0,     0,     0,     0,
     370,   219,     6,   369,   295,     0,     0,   296,   220,   221,
     222,     0,     0,   223,   224,   225,   226,   227,   228,   229,
     230,   231,   232,   233,   234,   235,   236,   237,   238,   239,
     240,   241,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   255,   256,   257,
     258,     0,     0,     0,     0,   259,   260,     0,     0,     0,
       0,     0,     0,     0,     0,   261,   262,   263,     0,     0,
       0,   264,   265,   266,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   267,    27,     0,   268,     0,     0,
       0,     0,     0,   269,     0,     0,   270,     0,     0,   271,
       0,   272,     0,     0,     0,     0,     0,     0,    44,     0,
       0,     0,   273,   274,   275,     0,     0,   276,     0,     0,
       0,     0,     0,     0,     0,     0,   277,     0,    59,    60,
       0,   278,     0,   279,     0,     0,   280,     0,     0,     0,
       0,     0,    70,    71,    72,    73,    74,    75,    76,    77,
      78,    79,    80,    81,     0,     0,     0,    85,     0,     0,
       0,    89,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,     0,   281,     0,     0,     0,
       0,  1247,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   282,     0,     0,     0,   283,   284,
       0,     0,     0,     0,   285,   286,   287,     0,   288,   289,
     290,     0,     0,     0,   123,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   291,   292,     0,     0,     0,     0,     0,   293,     0,
       0,     0,     0,   370,   219,     6,     0,   371,     0,   692,
     296,   220,   221,   222,     0,     0,   223,   224,   225,   226,
     227,   228,   229,   230,   231,   232,   233,   234,   235,   236,
     237,   238,   239,   240,   241,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     255,   256,   257,   258,     0,     0,     0,     0,   259,   260,
       0,     0,     0,     0,     0,     0,     0,     0,   261,   262,
     263,     0,     0,     0,   264,   265,   266,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   267,    27,     0,
     268,     0,     0,     0,     0,     0,   269,     0,     0,   270,
       0,     0,   271,     0,   272,     0,     0,     0,     0,     0,
       0,    44,     0,     0,     0,   273,   274,   275,     0,     0,
     276,     0,     0,     0,     0,     0,     0,     0,     0,   277,
       0,    59,    60,     0,   278,     0,   279,     0,     0,   280,
       0,     0,     0,     0,     0,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,     0,     0,     0,
      85,     0,     0,     0,    89,   603,   604,   605,   606,   607,
     608,   609,   610,   611,   612,   613,   614,   615,   715,   617,
     618,   619,   620,     0,     0,     0,     0,   621,     0,   281,
       0,     0,     0,     0,  1584,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   282,     0,     0,
       0,   283,   284,     0,     0,     0,     0,   285,   286,   287,
       0,   288,   289,   290,     0,     0,     0,   123,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   291,   519,     0,     0,     0,     0,
       0,   293,     0,     0,     0,     0,   370,   219,     6,   369,
       0,   595,     0,   296,   220,   221,   222,     0,     0,   223,
     224,   225,   226,   227,   228,   229,   230,   231,   232,   233,
     234,   235,   236,   237,   238,   239,   240,   241,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   255,   256,   257,   258,     0,     0,     0,
       0,   259,   260,     0,     0,     0,     0,     0,     0,     0,
       0,   261,   262,   263,     0,     0,     0,   264,   265,   266,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     267,    27,     0,   268,     0,     0,     0,     0,     0,   269,
       0,     0,   270,     0,     0,   271,     0,   272,     0,     0,
       0,     0,     0,     0,    44,     0,     0,     0,   273,   274,
     275,     0,     0,   276,     0,     0,     0,     0,     0,     0,
       0,     0,   277,     0,    59,    60,     0,   278,     0,   279,
       0,     0,   280,     0,     0,     0,     0,     0,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
       0,     0,     0,    85,     0,     0,     0,    89,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,     0,   281,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     282,     0,     0,     0,   283,   284,     0,     0,     0,     0,
     285,   286,   287,     0,   288,   289,   290,     0,     0,     0,
     123,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   291,   292,     0,
       0,     0,     0,     0,   293,     0,     0,     0,     0,   370,
     219,     6,     0,   916,     0,     0,   296,   220,   221,   222,
       0,     0,   223,   224,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   255,   256,   257,   258,
       0,     0,     0,     0,   259,   260,     0,     0,     0,     0,
       0,     0,     0,     0,   261,   262,   263,     0,     0,     0,
     264,   265,   266,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   267,    27,     0,   268,     0,     0,     0,
       0,     0,   269,     0,     0,   270,     0,     0,   271,     0,
     272,     0,     0,     0,     0,     0,     0,    44,     0,     0,
       0,   273,   274,   275,     0,     0,   276,     0,     0,     0,
       0,     0,     0,     0,     0,   277,     0,    59,    60,   400,
     278,     0,   279,     0,     0,   280,     0,     0,     0,     0,
       0,    70,    71,    72,    73,    74,    75,    76,    77,    78,
      79,    80,    81,     0,     0,     0,    85,     0,     0,     0,
      89,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   401,   402,   403,   404,   405,   406,
     407,   408,   409,     0,     0,   281,     0,   410,   411,   412,
     413,     0,     0,     0,     0,   414,   415,   416,   417,     0,
       0,     0,     0,   282,   418,     0,   419,   283,   284,     0,
       0,     0,     0,   285,   286,   287,     0,   288,   289,   290,
       0,     0,   420,   123,     0,   421,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     291,   292,     0,     0,     0,     0,     0,   293,     0,     0,
       0,     0,   294,   219,     6,     0,   295,     0,     0,   296,
     220,   221,   222,     0,     0,   223,   224,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   241,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   255,
     256,   257,   258,     0,     0,     0,     0,   259,   260,     0,
       0,     0,     0,     0,     0,     0,     0,   261,   262,   263,
       0,     0,     0,   264,   265,   266,     0,     0,     0,     0,
       0,   422,   423,   424,     0,     0,   267,    27,     0,   268,
       0,     0,     0,   425,     0,   269,     0,   426,   270,   427,
       0,   271,     0,   272,     0,     0,     0,     0,     0,     0,
      44,     0,     0,     0,   273,   274,   275,     0,     0,   276,
       0,     0,     0,     0,     0,     0,     0,     0,   277,     0,
      59,    60,     0,   278,     0,   279,     0,     0,   280,     0,
       0,     0,     0,     0,    70,    71,    72,    73,    74,    75,
      76,    77,    78,    79,    80,    81,     0,     0,     0,    85,
       0,     0,     0,    89,     0,   603,   604,   605,   606,   607,
     608,   609,   610,   611,   612,   613,   614,   615,   715,   617,
     618,   619,   620,     0,     0,     0,     0,   621,   281,  1465,
       0,     0,     0,     0,     0,     0,     0,     0,  1466,     0,
       0,     0,     0,     0,     0,     0,   282,     0,     0,     0,
     283,   284,     0,     0,     0,     0,   285,   286,   287,     0,
     288,   289,   290,     0,     0,     0,   123,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   291,   292,     0,     0,     0,     0,     0,
     293,     0,     0,     0,     0,   370,   219,     6,     0,   295,
       0,     0,   296,   220,   221,   222,     0,     0,   223,   224,
     225,   226,   227,   228,   229,   230,   231,   232,   233,   234,
     235,   236,   237,   238,   239,   240,   241,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   255,   256,   257,   258,     0,     0,     0,     0,
     259,   260,     0,     0,     0,     0,     0,     0,     0,     0,
     261,   262,   263,     0,     0,     0,   264,   265,   266,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   267,
      27,     0,   268,     0,     0,     0,     0,     0,   269,     0,
       0,   270,     0,     0,   271,     0,   272,     0,     0,     0,
       0,     0,     0,    44,     0,     0,     0,   273,   274,   275,
       0,     0,   276,     0,     0,     0,     0,     0,     0,     0,
       0,   277,     0,    59,    60,     0,   278,     0,   279,     0,
       0,   280,     0,     0,     0,     0,     0,    70,    71,    72,
      73,    74,    75,    76,    77,    78,    79,    80,    81,     0,
       0,     0,    85,     0,     0,     0,    89,     0,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,   281,  1886,     0,     0,     0,     0,     0,     0,     0,
       0,  1887,     0,     0,     0,     0,     0,     0,     0,   282,
       0,     0,     0,   283,   284,     0,     0,     0,     0,   285,
     286,   287,     0,   288,   289,   290,     0,     0,     0,   123,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   291,   519,     0,     0,
       0,     0,     0,   293,     0,     0,     0,     0,   370,   219,
       6,     0,   590,     0,     0,   296,   220,   221,   222,     0,
       0,   223,   224,   225,   226,   227,   228,   229,   230,   231,
     232,   233,   234,   235,   236,   237,   238,   239,   240,   241,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   255,   256,   257,   258,     0,
       0,     0,     0,   259,   260,     0,     0,     0,     0,     0,
       0,     0,     0,   261,   262,   263,     0,     0,     0,   264,
     265,   266,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   267,    27,     0,   268,     0,     0,     0,     0,
       0,   269,     0,     0,   270,     0,     0,   271,     0,   272,
       0,     0,     0,     0,     0,     0,    44,     0,     0,     0,
     273,   274,   275,     0,     0,   276,     0,     0,     0,     0,
       0,     0,     0,     0,   277,     0,    59,    60,     0,   278,
       0,   279,     0,     0,   280,     0,     0,     0,     0,     0,
      70,    71,    72,    73,    74,    75,    76,    77,    78,    79,
      80,    81,     0,     0,     0,    85,     0,     0,     0,    89,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,   281,     0,     0,     0,  1922,     0,
       0,     0,     0,  1923,     0,     0,     0,     0,     0,     0,
       0,     0,   282,     0,     0,     0,   283,   284,     0,     0,
       0,     0,   285,   286,   287,     0,   288,   289,   290,     0,
       0,     0,   123,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   291,
     519,     0,     0,     0,     0,     0,   293,     0,     0,     0,
       0,   370,   219,     6,     0,     0,   595,     0,   296,   220,
     221,   222,     0,     0,   223,   224,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   255,   256,
     257,   258,     0,     0,     0,     0,   259,   260,     0,     0,
       0,     0,     0,     0,     0,     0,   261,   262,   263,     0,
       0,     0,   264,   265,   266,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   267,    27,     0,   268,     0,
       0,     0,     0,     0,   269,     0,     0,   270,     0,     0,
     271,     0,   272,     0,     0,     0,     0,     0,     0,    44,
       0,     0,     0,   273,   274,   275,     0,     0,   276,     0,
       0,     0,     0,     0,     0,     0,     0,   277,     0,    59,
      60,     0,   278,     0,   279,     0,     0,   280,     0,     0,
       0,     0,     0,    70,    71,    72,    73,    74,    75,    76,
      77,    78,    79,    80,    81,     0,     0,     0,    85,     0,
       0,     0,    89,   603,   604,   605,   606,   607,   608,   609,
     610,   611,   612,   613,   614,   615,   715,   617,   618,   619,
     620,     0,     0,     0,     0,   621,     0,   281,     0,     0,
       0,  1945,     0,     0,     0,     0,  1946,     0,     0,     0,
       0,     0,     0,     0,     0,   282,     0,     0,     0,   283,
     284,     0,     0,     0,     0,   285,   286,   287,     0,   288,
     289,   290,     0,     0,     0,   123,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   291,   292,     0,     0,     0,     0,     0,   293,
       0,     0,     0,     0,   633,   219,     6,     0,   295,     0,
       0,   296,   220,   221,   222,     0,     0,   223,   224,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   255,   256,   257,   258,     0,     0,     0,     0,   259,
     260,     0,     0,     0,     0,     0,     0,     0,     0,   261,
     262,   263,     0,     0,     0,   264,   265,   266,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   267,    27,
       0,   268,     0,     0,     0,     0,     0,   269,     0,     0,
     270,     0,     0,   271,     0,   272,     0,     0,     0,     0,
       0,     0,    44,     0,     0,     0,   273,   274,   275,     0,
       0,   276,     0,     0,     0,     0,     0,     0,     0,     0,
     277,     0,    59,    60,     0,   278,     0,   279,     0,     0,
     280,     0,     0,     0,     0,     0,    70,    71,    72,    73,
      74,    75,    76,    77,    78,    79,    80,    81,     0,     0,
       0,    85,     0,     0,     0,    89,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
     281,     0,     0,     0,  2129,     0,     0,     0,     0,  2130,
       0,     0,     0,     0,     0,     0,     0,     0,   282,     0,
       0,     0,   283,   284,     0,     0,     0,     0,   285,   286,
     287,     0,   288,   289,   290,     0,     0,     0,   123,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   291,   292,     0,     0,     0,
       0,     0,   293,     0,     0,     0,     0,   643,   219,     6,
       0,   295,     0,     0,   296,   220,   221,   222,     0,     0,
     223,   224,   225,   226,   227,   228,   229,   230,   231,   232,
     233,   234,   235,   236,   237,   238,   239,   240,   241,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   255,   256,   257,   258,     0,     0,
       0,     0,   259,   260,     0,     0,     0,     0,     0,     0,
       0,     0,   261,   262,   263,     0,     0,     0,   264,   265,
     266,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   267,    27,     0,   268,     0,     0,     0,     0,     0,
     269,     0,     0,   270,     0,     0,   271,     0,   272,     0,
       0,     0,     0,     0,     0,    44,     0,     0,     0,   273,
     274,   275,     0,     0,   276,     0,     0,     0,     0,     0,
       0,     0,     0,   277,     0,    59,    60,     0,   278,     0,
     279,     0,     0,   280,     0,     0,     0,     0,     0,    70,
      71,    72,    73,    74,    75,    76,    77,    78,    79,    80,
      81,     0,     0,     0,    85,     0,     0,     0,    89,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   715,   617,   618,   619,   620,     0,     0,     0,
       0,   621,     0,   281,     0,     0,     0,     0,     0,     0,
       0,     0,   809,     0,     0,     0,     0,     0,     0,     0,
       0,   282,     0,     0,     0,   283,   284,     0,     0,     0,
       0,   285,   286,   287,     0,   288,   289,   290,     0,     0,
       0,   123,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   291,   519,
       0,     0,     0,     0,     0,   293,     0,     0,     0,     0,
     370,   219,     6,     0,   947,     0,  1423,   296,   220,   221,
     222,     0,     0,   223,   224,   225,   226,   227,   228,   229,
     230,   231,   232,   233,   234,   235,   236,   237,   238,   239,
     240,   241,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   255,   256,   257,
     258,     0,     0,     0,     0,   259,   260,     0,     0,     0,
       0,     0,     0,     0,     0,   261,   262,   263,     0,     0,
       0,   264,   265,   266,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   267,    27,     0,   268,     0,     0,
       0,     0,     0,   269,     0,     0,   270,     0,     0,   271,
       0,   272,     0,     0,     0,     0,     0,     0,    44,     0,
       0,     0,   273,   274,   275,     0,     0,   276,     0,     0,
       0,     0,     0,     0,     0,     0,   277,     0,    59,    60,
       0,   278,     0,   279,     0,     0,   280,     0,     0,     0,
       0,     0,    70,    71,    72,    73,    74,    75,    76,    77,
      78,    79,    80,    81,     0,     0,     0,    85,     0,     0,
       0,    89,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,     0,   281,     0,     0,     0,
       0,     0,     0,     0,     0,   815,     0,     0,     0,     0,
       0,     0,     0,     0,   282,     0,     0,     0,   283,   284,
       0,     0,     0,     0,   285,   286,   287,     0,   288,   289,
     290,     0,     0,     0,   123,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   291,   519,     0,     0,     0,     0,     0,   293,   219,
       6,     0,     0,   370,     0,     0,   220,   221,   222,     0,
     296,   223,   224,   225,   226,   227,   228,   229,   230,   231,
     232,   233,   234,   235,   236,   237,   238,   239,   240,   241,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   255,   256,   257,   258,     0,
       0,     0,     0,   259,   260,     0,     0,     0,     0,     0,
       0,     0,     0,   261,   262,   263,     0,     0,     0,   264,
     265,   266,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   267,    27,     0,   268,     0,     0,     0,     0,
       0,   269,     0,     0,   270,     0,     0,   271,     0,   272,
       0,     0,     0,     0,     0,     0,    44,     0,     0,     0,
     273,   274,   275,     0,     0,   276,     0,     0,     0,     0,
       0,     0,     0,     0,   277,     0,    59,    60,     0,   278,
       0,   279,     0,     0,   280,     0,     0,     0,     0,     0,
      70,    71,    72,    73,    74,    75,    76,    77,    78,    79,
      80,    81,     0,     0,     0,    85,     0,     0,     0,    89,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,   281,     0,     0,     0,     0,     0,
       0,     0,     0,   817,     0,     0,     0,     0,     0,     0,
       0,     0,   282,     0,     0,     0,   283,   284,     0,     0,
       0,     0,   285,   286,   287,     0,   288,   289,   290,     0,
       0,     0,   123,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   291,
     519,     0,     0,     0,     0,     0,   293,     0,     0,     0,
       0,   370,   219,     6,     0,     0,  2062,     0,   296,   220,
     221,   222,     0,     0,   223,   224,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   255,   256,
     257,   258,     0,     0,     0,     0,   259,   260,     0,     0,
       0,     0,     0,     0,     0,     0,   261,   262,   263,     0,
       0,     0,   264,   265,   266,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   267,    27,     0,   268,     0,
       0,     0,     0,     0,   269,     0,     0,   270,     0,     0,
     271,     0,   272,     0,     0,     0,     0,     0,     0,    44,
       0,     0,     0,   273,   274,   275,     0,     0,   276,     0,
       0,     0,     0,     0,     0,     0,     0,   277,     0,    59,
      60,     0,   278,     0,   279,     0,     0,   280,     0,     0,
       0,     0,     0,    70,    71,    72,    73,    74,    75,    76,
      77,    78,    79,    80,    81,     0,     0,     0,    85,     0,
       0,     0,    89,   603,   604,   605,   606,   607,   608,   609,
     610,   611,   612,   613,   614,   615,   715,   617,   618,   619,
     620,     0,     0,     0,     0,   621,     0,   281,     0,     0,
       0,     0,     0,     0,     0,     0,   989,     0,     0,     0,
       0,     0,     0,     0,     0,   282,     0,     0,     0,   283,
     284,     0,     0,     0,     0,   285,   286,   287,     0,   288,
     289,   290,     0,     0,     0,   123,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   291,   519,     0,     0,     0,     0,     0,   293,
     219,   175,   400,     0,   370,     0,     0,   220,   221,   222,
       0,   296,   223,   224,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     394,   242,   243,   244,   245,   246,   247,   248,   249,     0,
       0,     0,     0,     0,     0,     0,     0,   401,   402,   403,
     404,   405,   406,   407,   408,   409,   255,   256,   257,   258,
     410,   411,   412,   413,   259,     0,     0,     0,   414,   415,
     416,   417,     0,     0,     0,     0,     0,   418,     0,   419,
     264,   265,   266,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   267,    27,   420,   268,     0,   421,   219,
     175,   400,     0,     0,     0,     0,   220,   221,   222,     0,
       0,   223,   224,   225,   226,   227,   228,   229,   230,   231,
     232,   233,   234,   235,   236,   237,   238,   239,   240,   394,
     242,   243,   244,   245,   246,   247,   248,   249,     0,     0,
       0,     0,     0,     0,     0,     0,   401,   402,   403,   404,
     405,   406,   407,   408,   409,   255,   256,   257,   258,   410,
     411,   412,   413,   259,     0,     0,     0,   414,   415,   416,
     417,     0,     0,     0,     0,     0,   418,     0,   419,   264,
     265,   266,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   267,    27,   420,   268,     0,   421,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   282,   422,   423,   424,   283,     0,     0,
       0,     0,     0,   285,   286,   287,   425,   288,   289,   290,
     426,     0,   427,   123,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     291,   395,     0,     0,     0,     0,     0,   293,     0,     0,
       0,     0,   370,     0,     0,     0,  1665,     0,     0,   296,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   990,     0,     0,     0,     0,     0,     0,
       0,     0,   282,   422,   423,   424,   283,     0,     0,     0,
       0,     0,   285,   286,   287,   425,   288,   289,   290,   426,
       0,   427,   123,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   291,
    1950,     0,     0,     0,     0,     0,   293,     0,     0,     0,
       0,   370,   219,   175,   400,  1951,     0,     0,   296,   220,
     221,   222,     0,     0,   223,   224,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   394,   242,   243,   244,   245,   246,   247,   248,
     249,     0,     0,     0,     0,     0,     0,     0,     0,  1669,
     402,   403,   404,   405,   406,   407,   408,   409,   255,   256,
     257,   258,   410,   411,   412,   413,   259,     0,     0,     0,
     414,   415,   416,   417,     0,     0,     0,     0,     0,   418,
       0,   419,   264,   265,   266,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   267,    27,   420,   268,     0,
     421,   219,   175,   400,     0,     0,     0,     0,   220,   221,
     222,     0,     0,   223,   224,   225,   226,   227,   228,   229,
     230,   231,   232,   233,   234,   235,   236,   237,   238,   239,
     240,   394,   242,   243,   244,   245,   246,   247,   248,   249,
       0,     0,     0,     0,     0,     0,     0,     0,   401,   402,
     403,   404,   405,   406,   407,   408,   409,   255,   256,   257,
     258,   410,   411,   412,   413,   259,     0,     0,     0,   414,
     415,   416,   417,     0,     0,     0,     0,     0,   418,     0,
     419,   264,   265,   266,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   267,    27,   420,   268,     0,   421,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   282,   422,   423,   424,   283,
       0,     0,     0,     0,     0,   285,   286,   287,   425,   288,
     289,   290,   426,     0,   427,   123,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   291,   395,     0,     0,     0,     0,     0,   293,
       0,     0,     0,     0,   370,     0,     0,     0,  1834,     0,
       0,   296,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1033,     0,     0,     0,     0,
       0,     0,     0,     0,   282,   422,   423,   424,   283,     0,
       0,     0,     0,     0,   285,   286,   287,   425,   288,   289,
     290,   426,     0,   427,   123,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   291,   395,     0,     0,     0,     0,     0,   293,   219,
     175,     0,   393,   370,     0,     0,   220,   221,   222,     0,
     296,   223,   224,   225,   226,   227,   228,   229,   230,   231,
     232,   233,   234,   235,   236,   237,   238,   239,   240,   394,
     242,   243,   244,   245,   246,   247,   248,   249,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   255,   256,   257,   258,     0,
       0,     0,     0,   259,     7,     8,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   264,
     265,   266,     0,     0,     0,     0,     0,     0,     0,   219,
     175,     0,   267,    27,     0,   268,   220,   221,   222,     0,
       0,   223,   224,   225,   226,   227,   228,   229,   230,   231,
     232,   233,   234,   235,   236,   237,   238,   239,   240,   394,
     242,   243,   244,   245,   246,   247,   248,   249,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   255,   256,   257,   258,     0,
       0,     0,     0,   259,     0,     0,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,   264,
     265,   266,    45,    46,    47,    48,     0,     0,     0,     0,
      50,     0,   267,    27,     0,   268,     0,     0,     0,   790,
      58,     0,     0,    61,   791,     0,   792,   793,     0,   794,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   282,     0,     0,     0,   283,    82,     0,     0,
       0,     0,   285,   286,   287,     0,   288,   289,   290,     0,
       0,     0,   123,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    99,   100,   101,     0,     0,   291,
     395,     0,     0,     0,     0,     0,   293,     0,     0,     0,
       0,   370,     0,     0,     0,     0,     0,     0,   296,     0,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   282,  1143,     0,     0,   283,     0,     0,     0,
       0,     0,   285,   286,   287,     0,   288,   289,   290,     0,
       0,   997,   123,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   291,
     395,     0,     0,     0,     0,     0,   293,     0,     0,     0,
       0,   370,   219,   175,     0,   646,     0,     0,   296,   220,
     221,   222,     0,     0,   223,   224,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   394,   242,   243,   244,   245,   246,   247,   248,
     249,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   255,   256,
     257,   258,     0,     0,     0,     0,   259,     7,     8,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   264,   265,   266,     0,     0,     0,     0,     0,
       0,     0,   219,   175,     0,   267,    27,   908,   268,   220,
     221,   222,     0,     0,   223,   224,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   394,   242,   243,   244,   245,   246,   247,   248,
     249,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   255,   256,
     257,   258,     0,     0,     0,     0,   259,     0,     0,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,   264,   265,   266,    45,    46,    47,    48,     0,
       0,     0,     0,    50,     0,   267,    27,     0,   268,     0,
       0,     0,   790,    58,     0,     0,    61,   791,     0,   792,
     793,     0,   794,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   282,     0,     0,     0,   283,
      82,     0,     0,     0,     0,   285,   286,   287,     0,   288,
     289,   290,     0,     0,     0,   123,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    99,   100,   101,
       0,     0,   664,   665,     0,     0,     0,     0,     0,   293,
       0,     0,     0,     0,   666,     0,     0,     0,   340,     0,
       0,   296,     0,   603,   604,   605,   606,   607,   608,   609,
     610,   611,   612,   613,   614,   615,   715,   617,   618,   619,
     620,     0,     0,     0,     0,   621,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   282,  1184,     0,     0,   283,
       0,     0,     0,     0,     0,   285,   286,   287,     0,   288,
     289,   290,     0,     0,  1014,   123,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   291,   395,     0,     0,     0,     0,     0,   293,
     219,   175,     0,     0,   370,     0,     0,   220,   221,   222,
       0,   296,   223,   224,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     394,   242,   243,   244,   245,   246,   247,   248,   249,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   255,   256,   257,   258,
       0,     0,     0,     0,   259,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     264,   265,   266,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   267,    27,     0,   268,   219,   175,     0,
    1374,     0,     0,     0,   220,   221,   222,     0,     0,   223,
     224,   225,   226,   227,   228,   229,   230,   231,   232,   233,
     234,   235,   236,   237,   238,   239,   240,   394,   242,   243,
     244,   245,   246,   247,   248,   249,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   255,   256,   257,   258,     0,     0,     0,
       0,   259,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   264,   265,   266,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     267,    27,     0,   268,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   715,   617,   618,
     619,   620,     0,   282,     0,     0,   621,   283,     0,     0,
       0,     0,   850,   285,   286,   287,     0,   288,   289,   290,
       0,     0,     0,   123,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     291,   395,     0,     0,     0,     0,     0,   293,     0,     0,
       0,     0,   370,  1131,     0,     0,     0,     0,     0,   296,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1194,     0,     0,     0,     0,     0,     0,
     282,     0,     0,     0,   283,     0,     0,     0,     0,     0,
     285,   286,   287,     0,   288,   289,   290,     0,     0,     0,
     123,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   291,   395,     0,
       0,     0,     0,     0,   293,   219,   175,     0,  1550,   370,
       0,     0,   220,   221,   222,     0,   296,   223,   224,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   394,   242,   243,   244,   245,
     246,   247,   248,   249,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   255,   256,   257,   258,     0,     0,     0,     0,   259,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   264,   265,   266,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   267,    27,
       0,   268,   219,   175,     0,  1607,     0,     0,     0,   220,
     221,   222,     0,     0,   223,   224,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   394,   242,   243,   244,   245,   246,   247,   248,
     249,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   255,   256,
     257,   258,     0,     0,     0,     0,   259,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   264,   265,   266,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   267,    27,     0,   268,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   715,   617,   618,   619,   620,     0,   282,     0,
       0,   621,   283,     0,     0,     0,     0,  1112,   285,   286,
     287,     0,   288,   289,   290,     0,     0,     0,   123,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   291,   395,     0,     0,     0,
       0,     0,   293,     0,   219,   175,     0,   370,     0,     0,
       0,   220,   221,   222,   296,     0,   223,   224,   225,   226,
     227,   228,   229,   230,   231,   232,   233,   234,   235,   236,
     237,   238,   239,   240,   394,   242,   243,   244,   245,   246,
     247,   248,   249,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   282,     0,     0,     0,   283,
     255,   256,   257,   258,     0,   285,   286,   287,   259,   288,
     289,   290,     0,     0,     0,   123,     0,     0,     0,     0,
       0,     0,     0,     0,   264,   265,   266,     0,     0,     0,
       0,     0,   291,   395,     0,     0,     0,   267,    27,   293,
     268,   219,   175,     0,   370,     0,     0,     0,   220,   221,
     222,   296,     0,   223,   224,   225,   226,   227,   228,   229,
     230,   231,   232,   233,   234,   235,   236,   237,   238,   239,
     240,   394,   242,   243,   244,   245,   246,   247,   248,   249,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   255,   256,   257,
     258,     0,     0,     0,     0,   259,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   264,   265,   266,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   267,    27,     0,   268,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,   282,     0,     0,
     621,   283,     0,     0,     0,     0,  1170,   285,   286,   287,
       0,   288,   289,   290,     0,     0,     0,   123,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   291,   395,     0,     0,     0,     0,
       0,   293,     0,   219,   175,     0,   370,  1662,     0,     0,
     220,   221,   222,   296,     0,   223,   224,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   394,   242,   243,   244,   245,   246,   247,
     248,   249,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   282,     0,     0,     0,   283,   255,
     256,   257,   258,     0,   285,   286,   287,   259,   288,   289,
     290,     0,     0,     0,   123,     0,     0,     0,     0,     0,
       0,     0,     0,   264,   265,   266,     0,     0,     0,     0,
       0,   291,   395,     0,     0,     0,   267,    27,   293,   268,
     219,   175,     0,   370,  2000,     0,     0,   220,   221,   222,
     296,     0,   223,   224,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     394,   242,   243,   244,   245,   246,   247,   248,   249,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   255,   256,   257,   258,
       0,     0,     0,     0,   259,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     264,   265,   266,     0,     0,     0,     7,     8,     0,     0,
       0,     0,     0,   267,    27,     0,   268,   603,   604,   605,
     606,   607,   608,   609,   610,   611,   612,   613,   614,   615,
     715,   617,   618,   619,   620,     0,   282,     0,     0,   621,
     283,     0,     0,     0,     0,  1219,   285,   286,   287,     0,
     288,   289,   290,     0,     0,     0,   123,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   291,   395,     0,     0,     0,     0,     0,
     293,     0,     0,     0,     0,   370,     0,     0,     0,  2061,
       0,     0,   296,     0,     0,     0,     0,     0,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,     7,     8,     0,    45,    46,    47,    48,     0,     0,
       0,     0,    50,     0,     0,     0,     0,     0,     0,     0,
       0,   790,    58,   282,     0,    61,   791,   283,   792,   793,
       0,   794,     0,   285,   286,   287,     0,   288,   289,   290,
       0,     0,     0,   123,     0,     0,     0,     0,     0,    82,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     291,   395,     0,     7,     8,     0,     0,   293,     0,     0,
       0,     0,   370,     0,     0,     0,    99,   100,   101,   296,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,     0,     0,     0,    45,
      46,    47,    48,     0,     0,     0,     0,    50,     0,     0,
       0,     0,     0,     0,     0,     0,   790,    58,     0,     0,
      61,   791,     0,   792,   793,     0,   794,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1069,    82,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,     7,     8,
       0,    45,    46,    47,    48,     0,     0,     0,     0,    50,
       0,    99,   100,   101,     0,     0,     0,     0,   790,    58,
       0,     0,    61,   791,     0,   792,   793,     0,   794,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    82,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       7,     8,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    99,   100,   101,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1071,     0,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,     0,     0,     0,    45,    46,    47,    48,
       0,     0,     0,     0,    50,     0,     0,     0,     0,     0,
       0,     0,     0,   790,    58,     0,     0,    61,   791,     0,
     792,   793,     0,   794,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1281,    82,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,     7,     8,     0,    45,    46,
      47,    48,     0,     0,     0,     0,    50,     0,    99,   100,
     101,     0,     0,     0,     0,   790,    58,     0,     0,    61,
     791,     0,   792,   793,     0,   794,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    82,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     7,     8,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      99,   100,   101,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1283,     0,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
       0,     0,     0,    45,    46,    47,    48,     0,     0,     0,
       0,    50,     0,     0,     0,     0,     0,     0,     0,     0,
     790,    58,     0,     0,    61,   791,     0,   792,   793,     0,
     794,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1284,    82,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,     7,     8,     0,    45,    46,    47,    48,     0,
       0,     0,     0,    50,     0,    99,   100,   101,     0,     0,
       0,     0,   790,    58,     0,     0,    61,   791,     0,   792,
     793,     0,   794,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      82,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     8,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    99,   100,   101,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1314,     0,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,     0,     0,     0,
      45,    46,    47,    48,     0,     0,     0,     0,    50,     0,
       0,     0,     0,     0,     0,     0,     0,   790,    58,     0,
       0,    61,   791,     0,   792,   793,     0,   794,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1332,    82,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,     0,
       0,     0,    45,    46,    47,    48,     0,     0,     0,     0,
      50,     0,    99,   100,   101,     0,     0,     0,     0,   790,
      58,     0,     0,    61,   791,     0,   792,   793,     0,   794,
       0,     0,    -4,     1,     0,     0,    -4,     0,     0,     0,
       0,     0,     0,     0,     0,    -4,    -4,    82,     0,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   715,   617,   618,   619,   620,     0,     0,     0,
       0,   621,     0,     0,    99,   100,   101,     0,     0,    -4,
      -4,    -4,  1195,     0,     0,     0,     0,     0,     0,  1369,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      -4,    -4,    -4,     0,     0,     0,     0,    -4,    -4,     0,
       0,     0,     0,    -4,     0,     0,     0,     0,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,     0,    -4,    -4,     0,    -4,
       0,     0,     0,     0,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
       0,  1541,    -4,    -4,    -4,    -4,    -4,     0,     0,    -4,
       0,    -4,     0,    -4,    -4,     0,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
       0,     0,    -4,    -4,    -4,     0,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
       0,     0,     0,    -4,    -4,    -4,     0,     0,     0,    -4,
       0,     0,     0,     0,    -4,    -4,    -4,    -4,     0,     0,
      -4,     0,    -4,     0,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,     0,     6,
       0,     0,     0,     0,    -4,    -4,    -4,    -4,     7,     8,
       0,     0,     0,     0,     0,     0,    -4,     0,    -4,    -4,
       0,     0,     0,   603,   604,   605,   606,   607,   608,   609,
     610,   611,   612,   613,   614,   615,   715,   617,   618,   619,
     620,     0,     9,    10,    11,   621,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1196,     0,     0,     0,
       0,     0,     0,    12,    13,    14,     0,     0,     0,     0,
      15,    16,     0,     0,     0,     0,    17,     0,     0,     0,
       0,    18,    19,    20,    21,    22,    23,    24,     0,    25,
      26,     0,    27,     0,     0,     0,     0,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,     0,     0,    44,    45,    46,    47,    48,
       0,     0,    49,     0,    50,     0,    51,    52,     0,    53,
      54,    55,    56,    57,    58,    59,    60,    61,    62,    63,
      64,    65,    66,     0,     0,    67,    68,    69,     0,    70,
      71,    72,    73,    74,    75,    76,    77,    78,    79,    80,
      81,    82,    83,    84,    85,    86,    87,    88,    89,    90,
      91,    92,    93,     0,     0,     0,    94,    95,    96,     0,
       0,     0,    97,     0,     0,     0,     0,    98,    99,   100,
     101,   175,   400,   102,     0,   103,     0,   104,   105,   106,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     117,     0,     0,     0,     0,     0,     0,   118,   119,   120,
     121,     0,     0,     0,     0,     0,     0,     0,     0,   122,
       0,   123,   124,     0,     0,     0,     0,   401,   402,   403,
     404,   405,   406,   407,   408,   409,     0,     0,     0,     0,
     410,   411,   412,   413,     0,   431,   400,     0,   414,   415,
     416,   417,     7,     8,     0,     0,     0,   418,     0,   419,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   420,     0,     0,   421,     0,
       0,     0,   181,     0,     0,   182,     0,     0,   183,     0,
     184,   401,   402,   403,   404,   405,   406,   407,   408,   409,
       0,    48,     0,     0,   410,   411,   412,   413,     0,     0,
       0,     0,   414,   415,   416,   417,     0,     0,     0,     0,
       0,   418,   450,   419,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   420,
       0,     0,   421,     0,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,     0,     0,     0,
      45,    46,    47,    48,     0,     0,     0,     0,    50,     0,
       0,     0,     0,     0,     0,     0,     0,   790,    58,     0,
       0,    61,   791,     0,   792,   793,     0,   794,     7,     8,
       0,  1077,     0,     0,   422,   423,   424,     0,     0,     0,
       0,     0,     0,     0,     0,    82,   425,     0,     0,  1078,
     426,     0,   427,   123,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   715,   617,   618,
     619,   620,    99,   100,   101,     0,   621,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1197,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   422,   423,
     424,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     425,     0,     0,     0,   426,     0,   427,     0,     0,     0,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,     0,     0,     0,    45,    46,    47,    48,
       0,     0,     0,     0,    50,     0,     0,     0,     0,     0,
       0,     0,     0,   790,    58,     0,     0,    61,   791,     0,
     792,   793,     0,   794,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    82,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,     0,     0,     0,    99,   100,
     101,     0,     0,     0,     0,  1198,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1203,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1204,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   715,   617,   618,
     619,   620,     0,     0,     0,     0,   621,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1206,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1324,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1350,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1433,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1437,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   715,   617,   618,
     619,   620,     0,     0,     0,     0,   621,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1543,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1544,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1583,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1713,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1714,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   715,   617,   618,
     619,   620,     0,     0,     0,     0,   621,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1715,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1863,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1986,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1987,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2020,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   715,   617,   618,
     619,   620,     0,     0,     0,     0,   621,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2095,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2110,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2112,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2152,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2153,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   715,   617,   618,
     619,   620,     0,     0,     0,     0,   621,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2167,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2199,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2220,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2225,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,     0,     0,     0,     0,  1220,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   715,   617,   618,   619,   620,     0,     0,     0,
       0,   621,     0,     0,     0,     0,     0,  1273,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,     0,     0,     0,     0,     0,  1312,   603,   604,   605,
     606,   607,   608,   609,   610,   611,   612,   613,   614,   615,
     715,   617,   618,   619,   620,     0,     0,     0,     0,   621,
       0,     0,     0,     0,     0,  1319,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
       0,     0,     0,     0,  1380,   603,   604,   605,   606,   607,
     608,   609,   610,   611,   612,   613,   614,   615,   715,   617,
     618,   619,   620,     0,     0,     0,     0,   621,     0,     0,
       0,     0,     0,  1400,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   715,   617,   618,
     619,   620,     0,     0,     0,     0,   621,     0,     0,     0,
       0,     0,  1436,   603,   604,   605,   606,   607,   608,   609,
     610,   611,   612,   613,   614,   615,   715,   617,   618,   619,
     620,     0,     0,     0,     0,   621,     0,     0,     0,     0,
       0,  1487,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,     0,     0,     0,     0,     0,
    1488,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,     0,     0,     0,     0,  1489,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,     0,     0,     0,     0,  1492,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   715,   617,   618,   619,   620,     0,     0,     0,
       0,   621,     0,     0,     0,     0,     0,  1493,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,     0,     0,     0,     0,     0,  1494,   603,   604,   605,
     606,   607,   608,   609,   610,   611,   612,   613,   614,   615,
     715,   617,   618,   619,   620,     0,     0,     0,     0,   621,
       0,     0,     0,     0,     0,  1496,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
       0,     0,     0,     0,  1499,   603,   604,   605,   606,   607,
     608,   609,   610,   611,   612,   613,   614,   615,   715,   617,
     618,   619,   620,     0,     0,     0,     0,   621,     0,     0,
       0,     0,     0,  1545,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   715,   617,   618,
     619,   620,     0,     0,     0,     0,   621,     0,     0,     0,
       0,     0,  1613,   603,   604,   605,   606,   607,   608,   609,
     610,   611,   612,   613,   614,   615,   715,   617,   618,   619,
     620,     0,     0,     0,     0,   621,     0,     0,     0,     0,
       0,  1724,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,     0,     0,     0,     0,     0,
    1920,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,     0,     0,     0,     0,  1934,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,     0,     0,     0,     0,  1966,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   715,   617,   618,   619,   620,     0,     0,     0,
       0,   621,     0,     0,     0,     0,     0,  2045,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,     0,     0,     0,     0,     0,  2046,   603,   604,   605,
     606,   607,   608,   609,   610,   611,   612,   613,   614,   615,
     715,   617,   618,   619,   620,     0,     0,     0,     0,   621,
       0,     0,     0,     0,     0,  2057,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
       0,     0,     0,     0,  2072,   603,   604,   605,   606,   607,
     608,   609,   610,   611,   612,   613,   614,   615,   715,   617,
     618,   619,   620,     0,     0,     0,     0,   621,     0,     0,
       0,     0,     0,  2096,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   715,   617,   618,
     619,   620,     0,     0,     0,     0,   621,     0,     0,     0,
       0,     0,  2111,   603,   604,   605,   606,   607,   608,   609,
     610,   611,   612,   613,   614,   615,   715,   617,   618,   619,
     620,     0,     0,     0,     0,   621,     0,     0,     0,     0,
       0,  2137,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,     0,     0,     0,     0,     0,
    2140,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,     0,     0,     0,     0,  2141,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,     0,     0,     0,     0,  2166,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   715,   617,   618,   619,   620,     0,     0,     0,
       0,   621,     0,     0,     0,     0,     0,  2170,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,     0,     0,     0,     0,     0,  2186,   603,   604,   605,
     606,   607,   608,   609,   610,   611,   612,   613,   614,   615,
     715,   617,   618,   619,   620,     0,     0,     0,     0,   621,
       0,     0,     0,     0,     0,  2187,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
       0,     0,     0,     0,  2204,   603,   604,   605,   606,   607,
     608,   609,   610,   611,   612,   613,   614,   615,   715,   617,
     618,   619,   620,     0,     0,     0,     0,   621,     0,     0,
       0,     0,     0,  2205,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   715,   617,   618,
     619,   620,     0,     0,     0,     0,   621,     0,     0,     0,
       0,     0,  2213,   603,   604,   605,   606,   607,   608,   609,
     610,   611,   612,   613,   614,   615,   715,   617,   618,   619,
     620,     0,     0,     0,     0,   621,     0,     0,     0,     0,
       0,  2237,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,     0,     0,     0,     0,     0,
    2262,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,     0,     0,     0,     0,  2263,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,     0,     0,     0,   752,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,     0,     0,     0,     0,   981,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
       0,     0,     0,  2038,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   715,   617,   618,
     619,   620,     0,     0,     0,     0,   621,     0,   776,     0,
     777,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,     0,     0,  1043,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,     0,     0,     0,  1088,   603,   604,   605,   606,   607,
     608,   609,   610,   611,   612,   613,   614,   615,   715,   617,
     618,   619,   620,     0,     0,     0,     0,   621,     0,     0,
       0,  1251,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,     0,     0,     0,  1313,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   715,   617,   618,   619,   620,     0,     0,     0,
       0,   621,     0,     0,     0,  1315,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
       0,     0,  1322,   603,   604,   605,   606,   607,   608,   609,
     610,   611,   612,   613,   614,   615,   715,   617,   618,   619,
     620,     0,     0,     0,     0,   621,     0,     0,     0,  1323,
     603,   604,   605,   606,   607,   608,   609,   610,   611,   612,
     613,   614,   615,   715,   617,   618,   619,   620,     0,     0,
       0,     0,   621,     0,     0,     0,  1415,   603,   604,   605,
     606,   607,   608,   609,   610,   611,   612,   613,   614,   615,
     715,   617,   618,   619,   620,     0,     0,     0,     0,   621,
       0,     0,     0,  1429,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   613,   614,   615,   715,   617,   618,
     619,   620,     0,     0,     0,     0,   621,     0,     0,     0,
    1642,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,     0,     0,  1740,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   715,   617,   618,   619,   620,     0,     0,     0,     0,
     621,     0,     0,     0,  1786,   603,   604,   605,   606,   607,
     608,   609,   610,   611,   612,   613,   614,   615,   715,   617,
     618,   619,   620,     0,     0,     0,     0,   621,     0,     0,
       0,  1978,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   715,   617,   618,   619,   620,
       0,     0,     0,     0,   621,     0,     0,     0,  2028,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   715,   617,   618,   619,   620,     0,     0,     0,
       0,   621,     0,     0,     0,  2047,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
     830,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,   831,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
     832,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,   834,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
     835,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,   836,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
     838,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,   839,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
     840,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,   841,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
     842,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,   843,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
     844,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,   847,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
     848,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,   849,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
     927,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,   961,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1003,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1020,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1028,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1030,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1031,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1037,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1038,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1076,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1087,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1148,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1152,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1165,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1250,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1260,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1261,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1262,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1272,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1274,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1275,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1311,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1325,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1327,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1368,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1414,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1428,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1643,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1680,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1727,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1739,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1849,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1851,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1855,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1862,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1921,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    1931,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  1949,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    2027,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  2093,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    2094,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  2107,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621,     0,
    2219,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   715,   617,   618,   619,   620,     0,
       0,     0,     0,   621,     0,  2245,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   715,
     617,   618,   619,   620,     0,     0,     0,     0,   621
};

static const yytype_int16 yycheck[] =
{
       3,   333,  1503,    27,   661,   662,   167,     3,  1817,   163,
    1819,     4,   637,   149,    65,    97,     4,     6,  1300,     4,
     773,     4,     6,     4,    27,     4,   779,     5,  2003,     6,
       5,     5,     5,  1806,  2188,     7,   111,   111,     6,     4,
       6,     4,     6,     0,     9,   108,  2035,     6,   111,   111,
     113,     4,   111,   149,    57,     4,    68,     6,    71,    72,
       4,    74,     4,     6,   270,   253,   254,     6,     4,   275,
       4,   265,     4,   267,   253,   254,   138,  2231,     7,   138,
     460,   275,   108,    86,    26,   111,     7,   275,   149,    92,
       4,   270,    26,   105,    97,    37,    38,  1870,   170,   102,
    2089,     9,     9,    37,    38,   201,   167,   253,   254,   108,
     113,   105,   111,     9,     9,   253,   254,   178,   179,   180,
       9,     9,    14,   184,   185,   207,   198,   265,     4,   275,
     124,   269,   108,     6,   216,   111,   112,   113,     6,   265,
       6,   267,   214,   215,    97,   271,   149,   149,   124,   275,
      26,   154,   155,   156,   150,     8,   105,   111,   319,   266,
     163,    37,    38,   253,   254,   167,     6,   268,   275,     6,
       6,   269,   114,   115,   275,   273,   178,   179,   180,   265,
     114,   115,   184,   185,   345,   275,  2161,   113,     7,   115,
     265,   265,   265,   111,     7,   113,   357,   174,     7,   202,
     253,   254,   186,   271,   207,   265,   269,   275,   211,   270,
     261,   262,   263,   216,   217,   218,   270,   193,   258,   259,
     213,   275,   275,   149,   264,   188,   189,   190,   191,     7,
     281,  1732,     8,  2222,   316,   317,   318,   200,     6,   202,
     203,   204,   205,   206,     6,   625,   108,   210,   211,   111,
     213,   236,   266,   236,   180,   236,   209,   236,   149,     6,
     186,   275,   124,   154,   155,   156,  2255,   265,   350,   351,
     352,   236,   296,   434,   277,   436,   265,   268,  1560,   267,
     269,   269,   443,   236,   275,   273,   368,   272,   269,   292,
     269,   269,   295,   296,   269,   269,   269,   262,   263,   271,
     265,   269,   267,   269,   269,   269,   271,   270,   311,   312,
     269,   202,   315,   316,   317,   318,   269,   238,   239,   240,
     241,   265,   236,   336,   327,   338,   269,   218,   331,   265,
     333,   344,   345,   265,  1087,  1088,   265,     6,   267,   719,
       7,   262,   263,     6,   347,   348,   971,   350,   351,   352,
     271,   271,   266,   273,   268,   262,   263,   265,   265,   267,
     267,   268,     4,   271,   271,   368,   262,   263,   371,   265,
     265,   267,   267,   262,   263,   271,   265,   265,   267,   267,
     253,   254,   271,   271,  2193,   253,   254,   253,   254,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   787,   248,   249,
     564,   264,   248,   249,   269,   253,   254,   270,     4,   238,
     239,   240,   241,     4,   804,   238,   239,   240,   241,   238,
     239,   240,   241,     6,   814,   266,   439,   275,   441,   266,
      26,   268,   445,   446,   275,    26,   262,   263,   275,   262,
     263,    37,    38,   262,   263,   271,    37,    38,   461,   270,
     238,   239,   240,   241,   275,   468,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   262,   263,     6,     4,   264,   650,
     493,   652,   653,   266,   270,   253,   254,   266,   580,   268,
     253,   254,   275,   253,   254,   265,   275,   265,   669,    26,
    1167,   269,   154,   155,   156,   157,   519,   159,   160,   680,
      37,    38,   275,   449,  2025,   275,   266,   169,   114,   115,
     266,   173,   268,   114,   115,   275,   253,   254,   266,   275,
     268,   544,   267,   253,   254,   267,   707,   275,   439,   929,
     553,   554,   269,   253,   254,   558,   265,   560,   561,   562,
     563,   564,   586,   108,   588,   275,   111,   570,   113,   723,
     265,   238,   239,   240,   241,   275,   579,   580,   581,   124,
     583,   584,   585,   586,   265,   588,   266,   590,   253,   254,
     265,   752,   267,   105,   269,   275,   108,   114,   115,   111,
      57,   113,   266,   253,   254,   255,   256,   257,   258,   259,
     275,   275,   124,   616,   264,   262,   263,   198,   199,   622,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   266,   773,   105,   265,
     264,   108,   645,   646,   111,   275,   659,   660,  1305,  1306,
     269,   266,   665,   268,   253,   254,   265,   124,   253,   254,
     275,   587,     6,     7,   266,   661,   662,   558,   266,   560,
     269,   562,   563,   275,   269,   265,   265,   275,   267,   262,
     263,   198,   199,   686,   687,   688,   269,   266,   265,   268,
     269,   694,   583,   584,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   262,   263,  1089,
     265,   264,   267,   716,   269,   265,   740,   267,   721,   722,
     723,   724,   725,   726,   727,   728,   729,   265,   731,   732,
     733,   734,   735,   265,   737,   738,   739,   740,   741,   253,
     254,   744,   793,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   265,   762,
     217,   265,   264,   255,   256,   257,   258,   259,   262,   263,
     265,   265,   264,   267,   269,   778,   265,  1530,   266,   262,
     263,   784,   265,   271,   267,   154,   155,   154,   155,   270,
     159,   270,   159,   265,   275,   270,   275,   800,   801,   270,
     275,   270,   270,   806,   275,   808,   275,   275,   811,   812,
     736,   270,   266,   128,   268,   269,   275,   820,   270,   822,
     277,   270,   958,   275,   985,   270,   275,   270,   265,   111,
     275,   722,   275,   724,   725,   726,   727,   728,   729,   270,
     731,   732,   733,   734,   275,   265,   737,   738,   739,   269,
     853,   123,   855,   125,  1234,   270,  1236,   270,   315,   270,
     275,   270,   275,   270,   275,  1618,   275,   270,   275,  1249,
     327,   270,   275,   270,   331,  1628,   275,   270,   275,   270,
     270,   270,   275,     6,   275,   275,   275,   270,   891,   270,
     270,   270,   275,     6,   275,   275,   275,   270,   901,   270,
    1280,   269,   275,   829,   275,   270,  1042,   270,   113,   270,
     275,   270,   275,   916,   275,   265,   275,   270,   270,   265,
     811,   270,   275,   275,     3,   270,   275,   270,   931,   270,
     275,   822,   275,   270,   275,   270,   270,   270,   275,   269,
     275,   275,   275,   270,   947,   265,   269,   267,   275,   270,
      29,  1087,  1088,   111,   275,  1335,   959,   265,  1338,  1339,
     108,   270,     4,     5,   270,   968,   275,   270,  1104,   275,
     111,   270,   275,   269,   269,   988,   275,   266,   981,   268,
       6,   269,   995,  1363,   269,    64,   999,   265,   445,   446,
     916,   265,     4,   267,     6,   123,   108,   125,   108,     4,
     111,     4,   111,     4,   461,     4,  1386,   265,    50,    51,
      52,    53,    54,    55,    56,    57,    58,   265,   265,     6,
     265,    63,    64,    65,    66,     8,   267,   267,     6,    71,
      72,    73,    74,  1413,   269,     6,   273,   269,    80,   118,
      82,     6,   273,   265,   265,     9,   972,  1427,   265,   265,
     265,   269,   265,   265,  1434,   201,    98,   201,  1390,   101,
     269,   201,   111,   105,   138,   265,   108,   265,   265,   111,
     149,   113,   265,   269,   201,   154,   155,   156,   265,  1082,
     265,   265,   124,   269,   163,   265,   269,  1090,     4,     6,
     269,   269,   269,   267,     6,  1098,     6,   269,   269,   269,
     269,     7,   269,   145,   561,   267,  1763,  1764,  1111,     6,
     267,   267,     6,  1116,  1250,  1251,   265,   269,   265,   201,
     265,     6,   579,   202,   581,   267,   265,   265,   265,   265,
     265,     6,  1145,     6,     8,   269,     6,     8,   269,   218,
     265,     7,     6,  1146,  1147,   269,  1149,  1150,  1151,   269,
    1153,  1154,  1155,  1156,  1157,  1158,  1159,     6,  1161,  1162,
    1163,   269,   100,   270,     7,  1091,     6,     6,   266,   275,
     275,  1167,   269,   269,   269,   217,   218,   219,   269,   269,
     269,   260,   269,   269,   269,   269,   264,   229,   271,    68,
       8,   233,     7,   235,   236,     7,   265,     6,   266,   269,
     279,   280,     7,     6,     6,  1208,  1209,  1210,     7,     6,
     270,   269,   198,   270,   270,   268,   266,     6,   269,   271,
     262,   263,     7,     6,   267,  1116,   265,   269,   269,   271,
       6,     6,     6,     6,     6,   266,     7,   267,  1241,     7,
       7,     7,     7,     7,     7,     7,     7,     7,     7,     7,
       7,     7,     7,     7,  1257,  1258,  1259,     6,   266,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   268,  1414,  1415,
     275,   264,   275,   266,   269,   268,   275,   275,   270,  1621,
     266,     7,   271,   270,     7,   269,   269,     4,     6,   271,
     270,   270,   149,   269,  1307,   762,   269,     7,     6,  1305,
    1306,     7,     7,     7,   271,   271,   266,   266,  1209,  1210,
     275,   275,     9,  1326,   275,  1328,  1329,   266,   268,     4,
       5,   273,   201,     7,   170,   270,   269,     6,  1341,     6,
       6,    50,   271,  1346,    50,   265,   269,  1350,   269,   271,
     265,   265,   271,     7,   265,     7,  1359,     7,  1361,   201,
     439,  1364,   275,   266,     7,     7,     7,     6,     6,   269,
     266,   450,     7,   275,  1377,    50,    51,    52,    53,    54,
      55,    56,    57,    58,  2041,     7,     7,  1390,    63,    64,
      65,    66,     7,   472,     7,     4,    71,    72,    73,    74,
       6,   269,   265,   105,     6,    80,     6,    82,   487,     6,
     111,     7,  1415,     7,     6,     6,     4,  1420,     7,  1422,
       7,   272,   275,    98,     6,   266,   101,   275,     6,     6,
       6,   269,   269,     7,   269,   267,   270,  1440,     6,     6,
     265,   265,   269,  1823,     6,  1606,     6,   270,     6,  1610,
    1453,   271,     6,     6,  1457,  1346,   275,   268,     6,  1350,
       6,   142,     6,     6,     6,     6,     6,     6,  1359,     6,
    1361,     6,     6,  1364,   931,  1629,  1630,     6,     6,   558,
       6,   560,  1618,   562,   563,   564,     5,   266,   270,   129,
     201,     6,   129,   129,  1420,     6,   266,     4,     6,  1831,
     269,     7,     6,   149,   583,   584,     7,     6,     6,     6,
       6,   968,  1438,   197,  1440,     6,   269,   269,   269,   269,
    1523,  1524,  1525,   269,  1415,   267,   270,   270,   269,  1532,
    1533,  1534,   270,   269,   266,   275,   275,     6,   275,   269,
     275,     7,   217,   218,   219,   271,  1559,   265,   269,  1552,
       6,     6,     6,   270,   229,     6,     4,     7,   233,   638,
     235,   236,   265,  1566,     6,     6,   265,     6,     6,   149,
       6,   109,  1498,     5,  1577,     6,  1579,   269,   269,   269,
     111,   266,   275,   269,     6,     6,   269,   275,   667,     6,
     149,     6,   149,     6,   266,   275,   275,     6,     6,     6,
       6,   269,  1738,     6,   683,   275,   269,     6,     6,     6,
       6,   269,     7,     6,   269,     5,   269,   153,  1621,   266,
     269,   269,     6,     6,   269,  1082,  1629,  1630,     6,     6,
       6,     6,  1635,     7,     6,   269,     6,   270,   270,   269,
     269,  1098,   721,   722,   723,   724,   725,   726,   727,   728,
     729,  1654,   731,   732,   733,   734,   266,   269,   737,   738,
     739,     7,  1665,   196,     6,   270,   270,  1670,   747,   270,
    1683,   750,     6,   271,     6,     6,  1602,   756,     6,   269,
    1834,     6,     6,     6,   270,   266,     6,     6,     6,  1146,
    1147,     6,  1149,  1150,  1151,   270,  1153,  1154,  1155,  1156,
    1157,  1158,  1159,   269,  1161,  1162,  1163,   199,   269,     6,
     265,     6,     6,   792,   270,   794,   266,   269,   269,   149,
     269,     6,     6,   270,   269,     6,     6,     6,     6,     6,
       6,     6,   811,     6,     6,     6,   266,   269,  1426,  1665,
    2195,  1490,   269,   822,  2076,   270,   270,  1750,   270,   270,
    1678,  1208,  1755,  1756,  2004,   269,  1759,   269,  1963,   490,
    1746,  1452,     3,  1654,   577,     3,     3,  1763,  1764,  1100,
     998,     3,  2037,  1599,     3,  1420,  1824,  1806,  1630,  1782,
      -1,    -1,   811,    -1,  1241,    -1,    -1,    -1,  1791,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1801,    -1,
    1257,  1804,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1820,    -1,    -1,
      -1,  1824,    -1,    -1,    -1,    -1,    -1,    -1,  1831,    -1,
    1833,  1834,    -1,  1759,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1307,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1870,    -1,  1326,
      -1,  1328,  1329,  1799,    -1,    -1,    -1,    -1,    -1,    -1,
    1806,  1807,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2053,    -1,    -1,    -1,    -1,    -1,    -1,  1825,
      -1,  1904,  1905,    -1,    -1,   984,    -1,   986,   987,    -1,
    1801,     4,     5,  1804,    -1,    -1,    -1,    -1,    -1,    -1,
    1377,  1000,    -1,    -1,    -1,    -1,    -1,  1930,    -1,    -1,
      -1,    -1,    -1,  1012,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,     8,    -1,  1951,    -1,
      -1,    -1,    -1,    -1,    -1,  1034,    -1,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    -1,    -1,    -1,    -1,
      63,    64,    65,    66,    -1,    -1,    -1,    -1,    71,    72,
      73,    74,    -1,  1440,    -1,  2146,  1989,    80,    -1,    82,
      -1,    -1,    -1,    -1,  1073,    -1,  1453,    -1,    -1,    -1,
    1457,    -1,  2005,    -1,    -1,    98,    -1,  2010,   101,    -1,
    2013,  2014,   105,    -1,    -1,   108,    -1,    -1,   111,    -1,
     113,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2189,    -1,
      -1,   124,  2035,    -1,    -1,  2038,    -1,  1116,    -1,  1965,
      -1,    -1,    -1,    -1,    -1,  2041,    -1,  2050,    -1,    -1,
      -1,    -1,   145,    -1,    -1,    -1,    -1,    -1,  2061,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1523,  1524,  1525,     6,
      -1,    -1,    -1,  2076,    -1,  1532,  1533,  1534,    -1,    -1,
      -1,    -1,    -1,  2009,    -1,    -1,  2089,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1552,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2121,    -1,
      -1,    -1,  2125,    -1,    -1,    -1,    -1,    -1,    -1,  2122,
    1577,    -1,  1579,    -1,   217,   218,   219,    -1,    -1,    -1,
    1209,  1210,    -1,    -1,    -1,    -1,   229,    -1,    -1,    -1,
     233,    -1,   235,   236,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2174,    -1,    -1,    -1,  2178,    -1,    -1,    -1,  2172,
      -1,    -1,    -1,   266,    -1,   268,   269,    -1,  1635,    -1,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,  1282,   266,    -1,    -1,    -1,  1665,    -1,
      -1,    -1,    -1,    -1,  2227,  2228,    -1,    -1,    -1,  2222,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2162,    -1,    -1,    -1,
      -1,  2244,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2255,    -1,    -1,    -1,  2259,  2260,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1346,    -1,  2272,
      -1,  1350,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1359,    -1,  1361,    -1,    -1,  1364,    -1,    -1,    -1,    -1,
      -1,    -1,  1371,  1750,    -1,    -1,    -1,     4,     5,    -1,
      -1,    -1,  1759,    -1,    -1,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,    -1,    -1,   149,    -1,   264,    -1,    -1,
      -1,    -1,    -1,    -1,  1791,    -1,  1415,    -1,    -1,    -1,
      -1,    -1,    -1,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    -1,  2244,    -1,    -1,    63,    64,    65,    66,
      -1,    -1,    -1,  1820,    71,    72,    73,    74,  2259,  2260,
      -1,    -1,    -1,    80,    -1,    82,  1833,    -1,    -1,    -1,
      -1,  2272,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    98,    -1,    -1,   101,    -1,    -1,   109,   105,    -1,
      -1,   108,     6,    -1,   111,    -1,   113,    -1,    -1,    -1,
     122,    -1,    -1,    -1,    -1,    -1,    -1,   124,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,   149,   145,    -1,
     264,   153,    -1,    -1,    -1,    -1,   158,    -1,    -1,    -1,
      -1,    -1,     6,   165,    -1,    -1,   168,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1930,    -1,   187,   188,   189,    -1,   191,
     192,   193,    -1,   195,   196,   197,   198,   199,   200,   201,
      -1,   203,   204,   205,   206,    -1,    -1,    -1,    -1,   211,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     217,   218,   219,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   229,    -1,    -1,    -1,   233,    -1,   235,   236,
      -1,    -1,  1989,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2005,    -1,
    1629,  1630,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   269,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1654,    -1,    -1,  2035,   291,
     292,   293,   294,   295,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2050,    -1,    -1,    -1,    -1,   310,   311,
     312,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   329,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   339,   340,    -1,
      -1,    -1,  2089,   345,    -1,   347,   348,   349,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,   370,   371,
     264,    -1,    -1,    -1,    -1,  2122,    -1,    -1,    -1,   381,
      -1,   383,   384,    -1,   386,    -1,    -1,    -1,   390,   391,
     392,    -1,    -1,   395,    -1,    -1,    -1,   399,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1801,    -1,    -1,  1804,    -1,    -1,    -1,   441,
     442,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1817,    -1,
    1819,    -1,    -1,    -1,    -1,    -1,   458,   459,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1834,    -1,    -1,    -1,    -1,
      -1,   473,    -1,    -1,    -1,  2222,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   495,    -1,    -1,    -1,    -1,   500,    -1,
      -1,  1870,   504,    -1,    -1,    -1,    -1,    -1,  2255,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   518,   519,    -1,    -1,
      -1,   523,    -1,    -1,    -1,   527,   528,   529,   530,   531,
     532,   533,   534,   535,   536,   537,   538,   539,   540,   541,
     542,   543,   544,   545,   546,   547,   548,   549,   550,   551,
     552,   553,   554,    -1,   556,   557,    -1,   559,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   569,    -1,    -1,
     572,   573,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   585,    -1,    -1,    -1,    -1,   590,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     602,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   616,   617,   618,   619,   620,   621,
      -1,   623,   624,    -1,    -1,    -1,    -1,    -1,    -1,   631,
     632,   633,    -1,    -1,    -1,    -1,    -1,    -1,   640,   641,
     642,   643,    -1,   645,   646,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   664,   665,   666,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   676,   677,    -1,   679,    -1,    -1,
     682,    -1,    -1,    -1,   686,   687,   688,   689,    -1,    -1,
      -1,   693,   694,   695,   696,   697,   211,    -1,   700,    -1,
     702,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     712,    -1,    -1,   715,    -1,   717,   718,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   730,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   744,    -1,    -1,    -1,    -1,    -1,    -1,   751,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   759,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2136,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   778,   292,   780,    -1,
     295,    -1,    -1,   785,   786,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   311,   312,   800,    -1,
     802,   803,    -1,    -1,   806,    -1,   808,   809,    -1,    -1,
      -1,   813,    -1,   815,    -1,   817,    -1,    -1,    -1,    -1,
      -1,   823,    -1,    -1,  2193,   827,    -1,    -1,    -1,    -1,
      -1,    -1,   347,   348,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   846,    -1,    -1,  2216,    -1,   851,
      -1,   853,    -1,   855,    -1,    -1,   371,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     6,  2244,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   891,
    2259,  2260,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   901,
     902,   903,   904,  2272,    -1,    -1,    -1,    -1,    -1,   911,
     912,   913,     6,   915,   916,   211,    -1,   919,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   441,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   947,    -1,    -1,    -1,   264,
      -1,   266,    -1,   268,    -1,    -1,    -1,   959,    -1,    -1,
     275,    -1,    -1,    -1,    -1,   967,    -1,    -1,    -1,    -1,
     972,    -1,    -1,    -1,    -1,    -1,   978,    -1,    -1,   981,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   989,   990,    -1,
      -1,    -1,    -1,   995,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1004,    -1,   519,  1007,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   311,   312,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     6,   544,
      -1,  1033,    -1,  1035,  1036,    -1,    -1,    -1,   553,   554,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   347,   348,    -1,    -1,    -1,  1058,    -1,    -1,     6,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     585,    -1,    -1,    -1,    -1,   590,  1078,    -1,    -1,    -1,
      -1,    -1,    -1,  1085,    -1,    -1,    -1,    -1,    -1,    -1,
    1092,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   616,    -1,  1105,  1106,    -1,    -1,    -1,    -1,  1111,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
     645,   646,   264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1143,    -1,    -1,    -1,   441,    -1,    -1,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,   686,   687,   688,    -1,    -1,    -1,    -1,    -1,   694,
      -1,    -1,  1184,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1194,  1195,  1196,  1197,  1198,    -1,    -1,    -1,
      -1,  1203,  1204,    -1,  1206,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1224,    -1,    -1,    -1,    -1,  1229,  1230,   744,
      -1,    -1,    -1,    -1,    -1,  1237,  1238,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1246,  1247,    -1,     6,    -1,    -1,
    1252,  1253,    -1,    -1,    -1,    -1,  1258,  1259,    -1,    -1,
      -1,    -1,    -1,   778,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,    -1,    -1,    -1,   800,   264,    -1,    -1,    -1,
      -1,   806,  1294,   808,   590,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,
      -1,    -1,  1324,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1336,  1337,    -1,    -1,   853,  1341,
     855,    -1,    -1,    -1,    -1,    -1,    -1,  1349,    -1,   645,
     646,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,  1373,    -1,   264,    -1,   266,   891,    -1,    -1,    -1,
      -1,    -1,  1384,    -1,   275,  1387,   901,    -1,    -1,    -1,
     686,   687,   688,    -1,    -1,    -1,    -1,     6,   694,    -1,
      -1,   916,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1416,    -1,    -1,  1419,  1420,  1421,
    1422,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1430,    -1,
      -1,  1433,   947,  1435,    -1,  1437,  1438,    -1,    -1,  1441,
    1442,  1443,    -1,    -1,   959,    -1,    -1,    -1,   744,    -1,
       6,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1466,    -1,   981,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   778,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,    -1,    -1,    -1,   800,   264,    -1,    -1,    -1,    -1,
     806,    -1,   808,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1531,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1542,  1543,  1544,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1552,    -1,  1554,    -1,    -1,    -1,    -1,  1559,    -1,    -1,
      -1,    -1,    -1,    -1,  1566,    -1,    -1,    -1,    -1,    -1,
    1572,  1573,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1583,  1584,  1585,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1594,    -1,    -1,   891,  1111,    -1,    -1,    -1,
      -1,    -1,  1604,    -1,    -1,   901,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1625,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1633,  1634,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   947,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   959,    -1,    -1,    -1,    -1,  1670,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   981,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
      -1,  1713,  1714,  1715,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1730,    -1,
      -1,    -1,    -1,  1735,  1736,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1258,  1259,    -1,  1748,    -1,    -1,    -1,
       6,    -1,    -1,  1755,  1756,  1757,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1765,  1766,  1767,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1782,  1783,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1795,  1796,    -1,    -1,  1799,    -1,    -1,
    1802,    -1,    -1,    -1,  1806,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1816,  1111,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1826,     6,  1341,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1840,    -1,
      -1,    -1,    -1,  1845,  1846,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1860,    -1,
      -1,  1863,  1864,    -1,  1866,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   463,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1887,    -1,    -1,    -1,    -1,
      -1,  1893,  1894,  1895,     6,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1904,  1905,    -1,  1420,    -1,  1422,    -1,  1911,
    1912,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1923,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1935,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1946,  1947,    -1,    -1,  1950,  1951,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1258,  1259,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   570,    -1,    -1,  1986,  1987,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,  2008,    -1,   264,    -1,
      -1,  2013,  2014,  2015,    -1,    -1,    -1,    -1,  2020,    -1,
      -1,    -1,  2024,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2038,    -1,   627,    -1,
      -1,    -1,    -1,    -1,    -1,  1341,    -1,    -1,    -1,  2051,
    2052,  1566,    -1,    -1,    -1,    -1,  2058,    -1,    -1,  2061,
      -1,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,  2086,    -1,    -1,    -1,    -1,    -1,
    2092,    -1,    -1,  2095,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,     6,    -1,  2110,    -1,
    2112,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1420,    -1,  1422,    -1,  2130,     6,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
    2152,  2153,   264,    -1,    -1,  1670,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2167,    -1,    -1,    -1,    -1,
    2172,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2185,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2195,    -1,    -1,    -1,  2199,    28,    -1,
      30,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2220,    -1,
      -1,    -1,    -1,  2225,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1755,  1756,    -1,    -1,    -1,    -1,    -1,  2249,  2250,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     6,    -1,    -1,  1782,    -1,    -1,
    1566,   860,   861,   862,   863,   864,   865,   866,   867,   868,
     869,   870,   871,    -1,   873,   874,   875,   876,    -1,   878,
     879,   880,   881,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   894,    -1,   896,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   907,   149,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   921,   922,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   930,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,     6,    -1,    -1,    -1,   264,    -1,  1904,
    1905,    -1,    -1,    -1,   224,   225,   226,   227,   228,   229,
     230,   231,   232,   233,   234,   235,   236,   237,   238,   239,
     240,   241,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,    -1,   257,   258,    -1,
      -1,     6,    -1,    13,    14,    -1,  1951,   267,   268,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   283,   284,  1044,  1045,  1046,     6,  1755,
    1756,  1050,  1051,    -1,    -1,  1054,  1055,  1056,  1057,    -1,
    1059,    -1,    -1,    -1,    -1,  1064,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     6,    -1,    -1,  1782,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2013,  2014,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,  2038,    -1,   105,   106,   107,   108,   109,
     110,   111,   112,   113,   114,   115,   116,   117,    -1,    -1,
      -1,   121,   122,   123,   124,    -1,  2061,    -1,    -1,   129,
      -1,    -1,    -1,  1142,    -1,  1144,    -1,    -1,   138,   139,
      -1,    -1,   142,   143,   394,   145,   146,    -1,   148,    -1,
      -1,   401,   402,   403,    -1,    -1,    -1,   407,   408,   409,
     410,   411,   412,   413,    -1,   415,   166,    -1,    -1,    -1,
     420,   421,    -1,    -1,   424,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1904,  1905,
      -1,    -1,    -1,   193,   194,   195,    -1,    -1,    -1,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,    -1,    -1,    -1,
      -1,   264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1951,    -1,  2172,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1255,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,
     270,    -1,    -1,    -1,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,     6,    -1,    -1,    -1,   264,  2013,  2014,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,    -1,    -1,    -1,
      -1,   264,  2038,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,     3,     4,     5,  2061,     7,    -1,   598,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    -1,    -1,    -1,    -1,    -1,     7,  1396,    -1,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    -1,    -1,    -1,
      71,    72,    73,    74,    -1,    -1,    -1,    -1,    -1,    80,
      -1,    82,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,
    1439,    -1,    -1,    -1,    -1,    96,    97,    98,    99,    -1,
     101,    -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,
     111,    -1,   113,    -1,    -1,    -1,  2172,    -1,    -1,    -1,
      -1,    -1,    -1,   124,  1473,  1474,  1475,  1476,  1477,  1478,
    1479,    -1,    -1,    -1,    -1,  1484,  1485,    -1,    -1,    -1,
      -1,    -1,  1491,    -1,   145,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1501,    -1,    -1,    -1,  1505,    -1,    -1,  1508,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1519,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,   209,    -1,
     264,    -1,    -1,    13,    14,   216,   217,   218,   219,   220,
      -1,    -1,    -1,    -1,    -1,   226,   227,   228,   229,   230,
     231,   232,   233,    -1,   235,   236,    -1,   238,   239,   240,
     241,  1590,    -1,  1592,    -1,    -1,    -1,  1596,    -1,  1598,
      -1,    -1,   253,   254,    -1,    -1,    -1,    -1,    -1,   260,
      -1,   262,   263,    -1,   265,    -1,   267,    -1,    -1,    -1,
     271,   272,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1629,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   105,   106,   107,   108,   109,
     110,   111,   112,   113,   114,   115,   116,   117,    -1,    -1,
      -1,   121,   122,   123,   124,    -1,    -1,    -1,    -1,   129,
      -1,    -1,    -1,    -1,    -1,   925,    -1,    -1,   138,   139,
       7,     8,   142,   143,    -1,   145,   146,    -1,   148,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   166,    -1,   958,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,    -1,  1737,    -1,
      -1,   264,    -1,   193,   194,   195,    -1,   270,     3,     4,
       5,    -1,   275,     8,    -1,    10,    11,    12,    -1,    -1,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    -1,    -1,    -1,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    -1,    -1,    71,    72,    73,    74,
     270,    -1,    77,    78,    79,    80,    -1,    82,    83,    84,
      85,    -1,    -1,    -1,    -1,    -1,    -1,  1836,    -1,    -1,
    1839,    96,    97,    98,    99,    -1,   101,    -1,    -1,    -1,
     105,    -1,    -1,   108,    -1,    -1,   111,    -1,   113,    -1,
      -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,   124,
     125,   126,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   138,    -1,   140,   141,    -1,   143,    -1,
     145,  1890,  1891,   148,    -1,    -1,  1136,    -1,  1897,   154,
     155,   156,   157,   158,   159,   160,   161,   162,   163,   164,
     165,    -1,    -1,    -1,   169,    -1,    -1,    -1,   173,    -1,
      -1,    -1,    -1,    -1,    -1,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   198,    -1,    -1,    -1,   264,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1956,  1957,    -1,
      -1,   216,   217,   218,   219,   220,   221,     8,    -1,    -1,
      -1,   226,   227,   228,   229,   230,   231,   232,   233,    -1,
     235,   236,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   253,   254,
      -1,    -1,  1242,    -1,    -1,   260,    -1,  2006,    -1,    -1,
     265,    -1,    -1,    -1,    -1,   270,    -1,   272,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,     4,     5,
      -1,    -1,     8,    -1,    10,    11,    12,    -1,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    -1,    -1,    -1,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    -1,    -1,    71,    72,    73,    74,    -1,
      -1,    77,    78,    79,    80,    -1,    82,    83,    84,    85,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      96,    97,    98,    99,    -1,   101,    -1,    -1,    -1,   105,
      -1,    -1,   108,    -1,    -1,   111,    -1,   113,    -1,    -1,
      -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,   124,   125,
     126,    -1,    -1,   129,    -1,    -1,    -1,  1397,  1398,    -1,
      -1,    -1,   138,    -1,   140,   141,    -1,   143,    -1,   145,
      -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,   154,   155,
     156,   157,   158,   159,   160,   161,   162,   163,   164,   165,
      -1,    -1,    -1,   169,    -1,    -1,    -1,   173,    -1,    -1,
      -1,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,   198,   264,    -1,     8,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2238,
     216,   217,   218,   219,   220,   221,    -1,    -1,    -1,    -1,
     226,   227,   228,   229,   230,   231,   232,   233,    -1,   235,
     236,    -1,    -1,  1503,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1512,    -1,    -1,    -1,    -1,   253,   254,    -1,
      -1,    -1,    -1,    -1,   260,     3,     4,     5,    -1,   265,
      -1,    -1,    10,    11,    12,    -1,   272,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    46,    -1,
      -1,    -1,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    -1,    -1,    71,    72,    73,    74,    -1,    -1,    77,
      78,    79,    80,    -1,    82,    83,    84,    85,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,
      98,    99,    -1,   101,    -1,    -1,    -1,   105,    -1,    -1,
     108,    -1,    -1,   111,    -1,   113,    -1,    -1,    -1,    -1,
      -1,    -1,   120,    -1,    -1,    -1,   124,   125,   126,    -1,
      -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     138,    -1,   140,   141,    -1,   143,    -1,   145,    -1,  1669,
     148,    -1,    -1,    -1,    -1,    -1,   154,   155,   156,   157,
     158,   159,   160,   161,   162,   163,   164,   165,    -1,    -1,
      -1,   169,    -1,    -1,    -1,   173,    -1,    -1,    -1,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,    -1,    -1,    -1,
     198,   264,    -1,    -1,    -1,     8,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   216,   217,
     218,   219,   220,   221,    -1,    -1,    -1,    -1,   226,   227,
     228,   229,   230,   231,   232,   233,    -1,   235,   236,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   253,   254,    -1,    -1,    -1,
      -1,    -1,   260,    -1,    -1,    -1,    -1,   265,     3,     4,
       5,   269,    -1,    -1,   272,    10,    11,    12,    -1,    -1,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    -1,    -1,    -1,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    -1,    -1,    71,    72,    73,    74,
      -1,    -1,    77,    78,    79,    80,    -1,    82,    83,    84,
      85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    96,    97,    98,    99,    -1,   101,    -1,    -1,    -1,
     105,    -1,    -1,   108,    -1,    -1,   111,    -1,   113,    -1,
      -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,   124,
     125,   126,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   138,    -1,   140,   141,    -1,   143,    -1,
     145,    -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,   154,
     155,   156,   157,   158,   159,   160,   161,   162,   163,   164,
     165,    -1,    -1,    -1,   169,    -1,    -1,    -1,   173,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,    -1,    -1,    -1,
      -1,   264,    -1,   198,    -1,    -1,    -1,    -1,     8,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   216,   217,   218,   219,   220,   221,    -1,    -1,    -1,
      -1,   226,   227,   228,   229,   230,   231,   232,   233,    -1,
     235,   236,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   253,   254,
      -1,    -1,    -1,    -1,    -1,   260,    -1,    -1,    -1,    -1,
     265,     3,     4,     5,   269,    -1,    -1,   272,    10,    11,
      12,    -1,    -1,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,    61,
      62,    -1,    -1,    -1,    -1,    67,    68,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    77,    78,    79,    -1,    -1,
      -1,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    96,    97,    -1,    99,    -1,    -1,
      -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,   111,
      -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,
      -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,   141,
      -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,    -1,
      -1,    -1,   154,   155,   156,   157,   158,   159,   160,   161,
     162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,    -1,
      -1,   173,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,    -1,   198,    -1,    -1,    -1,
      -1,     8,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   216,    -1,    -1,    -1,   220,   221,
      -1,    -1,    -1,    -1,   226,   227,   228,    -1,   230,   231,
     232,    -1,    -1,    -1,   236,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   253,   254,    -1,    -1,    -1,    -1,    -1,   260,    -1,
      -1,    -1,    -1,   265,     3,     4,    -1,   269,    -1,     8,
     272,    10,    11,    12,    -1,    -1,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    46,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,    68,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    77,    78,
      79,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    -1,
      99,    -1,    -1,    -1,    -1,    -1,   105,    -1,    -1,   108,
      -1,    -1,   111,    -1,   113,    -1,    -1,    -1,    -1,    -1,
      -1,   120,    -1,    -1,    -1,   124,   125,   126,    -1,    -1,
     129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
      -1,   140,   141,    -1,   143,    -1,   145,    -1,    -1,   148,
      -1,    -1,    -1,    -1,    -1,   154,   155,   156,   157,   158,
     159,   160,   161,   162,   163,   164,   165,    -1,    -1,    -1,
     169,    -1,    -1,    -1,   173,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,   198,
      -1,    -1,    -1,    -1,     8,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   216,    -1,    -1,
      -1,   220,   221,    -1,    -1,    -1,    -1,   226,   227,   228,
      -1,   230,   231,   232,    -1,    -1,    -1,   236,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   253,   254,    -1,    -1,    -1,    -1,
      -1,   260,    -1,    -1,    -1,    -1,   265,     3,     4,     5,
      -1,   270,    -1,   272,    10,    11,    12,    -1,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,    -1,
      -1,    67,    68,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    77,    78,    79,    -1,    -1,    -1,    83,    84,    85,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      96,    97,    -1,    99,    -1,    -1,    -1,    -1,    -1,   105,
      -1,    -1,   108,    -1,    -1,   111,    -1,   113,    -1,    -1,
      -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,   124,   125,
     126,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,    -1,   140,   141,    -1,   143,    -1,   145,
      -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,   154,   155,
     156,   157,   158,   159,   160,   161,   162,   163,   164,   165,
      -1,    -1,    -1,   169,    -1,    -1,    -1,   173,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,    -1,   198,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     216,    -1,    -1,    -1,   220,   221,    -1,    -1,    -1,    -1,
     226,   227,   228,    -1,   230,   231,   232,    -1,    -1,    -1,
     236,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   253,   254,    -1,
      -1,    -1,    -1,    -1,   260,    -1,    -1,    -1,    -1,   265,
       3,     4,    -1,   269,    -1,    -1,   272,    10,    11,    12,
      -1,    -1,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    46,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,
      -1,    -1,    -1,    -1,    67,    68,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    77,    78,    79,    -1,    -1,    -1,
      83,    84,    85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    96,    97,    -1,    99,    -1,    -1,    -1,
      -1,    -1,   105,    -1,    -1,   108,    -1,    -1,   111,    -1,
     113,    -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,
      -1,   124,   125,   126,    -1,    -1,   129,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   138,    -1,   140,   141,     5,
     143,    -1,   145,    -1,    -1,   148,    -1,    -1,    -1,    -1,
      -1,   154,   155,   156,   157,   158,   159,   160,   161,   162,
     163,   164,   165,    -1,    -1,    -1,   169,    -1,    -1,    -1,
     173,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    -1,    -1,   198,    -1,    63,    64,    65,
      66,    -1,    -1,    -1,    -1,    71,    72,    73,    74,    -1,
      -1,    -1,    -1,   216,    80,    -1,    82,   220,   221,    -1,
      -1,    -1,    -1,   226,   227,   228,    -1,   230,   231,   232,
      -1,    -1,    98,   236,    -1,   101,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     253,   254,    -1,    -1,    -1,    -1,    -1,   260,    -1,    -1,
      -1,    -1,   265,     3,     4,    -1,   269,    -1,    -1,   272,
      10,    11,    12,    -1,    -1,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,
      60,    61,    62,    -1,    -1,    -1,    -1,    67,    68,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    77,    78,    79,
      -1,    -1,    -1,    83,    84,    85,    -1,    -1,    -1,    -1,
      -1,   217,   218,   219,    -1,    -1,    96,    97,    -1,    99,
      -1,    -1,    -1,   229,    -1,   105,    -1,   233,   108,   235,
      -1,   111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,
     120,    -1,    -1,    -1,   124,   125,   126,    -1,    -1,   129,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,
     140,   141,    -1,   143,    -1,   145,    -1,    -1,   148,    -1,
      -1,    -1,    -1,    -1,   154,   155,   156,   157,   158,   159,
     160,   161,   162,   163,   164,   165,    -1,    -1,    -1,   169,
      -1,    -1,    -1,   173,    -1,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,    -1,    -1,    -1,    -1,   264,   198,   266,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   275,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   216,    -1,    -1,    -1,
     220,   221,    -1,    -1,    -1,    -1,   226,   227,   228,    -1,
     230,   231,   232,    -1,    -1,    -1,   236,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   253,   254,    -1,    -1,    -1,    -1,    -1,
     260,    -1,    -1,    -1,    -1,   265,     3,     4,    -1,   269,
      -1,    -1,   272,    10,    11,    12,    -1,    -1,    15,    16,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    45,    46,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    59,    60,    61,    62,    -1,    -1,    -1,    -1,
      67,    68,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      77,    78,    79,    -1,    -1,    -1,    83,    84,    85,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,
      97,    -1,    99,    -1,    -1,    -1,    -1,    -1,   105,    -1,
      -1,   108,    -1,    -1,   111,    -1,   113,    -1,    -1,    -1,
      -1,    -1,    -1,   120,    -1,    -1,    -1,   124,   125,   126,
      -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   138,    -1,   140,   141,    -1,   143,    -1,   145,    -1,
      -1,   148,    -1,    -1,    -1,    -1,    -1,   154,   155,   156,
     157,   158,   159,   160,   161,   162,   163,   164,   165,    -1,
      -1,    -1,   169,    -1,    -1,    -1,   173,    -1,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,   198,   266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   275,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   216,
      -1,    -1,    -1,   220,   221,    -1,    -1,    -1,    -1,   226,
     227,   228,    -1,   230,   231,   232,    -1,    -1,    -1,   236,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   253,   254,    -1,    -1,
      -1,    -1,    -1,   260,    -1,    -1,    -1,    -1,   265,     3,
       4,    -1,   269,    -1,    -1,   272,    10,    11,    12,    -1,
      -1,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,
      -1,    -1,    -1,    67,    68,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    77,    78,    79,    -1,    -1,    -1,    83,
      84,    85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    96,    97,    -1,    99,    -1,    -1,    -1,    -1,
      -1,   105,    -1,    -1,   108,    -1,    -1,   111,    -1,   113,
      -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,
     124,   125,   126,    -1,    -1,   129,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   138,    -1,   140,   141,    -1,   143,
      -1,   145,    -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,
     154,   155,   156,   157,   158,   159,   160,   161,   162,   163,
     164,   165,    -1,    -1,    -1,   169,    -1,    -1,    -1,   173,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,   198,    -1,    -1,    -1,   270,    -1,
      -1,    -1,    -1,   275,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   216,    -1,    -1,    -1,   220,   221,    -1,    -1,
      -1,    -1,   226,   227,   228,    -1,   230,   231,   232,    -1,
      -1,    -1,   236,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   253,
     254,    -1,    -1,    -1,    -1,    -1,   260,    -1,    -1,    -1,
      -1,   265,     3,     4,    -1,    -1,   270,    -1,   272,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    68,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    77,    78,    79,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,    -1,
      -1,    -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,
     111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,
      -1,    -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,
     141,    -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,
      -1,    -1,    -1,   154,   155,   156,   157,   158,   159,   160,
     161,   162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,
      -1,    -1,   173,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,    -1,    -1,    -1,    -1,   264,    -1,   198,    -1,    -1,
      -1,   270,    -1,    -1,    -1,    -1,   275,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   216,    -1,    -1,    -1,   220,
     221,    -1,    -1,    -1,    -1,   226,   227,   228,    -1,   230,
     231,   232,    -1,    -1,    -1,   236,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   253,   254,    -1,    -1,    -1,    -1,    -1,   260,
      -1,    -1,    -1,    -1,   265,     3,     4,    -1,   269,    -1,
      -1,   272,    10,    11,    12,    -1,    -1,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    46,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,
      68,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    77,
      78,    79,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,
      -1,    99,    -1,    -1,    -1,    -1,    -1,   105,    -1,    -1,
     108,    -1,    -1,   111,    -1,   113,    -1,    -1,    -1,    -1,
      -1,    -1,   120,    -1,    -1,    -1,   124,   125,   126,    -1,
      -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     138,    -1,   140,   141,    -1,   143,    -1,   145,    -1,    -1,
     148,    -1,    -1,    -1,    -1,    -1,   154,   155,   156,   157,
     158,   159,   160,   161,   162,   163,   164,   165,    -1,    -1,
      -1,   169,    -1,    -1,    -1,   173,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     198,    -1,    -1,    -1,   270,    -1,    -1,    -1,    -1,   275,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   216,    -1,
      -1,    -1,   220,   221,    -1,    -1,    -1,    -1,   226,   227,
     228,    -1,   230,   231,   232,    -1,    -1,    -1,   236,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   253,   254,    -1,    -1,    -1,
      -1,    -1,   260,    -1,    -1,    -1,    -1,   265,     3,     4,
      -1,   269,    -1,    -1,   272,    10,    11,    12,    -1,    -1,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,
      -1,    -1,    67,    68,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    77,    78,    79,    -1,    -1,    -1,    83,    84,
      85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    96,    97,    -1,    99,    -1,    -1,    -1,    -1,    -1,
     105,    -1,    -1,   108,    -1,    -1,   111,    -1,   113,    -1,
      -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,   124,
     125,   126,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   138,    -1,   140,   141,    -1,   143,    -1,
     145,    -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,   154,
     155,   156,   157,   158,   159,   160,   161,   162,   163,   164,
     165,    -1,    -1,    -1,   169,    -1,    -1,    -1,   173,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,    -1,    -1,    -1,
      -1,   264,    -1,   198,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   275,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   216,    -1,    -1,    -1,   220,   221,    -1,    -1,    -1,
      -1,   226,   227,   228,    -1,   230,   231,   232,    -1,    -1,
      -1,   236,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   253,   254,
      -1,    -1,    -1,    -1,    -1,   260,    -1,    -1,    -1,    -1,
     265,     3,     4,    -1,   269,    -1,     8,   272,    10,    11,
      12,    -1,    -1,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,    61,
      62,    -1,    -1,    -1,    -1,    67,    68,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    77,    78,    79,    -1,    -1,
      -1,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    96,    97,    -1,    99,    -1,    -1,
      -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,   111,
      -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,
      -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,   141,
      -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,    -1,
      -1,    -1,   154,   155,   156,   157,   158,   159,   160,   161,
     162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,    -1,
      -1,   173,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,    -1,   198,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   275,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   216,    -1,    -1,    -1,   220,   221,
      -1,    -1,    -1,    -1,   226,   227,   228,    -1,   230,   231,
     232,    -1,    -1,    -1,   236,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   253,   254,    -1,    -1,    -1,    -1,    -1,   260,     3,
       4,    -1,    -1,   265,    -1,    -1,    10,    11,    12,    -1,
     272,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,
      -1,    -1,    -1,    67,    68,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    77,    78,    79,    -1,    -1,    -1,    83,
      84,    85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    96,    97,    -1,    99,    -1,    -1,    -1,    -1,
      -1,   105,    -1,    -1,   108,    -1,    -1,   111,    -1,   113,
      -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,
     124,   125,   126,    -1,    -1,   129,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   138,    -1,   140,   141,    -1,   143,
      -1,   145,    -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,
     154,   155,   156,   157,   158,   159,   160,   161,   162,   163,
     164,   165,    -1,    -1,    -1,   169,    -1,    -1,    -1,   173,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,   198,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   275,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   216,    -1,    -1,    -1,   220,   221,    -1,    -1,
      -1,    -1,   226,   227,   228,    -1,   230,   231,   232,    -1,
      -1,    -1,   236,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   253,
     254,    -1,    -1,    -1,    -1,    -1,   260,    -1,    -1,    -1,
      -1,   265,     3,     4,    -1,    -1,   270,    -1,   272,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    68,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    77,    78,    79,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,    -1,
      -1,    -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,
     111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,
      -1,    -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,
     141,    -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,
      -1,    -1,    -1,   154,   155,   156,   157,   158,   159,   160,
     161,   162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,
      -1,    -1,   173,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,    -1,    -1,    -1,    -1,   264,    -1,   198,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   275,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   216,    -1,    -1,    -1,   220,
     221,    -1,    -1,    -1,    -1,   226,   227,   228,    -1,   230,
     231,   232,    -1,    -1,    -1,   236,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   253,   254,    -1,    -1,    -1,    -1,    -1,   260,
       3,     4,     5,    -1,   265,    -1,    -1,    10,    11,    12,
      -1,   272,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    -1,    -1,    -1,    71,    72,
      73,    74,    -1,    -1,    -1,    -1,    -1,    80,    -1,    82,
      83,    84,    85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    96,    97,    98,    99,    -1,   101,     3,
       4,     5,    -1,    -1,    -1,    -1,    10,    11,    12,    -1,
      -1,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    -1,    -1,    -1,    71,    72,    73,
      74,    -1,    -1,    -1,    -1,    -1,    80,    -1,    82,    83,
      84,    85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    96,    97,    98,    99,    -1,   101,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   216,   217,   218,   219,   220,    -1,    -1,
      -1,    -1,    -1,   226,   227,   228,   229,   230,   231,   232,
     233,    -1,   235,   236,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     253,   254,    -1,    -1,    -1,    -1,    -1,   260,    -1,    -1,
      -1,    -1,   265,    -1,    -1,    -1,   269,    -1,    -1,   272,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   275,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   216,   217,   218,   219,   220,    -1,    -1,    -1,
      -1,    -1,   226,   227,   228,   229,   230,   231,   232,   233,
      -1,   235,   236,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   253,
     254,    -1,    -1,    -1,    -1,    -1,   260,    -1,    -1,    -1,
      -1,   265,     3,     4,     5,   269,    -1,    -1,   272,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    -1,    -1,    -1,
      71,    72,    73,    74,    -1,    -1,    -1,    -1,    -1,    80,
      -1,    82,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    98,    99,    -1,
     101,     3,     4,     5,    -1,    -1,    -1,    -1,    10,    11,
      12,    -1,    -1,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    59,    60,    61,
      62,    63,    64,    65,    66,    67,    -1,    -1,    -1,    71,
      72,    73,    74,    -1,    -1,    -1,    -1,    -1,    80,    -1,
      82,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    96,    97,    98,    99,    -1,   101,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   216,   217,   218,   219,   220,
      -1,    -1,    -1,    -1,    -1,   226,   227,   228,   229,   230,
     231,   232,   233,    -1,   235,   236,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   253,   254,    -1,    -1,    -1,    -1,    -1,   260,
      -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,   269,    -1,
      -1,   272,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   275,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   216,   217,   218,   219,   220,    -1,
      -1,    -1,    -1,    -1,   226,   227,   228,   229,   230,   231,
     232,   233,    -1,   235,   236,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   253,   254,    -1,    -1,    -1,    -1,    -1,   260,     3,
       4,    -1,     6,   265,    -1,    -1,    10,    11,    12,    -1,
     272,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,
      -1,    -1,    -1,    67,    13,    14,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    83,
      84,    85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
       4,    -1,    96,    97,    -1,    99,    10,    11,    12,    -1,
      -1,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,
      -1,    -1,    -1,    67,    -1,    -1,   105,   106,   107,   108,
     109,   110,   111,   112,   113,   114,   115,   116,   117,    83,
      84,    85,   121,   122,   123,   124,    -1,    -1,    -1,    -1,
     129,    -1,    96,    97,    -1,    99,    -1,    -1,    -1,   138,
     139,    -1,    -1,   142,   143,    -1,   145,   146,    -1,   148,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   216,    -1,    -1,    -1,   220,   166,    -1,    -1,
      -1,    -1,   226,   227,   228,    -1,   230,   231,   232,    -1,
      -1,    -1,   236,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   193,   194,   195,    -1,    -1,   253,
     254,    -1,    -1,    -1,    -1,    -1,   260,    -1,    -1,    -1,
      -1,   265,    -1,    -1,    -1,    -1,    -1,    -1,   272,    -1,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   216,   275,    -1,    -1,   220,    -1,    -1,    -1,
      -1,    -1,   226,   227,   228,    -1,   230,   231,   232,    -1,
      -1,   270,   236,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   253,
     254,    -1,    -1,    -1,    -1,    -1,   260,    -1,    -1,    -1,
      -1,   265,     3,     4,    -1,   269,    -1,    -1,   272,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    13,    14,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,     3,     4,    -1,    96,    97,     8,    99,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    -1,    -1,   105,
     106,   107,   108,   109,   110,   111,   112,   113,   114,   115,
     116,   117,    83,    84,    85,   121,   122,   123,   124,    -1,
      -1,    -1,    -1,   129,    -1,    96,    97,    -1,    99,    -1,
      -1,    -1,   138,   139,    -1,    -1,   142,   143,    -1,   145,
     146,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   216,    -1,    -1,    -1,   220,
     166,    -1,    -1,    -1,    -1,   226,   227,   228,    -1,   230,
     231,   232,    -1,    -1,    -1,   236,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   193,   194,   195,
      -1,    -1,   253,   254,    -1,    -1,    -1,    -1,    -1,   260,
      -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,   269,    -1,
      -1,   272,    -1,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   216,   275,    -1,    -1,   220,
      -1,    -1,    -1,    -1,    -1,   226,   227,   228,    -1,   230,
     231,   232,    -1,    -1,   270,   236,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   253,   254,    -1,    -1,    -1,    -1,    -1,   260,
       3,     4,    -1,    -1,   265,    -1,    -1,    10,    11,    12,
      -1,   272,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,
      -1,    -1,    -1,    -1,    67,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      83,    84,    85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    96,    97,    -1,    99,     3,     4,    -1,
       6,    -1,    -1,    -1,    10,    11,    12,    -1,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,    -1,
      -1,    67,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    83,    84,    85,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      96,    97,    -1,    99,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,    -1,   216,    -1,    -1,   264,   220,    -1,    -1,
      -1,    -1,   270,   226,   227,   228,    -1,   230,   231,   232,
      -1,    -1,    -1,   236,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     253,   254,    -1,    -1,    -1,    -1,    -1,   260,    -1,    -1,
      -1,    -1,   265,   266,    -1,    -1,    -1,    -1,    -1,   272,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   275,    -1,    -1,    -1,    -1,    -1,    -1,
     216,    -1,    -1,    -1,   220,    -1,    -1,    -1,    -1,    -1,
     226,   227,   228,    -1,   230,   231,   232,    -1,    -1,    -1,
     236,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   253,   254,    -1,
      -1,    -1,    -1,    -1,   260,     3,     4,    -1,     6,   265,
      -1,    -1,    10,    11,    12,    -1,   272,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,
      -1,    99,     3,     4,    -1,     6,    -1,    -1,    -1,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,    -1,   216,    -1,
      -1,   264,   220,    -1,    -1,    -1,    -1,   270,   226,   227,
     228,    -1,   230,   231,   232,    -1,    -1,    -1,   236,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   253,   254,    -1,    -1,    -1,
      -1,    -1,   260,    -1,     3,     4,    -1,   265,    -1,    -1,
      -1,    10,    11,    12,   272,    -1,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   216,    -1,    -1,    -1,   220,
      59,    60,    61,    62,    -1,   226,   227,   228,    67,   230,
     231,   232,    -1,    -1,    -1,   236,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,    -1,
      -1,    -1,   253,   254,    -1,    -1,    -1,    96,    97,   260,
      99,     3,     4,    -1,   265,    -1,    -1,    -1,    10,    11,
      12,   272,    -1,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,    61,
      62,    -1,    -1,    -1,    -1,    67,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    96,    97,    -1,    99,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,   216,    -1,    -1,
     264,   220,    -1,    -1,    -1,    -1,   270,   226,   227,   228,
      -1,   230,   231,   232,    -1,    -1,    -1,   236,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   253,   254,    -1,    -1,    -1,    -1,
      -1,   260,    -1,     3,     4,    -1,   265,   266,    -1,    -1,
      10,    11,    12,   272,    -1,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   216,    -1,    -1,    -1,   220,    59,
      60,    61,    62,    -1,   226,   227,   228,    67,   230,   231,
     232,    -1,    -1,    -1,   236,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    83,    84,    85,    -1,    -1,    -1,    -1,
      -1,   253,   254,    -1,    -1,    -1,    96,    97,   260,    99,
       3,     4,    -1,   265,   266,    -1,    -1,    10,    11,    12,
     272,    -1,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,
      -1,    -1,    -1,    -1,    67,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      83,    84,    85,    -1,    -1,    -1,    13,    14,    -1,    -1,
      -1,    -1,    -1,    96,    97,    -1,    99,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,    -1,   216,    -1,    -1,   264,
     220,    -1,    -1,    -1,    -1,   270,   226,   227,   228,    -1,
     230,   231,   232,    -1,    -1,    -1,   236,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   253,   254,    -1,    -1,    -1,    -1,    -1,
     260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,   269,
      -1,    -1,   272,    -1,    -1,    -1,    -1,    -1,   105,   106,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     117,    13,    14,    -1,   121,   122,   123,   124,    -1,    -1,
      -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   138,   139,   216,    -1,   142,   143,   220,   145,   146,
      -1,   148,    -1,   226,   227,   228,    -1,   230,   231,   232,
      -1,    -1,    -1,   236,    -1,    -1,    -1,    -1,    -1,   166,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     253,   254,    -1,    13,    14,    -1,    -1,   260,    -1,    -1,
      -1,    -1,   265,    -1,    -1,    -1,   193,   194,   195,   272,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,    -1,    -1,    -1,   121,
     122,   123,   124,    -1,    -1,    -1,    -1,   129,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   138,   139,    -1,    -1,
     142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   270,   166,   105,   106,   107,   108,   109,
     110,   111,   112,   113,   114,   115,   116,   117,    13,    14,
      -1,   121,   122,   123,   124,    -1,    -1,    -1,    -1,   129,
      -1,   193,   194,   195,    -1,    -1,    -1,    -1,   138,   139,
      -1,    -1,   142,   143,    -1,   145,   146,    -1,   148,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   166,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      13,    14,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   193,   194,   195,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   270,    -1,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,    -1,    -1,    -1,   121,   122,   123,   124,
      -1,    -1,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   138,   139,    -1,    -1,   142,   143,    -1,
     145,   146,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     270,   166,   105,   106,   107,   108,   109,   110,   111,   112,
     113,   114,   115,   116,   117,    13,    14,    -1,   121,   122,
     123,   124,    -1,    -1,    -1,    -1,   129,    -1,   193,   194,
     195,    -1,    -1,    -1,    -1,   138,   139,    -1,    -1,   142,
     143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   166,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    13,    14,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     193,   194,   195,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   270,    -1,   105,   106,   107,
     108,   109,   110,   111,   112,   113,   114,   115,   116,   117,
      -1,    -1,    -1,   121,   122,   123,   124,    -1,    -1,    -1,
      -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     138,   139,    -1,    -1,   142,   143,    -1,   145,   146,    -1,
     148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   270,   166,   105,
     106,   107,   108,   109,   110,   111,   112,   113,   114,   115,
     116,   117,    13,    14,    -1,   121,   122,   123,   124,    -1,
      -1,    -1,    -1,   129,    -1,   193,   194,   195,    -1,    -1,
      -1,    -1,   138,   139,    -1,    -1,   142,   143,    -1,   145,
     146,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     166,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    13,    14,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   193,   194,   195,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   270,    -1,   105,   106,   107,   108,   109,   110,
     111,   112,   113,   114,   115,   116,   117,    -1,    -1,    -1,
     121,   122,   123,   124,    -1,    -1,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,   139,    -1,
      -1,   142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   270,   166,   105,   106,   107,   108,
     109,   110,   111,   112,   113,   114,   115,   116,   117,    -1,
      -1,    -1,   121,   122,   123,   124,    -1,    -1,    -1,    -1,
     129,    -1,   193,   194,   195,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,   142,   143,    -1,   145,   146,    -1,   148,
      -1,    -1,     0,     1,    -1,    -1,     4,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    13,    14,   166,    -1,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,    -1,    -1,    -1,
      -1,   264,    -1,    -1,   193,   194,   195,    -1,    -1,    47,
      48,    49,   275,    -1,    -1,    -1,    -1,    -1,    -1,   270,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      68,    69,    70,    -1,    -1,    -1,    -1,    75,    76,    -1,
      -1,    -1,    -1,    81,    -1,    -1,    -1,    -1,    86,    87,
      88,    89,    90,    91,    92,    -1,    94,    95,    -1,    97,
      -1,    -1,    -1,    -1,   102,   103,   104,   105,   106,   107,
     108,   109,   110,   111,   112,   113,   114,   115,   116,   117,
      -1,   270,   120,   121,   122,   123,   124,    -1,    -1,   127,
      -1,   129,    -1,   131,   132,    -1,   134,   135,   136,   137,
     138,   139,   140,   141,   142,   143,   144,   145,   146,   147,
      -1,    -1,   150,   151,   152,    -1,   154,   155,   156,   157,
     158,   159,   160,   161,   162,   163,   164,   165,   166,   167,
     168,   169,   170,   171,   172,   173,   174,   175,   176,   177,
      -1,    -1,    -1,   181,   182,   183,    -1,    -1,    -1,   187,
      -1,    -1,    -1,    -1,   192,   193,   194,   195,    -1,    -1,
     198,    -1,   200,    -1,   202,   203,   204,   205,   206,   207,
     208,   209,   210,   211,   212,   213,   214,   215,    -1,     4,
      -1,    -1,    -1,    -1,   222,   223,   224,   225,    13,    14,
      -1,    -1,    -1,    -1,    -1,    -1,   234,    -1,   236,   237,
      -1,    -1,    -1,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,    -1,    47,    48,    49,   264,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   275,    -1,    -1,    -1,
      -1,    -1,    -1,    68,    69,    70,    -1,    -1,    -1,    -1,
      75,    76,    -1,    -1,    -1,    -1,    81,    -1,    -1,    -1,
      -1,    86,    87,    88,    89,    90,    91,    92,    -1,    94,
      95,    -1,    97,    -1,    -1,    -1,    -1,   102,   103,   104,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,    -1,    -1,   120,   121,   122,   123,   124,
      -1,    -1,   127,    -1,   129,    -1,   131,   132,    -1,   134,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,   146,   147,    -1,    -1,   150,   151,   152,    -1,   154,
     155,   156,   157,   158,   159,   160,   161,   162,   163,   164,
     165,   166,   167,   168,   169,   170,   171,   172,   173,   174,
     175,   176,   177,    -1,    -1,    -1,   181,   182,   183,    -1,
      -1,    -1,   187,    -1,    -1,    -1,    -1,   192,   193,   194,
     195,     4,     5,   198,    -1,   200,    -1,   202,   203,   204,
     205,   206,   207,   208,   209,   210,   211,   212,   213,   214,
     215,    -1,    -1,    -1,    -1,    -1,    -1,   222,   223,   224,
     225,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   234,
      -1,   236,   237,    -1,    -1,    -1,    -1,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    -1,    -1,    -1,    -1,
      63,    64,    65,    66,    -1,     4,     5,    -1,    71,    72,
      73,    74,    13,    14,    -1,    -1,    -1,    80,    -1,    82,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    98,    -1,    -1,   101,    -1,
      -1,    -1,   105,    -1,    -1,   108,    -1,    -1,   111,    -1,
     113,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      -1,   124,    -1,    -1,    63,    64,    65,    66,    -1,    -1,
      -1,    -1,    71,    72,    73,    74,    -1,    -1,    -1,    -1,
      -1,    80,   145,    82,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    98,
      -1,    -1,   101,    -1,   105,   106,   107,   108,   109,   110,
     111,   112,   113,   114,   115,   116,   117,    -1,    -1,    -1,
     121,   122,   123,   124,    -1,    -1,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,   139,    -1,
      -1,   142,   143,    -1,   145,   146,    -1,   148,    13,    14,
      -1,   152,    -1,    -1,   217,   218,   219,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   166,   229,    -1,    -1,   170,
     233,    -1,   235,   236,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   193,   194,   195,    -1,   264,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   275,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   217,   218,
     219,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     229,    -1,    -1,    -1,   233,    -1,   235,    -1,    -1,    -1,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,    -1,    -1,    -1,   121,   122,   123,   124,
      -1,    -1,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   138,   139,    -1,    -1,   142,   143,    -1,
     145,   146,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   166,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,   193,   194,
     195,    -1,    -1,    -1,    -1,   275,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   275,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   275,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   275,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   275,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   275,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   275,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   275,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   275,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   275,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   275,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   275,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   275,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   275,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   275,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   275,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   275,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   275,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   275,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   275,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   275,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   275,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   275,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   275,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   275,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   275,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   275,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,   270,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,    -1,    -1,    -1,
      -1,   264,    -1,    -1,    -1,    -1,    -1,   270,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,    -1,    -1,    -1,    -1,    -1,   270,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,
      -1,    -1,    -1,    -1,    -1,   270,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
      -1,    -1,    -1,    -1,   270,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,
      -1,    -1,    -1,   270,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,
      -1,    -1,   270,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,
      -1,   270,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,
     270,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,   270,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,   270,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,    -1,    -1,    -1,
      -1,   264,    -1,    -1,    -1,    -1,    -1,   270,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,    -1,    -1,    -1,    -1,    -1,   270,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,
      -1,    -1,    -1,    -1,    -1,   270,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
      -1,    -1,    -1,    -1,   270,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,
      -1,    -1,    -1,   270,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,
      -1,    -1,   270,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,
      -1,   270,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,
     270,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,   270,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,   270,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,    -1,    -1,    -1,
      -1,   264,    -1,    -1,    -1,    -1,    -1,   270,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,    -1,    -1,    -1,    -1,    -1,   270,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,
      -1,    -1,    -1,    -1,    -1,   270,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
      -1,    -1,    -1,    -1,   270,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,
      -1,    -1,    -1,   270,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,
      -1,    -1,   270,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,
      -1,   270,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,
     270,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,   270,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,   270,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,    -1,    -1,    -1,
      -1,   264,    -1,    -1,    -1,    -1,    -1,   270,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,    -1,    -1,    -1,    -1,    -1,   270,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,
      -1,    -1,    -1,    -1,    -1,   270,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
      -1,    -1,    -1,    -1,   270,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,
      -1,    -1,    -1,   270,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,
      -1,    -1,   270,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,
      -1,   270,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,
     270,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,    -1,    -1,    -1,    -1,   270,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,    -1,    -1,    -1,   269,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,    -1,    -1,    -1,    -1,   269,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
      -1,    -1,    -1,   269,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,    -1,    -1,    -1,    -1,   264,    -1,   266,    -1,
     268,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,    -1,    -1,   268,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,    -1,    -1,    -1,   268,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,
      -1,   268,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,   268,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,    -1,    -1,    -1,
      -1,   264,    -1,    -1,    -1,   268,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
      -1,    -1,   268,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,   268,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,   264,    -1,    -1,    -1,   268,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,
      -1,    -1,    -1,   268,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,
     268,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,    -1,    -1,   268,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
     264,    -1,    -1,    -1,   268,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,    -1,
      -1,   268,   242,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,   264,    -1,    -1,    -1,   268,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,    -1,    -1,    -1,
      -1,   264,    -1,    -1,    -1,   268,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264,    -1,
     266,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,   264,    -1,   266,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,   264
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint16 yystos[] =
{
       0,     1,   277,   278,     6,     0,     4,    13,    14,    47,
      48,    49,    68,    69,    70,    75,    76,    81,    86,    87,
      88,    89,    90,    91,    92,    94,    95,    97,   102,   103,
     104,   105,   106,   107,   108,   109,   110,   111,   112,   113,
     114,   115,   116,   117,   120,   121,   122,   123,   124,   127,
     129,   131,   132,   134,   135,   136,   137,   138,   139,   140,
     141,   142,   143,   144,   145,   146,   147,   150,   151,   152,
     154,   155,   156,   157,   158,   159,   160,   161,   162,   163,
     164,   165,   166,   167,   168,   169,   170,   171,   172,   173,
     174,   175,   176,   177,   181,   182,   183,   187,   192,   193,
     194,   195,   198,   200,   202,   203,   204,   205,   206,   207,
     208,   209,   210,   211,   212,   213,   214,   215,   222,   223,
     224,   225,   234,   236,   237,   279,   281,   282,   303,   322,
     324,   328,   331,   332,   333,   334,   335,   336,   337,   338,
     347,   349,   350,   357,   358,   359,   360,   366,   392,   393,
     269,   273,    14,   111,   265,   265,   265,     6,   269,     6,
       6,     6,     6,   265,     6,   269,     6,   269,   269,     6,
       6,     6,     6,   267,   267,     4,   368,   393,   265,   267,
     300,   105,   108,   111,   113,   324,   300,   265,   265,   265,
       4,   265,   265,   265,     4,   265,   265,   265,   265,   265,
     265,   265,   265,   265,   265,   265,   269,   128,   111,     6,
       6,   269,   105,   108,   111,   124,   327,   113,   265,     3,
      10,    11,    12,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    59,    60,    61,    62,    67,
      68,    77,    78,    79,    83,    84,    85,    96,    99,   105,
     108,   111,   113,   124,   125,   126,   129,   138,   143,   145,
     148,   198,   216,   220,   221,   226,   227,   228,   230,   231,
     232,   253,   254,   260,   265,   269,   272,   324,   325,   328,
     338,   347,   349,   361,   362,   366,   368,   374,   377,   393,
     265,   269,   269,   111,   111,   138,   108,   111,   113,   269,
     324,   108,   111,   112,   113,   124,   193,   325,   108,   111,
     265,   108,   170,   198,   214,   215,   269,   253,   254,   265,
     269,   371,   372,   371,   269,   269,   371,   269,   269,   265,
     111,   113,   111,   108,     4,    97,   209,   269,   393,     4,
       6,   105,     6,   108,   111,   108,   111,   124,   326,     5,
     265,   269,   374,   376,   111,     4,     4,     4,   376,     4,
     111,   265,   111,   265,   265,     4,   269,   380,   393,     4,
     265,   265,   265,     6,    33,   254,   361,   393,     6,   267,
       5,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      63,    64,    65,    66,    71,    72,    73,    74,    80,    82,
      98,   101,   217,   218,   219,   229,   233,   235,   384,   393,
     265,     4,   384,     5,   269,     5,   269,   324,   361,   267,
       6,   269,   265,   269,     6,   265,   269,     6,   273,     7,
     145,   209,   238,   239,   240,   241,   262,   263,   265,   267,
     271,   298,   299,   300,   324,   361,   383,   384,   393,     4,
     328,   329,   330,   269,     6,   361,   383,   384,   393,   383,
     383,   361,   383,   390,   391,   393,   361,   330,   361,   305,
     309,   265,   370,     9,   384,   265,   384,   361,   361,   361,
     265,   361,   361,   361,   265,   361,   361,   361,   361,   361,
     361,   361,   383,   361,   361,   361,   361,   376,   265,   254,
     361,   377,   378,   269,   376,   374,   383,   300,   300,   300,
     300,   300,   300,   300,   300,   300,   300,   300,   300,   300,
     300,   300,   300,   300,   300,   300,   300,   300,   300,   300,
     300,   300,   300,   265,   267,   300,   300,   300,   300,   300,
     300,   265,   300,   300,   265,   324,   325,   325,   325,   300,
     300,     5,   269,   269,   111,   108,   111,    68,   105,   138,
     324,   324,   325,   265,   300,   300,   265,   265,   265,   361,
     269,   361,   377,   361,   361,   270,   378,   368,   393,   201,
       5,   269,     8,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   264,     9,   265,   267,   271,   299,   300,   361,   378,
     378,   265,   265,   265,   374,   376,   376,   376,   330,   323,
     265,   269,   265,   265,   374,   269,   269,   361,     4,   374,
     269,   380,   269,   269,   371,   371,   371,   361,   361,   253,
     254,   269,   269,   371,   253,   254,   265,   330,   371,   269,
     378,   378,   361,   376,   376,   376,   265,   269,     4,   267,
     269,     6,   267,   330,     6,     6,   269,   269,   269,   269,
     376,   361,     8,     7,   269,   267,   267,   267,     6,     6,
     265,   361,   265,   361,   361,   271,   361,   269,   201,   361,
     361,   361,   300,   361,     6,   255,     9,   265,   267,   271,
     361,   300,   300,   300,   265,   265,   265,   300,   300,   300,
     300,   300,   300,   300,   300,   300,   300,   265,   265,   300,
     265,   267,     6,     6,   269,     6,     8,   330,     6,     8,
     330,   265,   269,   383,   378,   361,   330,   374,   374,   269,
     384,   324,     7,   361,   361,     4,    26,    37,    38,   114,
     115,   198,   199,   302,   374,     6,   266,   268,   269,   301,
     269,     6,   269,     6,     9,   265,   267,   271,   393,   270,
     138,   143,   145,   146,   148,   322,   324,   361,     6,   266,
     275,     9,   265,   267,   271,   266,   275,   266,   275,   275,
     266,   275,     9,   265,   271,   275,   270,   275,   268,   275,
     304,   268,   304,   100,   369,   367,   393,   275,   361,   275,
     266,   266,   266,   361,   266,   266,   266,   361,   266,   266,
     266,   266,   266,   266,   266,   266,   275,   266,   266,   266,
     270,     7,   361,   255,   270,   275,   361,     6,     6,   266,
     361,   361,   361,   361,   361,   361,   361,   361,   361,   361,
     361,   361,   361,   361,   361,   361,   361,   361,   377,   361,
     361,   361,   361,   361,   361,   361,   361,   361,   377,   377,
     393,   269,   361,   361,   383,   361,   383,   374,   383,   383,
     390,   269,   269,   269,   269,   361,   301,   393,     8,   361,
     361,   269,   269,   269,   326,   269,   269,   376,   374,   269,
     383,   383,   377,   368,   384,   368,   378,   266,   270,   271,
     300,    68,     8,   361,   361,   361,   361,   361,   361,   361,
     361,   361,   361,   361,   361,   361,   361,   269,   361,   377,
     361,   361,   361,   361,   361,   393,   361,   361,   302,   269,
     301,   266,   270,   270,   361,   361,   361,     7,     7,   354,
     354,   270,   265,   361,   361,   361,   361,     6,   174,   378,
     378,   269,   266,     6,   330,   269,   330,   330,   275,   275,
     275,   371,   371,   329,   329,   275,   361,   270,   342,   275,
     330,   270,   270,   266,     7,   355,     6,     7,   361,   361,
       6,   361,   330,   361,   270,   378,   378,   378,   361,     6,
     266,   270,   361,   378,   361,   361,   361,   361,   266,   361,
     266,   266,   198,   275,   330,   269,     8,   266,   266,   361,
     361,   393,   302,   268,   390,   383,   390,   383,   383,   383,
     383,   383,   383,   361,   383,   383,   383,   383,   272,   386,
     393,   384,   383,   383,   383,   368,   393,   378,   270,   270,
     270,   270,   361,   330,   268,   270,   266,   152,   170,   348,
     266,   270,   275,   361,     6,   269,   374,   266,   268,   271,
       7,     7,   298,   299,     6,   378,     7,   241,   298,   361,
     283,   393,   361,   361,   302,   267,   265,   138,   324,   325,
     324,   269,   270,     6,   248,   249,   280,   378,   393,   361,
     361,   302,     6,   378,     6,   378,   361,     6,   383,   391,
     393,   266,   302,   361,   361,     6,   393,     6,   383,   361,
     266,   267,   361,   275,   384,     7,     7,     7,   266,     7,
       7,     7,   266,     7,     7,     7,     7,     7,     7,     7,
     361,     7,     7,     7,   361,   266,     6,   269,   361,   377,
     270,     6,   301,   301,   301,   301,   301,   301,   301,   301,
     301,   301,   301,   301,   275,   301,   301,   301,   301,   301,
     301,   301,   301,   301,   275,   275,   275,   275,   275,   266,
     268,   268,   378,   275,   275,   301,   275,   301,   275,   275,
     275,   266,   378,   361,   361,   361,   363,   301,   270,   270,
     270,   361,   361,   361,   269,   361,   379,   384,   361,   275,
     275,   301,   301,   266,   271,   266,   271,   275,   300,   364,
     270,     7,   302,   301,   374,   270,     8,     8,   378,   271,
     266,   268,   265,   267,   299,   300,   378,     7,   269,   269,
     266,   266,   266,   361,   374,     4,   352,     6,   354,   318,
     361,   384,   266,   270,   266,   266,   361,   270,   270,   378,
     271,   270,   330,   270,   270,   371,   361,   361,   270,   270,
     361,   371,   149,   149,   167,   178,   179,   180,   184,   185,
     344,   346,   353,   371,   339,   269,   269,     7,   361,     6,
     361,   266,   270,   268,   270,   268,   270,   270,   270,   270,
       6,   270,   268,   268,   275,   266,     7,   266,     7,     7,
     271,   361,   270,   361,   361,   271,   265,   267,     7,   271,
     301,   275,   301,   301,   266,   266,   275,   301,   301,   275,
     275,   301,   301,   301,   301,   361,   301,     9,   385,   275,
     266,   275,   301,   271,   275,   365,   268,   270,   266,   270,
     273,   201,     7,   170,     6,   361,   270,   269,     6,   374,
     270,   361,     6,     7,   298,   299,   271,   298,   299,   302,
     269,   381,   393,   384,   361,     6,   270,    50,    50,   374,
     270,     4,   188,   189,   190,   191,   270,   286,   290,   293,
     295,   296,   337,   271,   266,   268,   265,   361,   361,   265,
     269,   265,   269,     8,   378,   383,   266,   271,   266,   268,
     265,   266,   266,   275,   271,   265,   270,   275,     7,   300,
       4,    26,    37,    38,   312,   313,   314,   301,   361,   301,
     371,   374,   374,     7,   374,   374,   374,     7,   374,   374,
     374,   374,   374,   374,   374,   266,   275,   374,   374,   374,
       6,     7,   329,   361,   361,   361,   361,   361,   361,   270,
     361,   361,   361,   374,   383,   383,   270,   270,   270,   270,
     275,   311,   270,   270,   270,   361,   270,   270,   275,   270,
     361,   361,   302,   302,   361,   361,   266,   374,   300,   361,
     361,   270,   302,   299,   271,   299,   361,   361,   301,   270,
     374,   378,   378,     7,     7,     7,   149,   351,     6,     6,
     266,   275,     7,     7,     7,     6,     7,     7,   270,     4,
     302,   270,   275,   275,   275,   270,   270,   123,   125,     4,
       6,   361,   269,     6,   265,   270,   346,     6,   186,   275,
     344,   345,   329,   329,   374,     6,   269,   105,     6,     6,
       6,   111,     7,     7,     6,     6,   361,     7,   374,     7,
     374,   374,     4,   275,     8,     8,   266,   302,   302,   302,
     378,   383,   361,   383,   272,   275,   315,   383,   383,   302,
     383,   266,   275,     6,   269,   324,   269,     6,   361,     6,
     269,   374,   270,   270,   361,     6,   198,   199,   302,   361,
       6,     7,   380,   382,     6,   267,     6,     6,   301,   300,
     300,     6,   287,   265,   265,   269,   297,     6,   302,   271,
     383,   361,   268,   266,   361,     8,   378,   379,   361,   378,
     270,   270,     6,     6,   280,   302,   271,   361,     6,     6,
     361,   302,   266,     6,   361,   269,   361,   384,   301,    50,
     269,   374,   384,   387,   361,   361,   361,   268,   275,     6,
     266,     6,     6,   142,   320,   320,   374,     6,     6,     6,
     374,   149,   201,   319,     6,     6,     6,     6,     6,     6,
     361,     6,     6,     6,     5,   270,   301,   301,   301,   301,
     301,   301,   301,   275,   275,   275,   266,   301,   301,   313,
     301,   129,   129,   129,   270,   201,   384,   266,   301,   266,
     300,   364,   301,     6,   301,   265,   267,   300,   302,   266,
     268,   301,     6,   270,   270,   374,   374,   374,     4,     6,
     298,   361,   374,   374,   374,   269,   269,     7,     6,     7,
     361,   361,   361,   269,   269,   269,   269,   267,     6,   361,
     374,   361,   149,   343,     6,   361,   371,   270,   270,   270,
       6,   378,   269,   269,   361,   361,   268,   374,     6,   374,
       6,   197,   361,   361,   361,   265,   267,     6,     6,     7,
     301,   275,   275,   301,   275,   361,     4,   213,   316,   317,
     301,   266,   301,   365,   384,   361,   269,   330,     6,   330,
     275,     6,     6,   271,     7,     7,   298,   299,     6,   380,
     270,   275,   361,   298,   269,   301,   388,   389,   390,   388,
     265,   361,   361,   373,   374,   269,   265,     4,     6,   266,
       6,   266,   270,   270,   270,   266,   270,     6,     6,   383,
     265,     4,   266,   275,   265,   270,   275,   374,   384,     7,
     300,   310,   361,   377,   314,     6,   371,     6,     6,     6,
     149,   321,   105,   124,   109,     6,   266,   275,     5,     6,
     361,   361,   361,   269,   269,   269,   111,   361,   266,   364,
     361,   361,   301,   299,   269,   269,     6,   319,     6,   361,
     374,   149,   149,     4,     6,   378,   378,   361,   374,   384,
     270,   266,   270,   275,   329,   329,   361,   361,   361,   270,
     275,   266,   123,   125,   270,   275,   270,   378,   361,     6,
       6,     6,     6,     6,   374,   270,   275,     8,   270,   266,
     254,   269,   361,   375,   384,   383,   361,   383,   361,   384,
     387,   389,   384,   275,   266,   275,   270,   361,   348,   348,
     374,   302,   381,   384,   361,     6,     6,   380,   268,   374,
     390,     6,   301,   301,   284,   361,   275,   275,   270,   275,
     285,   361,   361,     6,     6,     6,     6,     6,   361,   361,
     266,     6,   361,   306,   308,   269,   389,   270,   275,     7,
       7,   153,     6,   269,   269,   269,   361,     5,   301,   301,
     275,   361,   361,   361,   269,   301,   266,   266,   268,   378,
     378,     6,     6,   361,   361,   269,   270,   270,   269,     6,
       6,   269,   361,   270,   270,   270,   270,   268,     6,   374,
       7,   269,   269,   269,   361,     6,   270,   270,   196,   361,
     361,   269,   270,   378,     6,     6,     6,   266,   301,   301,
     317,   384,   270,   270,   270,   270,     7,     6,     6,     6,
     271,     6,   270,     6,     6,   266,   275,   361,   361,   269,
     374,   270,   275,   266,   266,   275,   270,   311,   315,   374,
     301,   361,   384,   393,   378,   378,   361,   266,     6,   361,
     275,   270,   275,   361,   364,   270,   270,     6,     6,   373,
     154,   155,   159,   356,   154,   155,   356,   378,   329,   270,
     275,     6,   270,   374,   361,   361,   330,   270,     6,   361,
     270,   270,   378,   270,   266,     6,   269,     6,   380,   199,
     288,   361,   275,   275,   373,     6,   361,   361,     6,   270,
     270,   307,     7,   265,   270,   270,   270,   275,   361,   361,
     270,   266,   269,   270,   269,   371,   374,     6,   269,   371,
       6,   270,   270,   361,     6,   149,   270,   270,   340,   269,
       6,   270,     6,   330,     6,   269,   361,   361,   270,   275,
     311,   384,   266,   361,   270,   270,   378,     6,   371,     6,
     371,     6,     6,   270,   361,   345,   330,   348,   285,   266,
     275,     6,   269,   361,   270,   275,   270,   275,   275,     6,
     270,   341,   270,   270,   291,   361,   373,   270,   361,   371,
     371,   345,     6,     6,   269,   266,   270,     6,   301,   275,
     275,   270,   289,   383,   294,   269,   361,   361,   270,   275,
     269,   373,   270,   270,     6,   383,   292,   383,   270,     6,
       6,   270,   275,     6,     6,   383
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *bottom, yytype_int16 *top)
#else
static void
yy_stack_print (bottom, top)
    yytype_int16 *bottom;
    yytype_int16 *top;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; bottom <= top; ++bottom)
    YYFPRINTF (stderr, " %d", *bottom);
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yyrule)
    YYSTYPE *yyvsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      fprintf (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       		       );
      fprintf (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
      char const *yyp = yystr;

      for (;;)
	switch (*++yyp)
	  {
	  case '\'':
	  case ',':
	    goto do_not_strip_quotes;

	  case '\\':
	    if (*++yyp != '\\')
	      goto do_not_strip_quotes;
	    /* Fall through.  */
	  default:
	    if (yyres)
	      yyres[yyn] = *yyp;
	    yyn++;
	    break;

	  case '"':
	    if (yyres)
	      yyres[yyn] = '\0';
	    return yyn;
	  }
    do_not_strip_quotes: ;
    }

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yymsg, yytype, yyvaluep)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  YYUSE (yyvaluep);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}


/* Prevent warnings from -Wmissing-prototypes.  */

#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */



/* The look-ahead symbol.  */
int yychar;

/* The semantic value of the look-ahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;



/*----------.
| yyparse.  |
`----------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{
  
  int yystate;
  int yyn;
  int yyresult;
  /* Number of tokens to shift before error messages enabled.  */
  int yyerrstatus;
  /* Look-ahead token as an internal (translated) token number.  */
  int yytoken = 0;
#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

  /* Three stacks and their tools:
     `yyss': related to states,
     `yyvs': related to semantic values,
     `yyls': related to locations.

     Refer to the stacks thru separate pointers, to allow yyoverflow
     to reallocate them elsewhere.  */

  /* The state stack.  */
  yytype_int16 yyssa[YYINITDEPTH];
  yytype_int16 *yyss = yyssa;
  yytype_int16 *yyssp;

  /* The semantic value stack.  */
  YYSTYPE yyvsa[YYINITDEPTH];
  YYSTYPE *yyvs = yyvsa;
  YYSTYPE *yyvsp;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  YYSIZE_T yystacksize = YYINITDEPTH;

  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;


  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY;		/* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */

  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;


	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),

		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss);
	YYSTACK_RELOCATE (yyvs);

#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;


      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

  /* Do appropriate processing given the current state.  Read a
     look-ahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to look-ahead token.  */
  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a look-ahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid look-ahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the look-ahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);

  /* Discard the shifted token unless it is eof.  */
  if (yychar != YYEOF)
    yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;

  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 3:
#line 348 "Gmsh.y"
    { yyerrok; return 1; ;}
    break;

  case 6:
#line 359 "Gmsh.y"
    { return 1; ;}
    break;

  case 7:
#line 360 "Gmsh.y"
    { return 1; ;}
    break;

  case 8:
#line 361 "Gmsh.y"
    { return 1; ;}
    break;

  case 9:
#line 363 "Gmsh.y"
    {
      // synchronize with GModel before switching kernel
      if(GModel::current()->getGEOInternals()->getChanged())
        GModel::current()->getGEOInternals()->synchronize(GModel::current());
      syncCAD(false);
      gmsh_yyfactory = (yyvsp[(3) - (5)].c);
      if(gmsh_yyfactory == "OpenCASCADE"){
        if(!GModel::current()->getOCCInternals())
          GModel::current()->createOCCInternals();
        for(int dim = -2; dim <= 3; dim++)
          GModel::current()->getOCCInternals()->setMaxTag
            (dim, std::max(GModel::current()->getOCCInternals()->getMaxTag(dim),
                           GModel::current()->getGEOInternals()->getMaxTag(dim)));
      }
      else if(gmsh_yyfactory == "Discrete"){
        if(!GModel::current()->getDiscreteCADInternals())
          GModel::current()->createDiscreteCADInternals();
      }
      else {
        if(gmsh_yyfactory != "Built-in" && gmsh_yyfactory != "Gmsh")
          yymsg(1, "Unknown factory \"%s\" - using \"Built-in\" instead", (yyvsp[(3) - (5)].c));
        if(GModel::current()->getOCCInternals()){
          for(int dim = -2; dim <= 3; dim++)
            GModel::current()->getGEOInternals()->setMaxTag
              (dim, std::max(GModel::current()->getGEOInternals()->getMaxTag(dim),
                             GModel::current()->getOCCInternals()->getMaxTag(dim)));
        }
      }
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 10:
#line 393 "Gmsh.y"
    { return 1; ;}
    break;

  case 11:
#line 394 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (1)].l)); return 1; ;}
    break;

  case 12:
#line 395 "Gmsh.y"
    { return 1; ;}
    break;

  case 13:
#line 396 "Gmsh.y"
    { return 1; ;}
    break;

  case 14:
#line 397 "Gmsh.y"
    { return 1; ;}
    break;

  case 15:
#line 398 "Gmsh.y"
    { return 1; ;}
    break;

  case 16:
#line 401 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (1)].l)); if(yychar == YYEMPTY) return 1; ;}
    break;

  case 17:
#line 402 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (1)].l)); return 1; ;}
    break;

  case 18:
#line 403 "Gmsh.y"
    { return 1; ;}
    break;

  case 19:
#line 404 "Gmsh.y"
    { return 1; ;}
    break;

  case 20:
#line 405 "Gmsh.y"
    { return 1; ;}
    break;

  case 21:
#line 406 "Gmsh.y"
    { return 1; ;}
    break;

  case 22:
#line 407 "Gmsh.y"
    { return 1; ;}
    break;

  case 23:
#line 408 "Gmsh.y"
    { return 1; ;}
    break;

  case 24:
#line 409 "Gmsh.y"
    { return 1; ;}
    break;

  case 25:
#line 414 "Gmsh.y"
    {
      (yyval.c) = (char*)"w";
    ;}
    break;

  case 26:
#line 418 "Gmsh.y"
    {
      (yyval.c) = (char*)"a";
    ;}
    break;

  case 27:
#line 425 "Gmsh.y"
    {
      Msg::Direct("%s", (yyvsp[(3) - (5)].c));
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 28:
#line 430 "Gmsh.y"
    {
      Msg::Warning("%s", (yyvsp[(3) - (5)].c));
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 29:
#line 435 "Gmsh.y"
    {
      Msg::Error("%s", (yyvsp[(3) - (5)].c));
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 30:
#line 440 "Gmsh.y"
    {
      std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(6) - (7)].c));
      FILE *fp = Fopen(tmp.c_str(), (yyvsp[(5) - (7)].c));
      if(!fp){
	yymsg(0, "Unable to open file '%s'", tmp.c_str());
      }
      else{
	fprintf(fp, "%s\n", (yyvsp[(3) - (7)].c));
	fclose(fp);
      }
      Free((yyvsp[(3) - (7)].c));
      Free((yyvsp[(6) - (7)].c));
    ;}
    break;

  case 31:
#line 454 "Gmsh.y"
    {
      std::string tmpstring;
      int i = printListOfDouble((yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].l), tmpstring);
      if(i < 0)
	yymsg(0, "Too few arguments in Printf");
      else if(i > 0)
	yymsg(0, "%d extra argument%s in Printf", i, (i > 1) ? "s" : "");
      else
	Msg::Direct("%s", tmpstring.c_str());
      Free((yyvsp[(3) - (7)].c));
      List_Delete((yyvsp[(5) - (7)].l));
    ;}
    break;

  case 32:
#line 467 "Gmsh.y"
    {
      std::string tmpstring;
      int i = printListOfDouble((yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].l), tmpstring);
      if(i < 0)
	yymsg(1, "Too few arguments in Error");
      else if(i > 0)
	yymsg(1, "%d extra argument%s in Error", i, (i > 1) ? "s" : "");
      else
	Msg::Warning("%s", tmpstring.c_str());
      Free((yyvsp[(3) - (7)].c));
      List_Delete((yyvsp[(5) - (7)].l));
    ;}
    break;

  case 33:
#line 480 "Gmsh.y"
    {
      std::string tmpstring;
      int i = printListOfDouble((yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].l), tmpstring);
      if(i < 0)
	yymsg(0, "Too few arguments in Error");
      else if(i > 0)
	yymsg(0, "%d extra argument%s in Error", i, (i > 1) ? "s" : "");
      else
	Msg::Error("%s", tmpstring.c_str());
      Free((yyvsp[(3) - (7)].c));
      List_Delete((yyvsp[(5) - (7)].l));
    ;}
    break;

  case 34:
#line 493 "Gmsh.y"
    {
      std::string tmpstring;
      int i = printListOfDouble((yyvsp[(3) - (9)].c), (yyvsp[(5) - (9)].l), tmpstring);
      if(i < 0)
	yymsg(0, "Too few arguments in Printf");
      else if(i > 0)
	yymsg(0, "%d extra argument%s in Printf", i, (i > 1) ? "s" : "");
      else{
        std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(8) - (9)].c));
	FILE *fp = Fopen(tmp.c_str(), (yyvsp[(7) - (9)].c));
	if(!fp){
	  yymsg(0, "Unable to open file '%s'", tmp.c_str());
	}
	else{
	  fprintf(fp, "%s\n", tmpstring.c_str());
	  fclose(fp);
	}
      }
      Free((yyvsp[(3) - (9)].c));
      Free((yyvsp[(8) - (9)].c));
      List_Delete((yyvsp[(5) - (9)].l));
    ;}
    break;

  case 35:
#line 521 "Gmsh.y"
    {
#if defined(HAVE_POST)
      if(!strcmp((yyvsp[(1) - (6)].c), "View") && ViewData->finalize()){
	ViewData->setName((yyvsp[(2) - (6)].c));
	ViewData->setFileName(gmsh_yyname);
	ViewData->setFileIndex(gmsh_yyviewindex++);
	new PView(ViewData);
      }
      else
	delete ViewData;
#endif
      Free((yyvsp[(1) - (6)].c)); Free((yyvsp[(2) - (6)].c));
    ;}
    break;

  case 36:
#line 535 "Gmsh.y"
    {
#if defined(HAVE_POST)
      if(!strcmp((yyvsp[(2) - (6)].c), "View")){
	int index = (int)(yyvsp[(4) - (6)].d);
	if(index >= 0 && index < (int)PView::list.size())
	  new PView(PView::list[index], false);
        else
	  yymsg(0, "Unknown view %d", index);
      }
#endif
      Free((yyvsp[(2) - (6)].c));
    ;}
    break;

  case 37:
#line 548 "Gmsh.y"
    {
#if defined(HAVE_POST)
      if(!strcmp((yyvsp[(2) - (6)].c), "View")){
	int index = (int)(yyvsp[(4) - (6)].d);
	if(index >= 0 && index < (int)PView::list.size())
	  new PView(PView::list[index], true);
        else
	  yymsg(0, "Unknown view %d", index);
      }
#endif
      Free((yyvsp[(2) - (6)].c));
    ;}
    break;

  case 38:
#line 561 "Gmsh.y"
    {
#if defined(HAVE_POST)
      if(!strcmp((yyvsp[(2) - (8)].c), "View")){
	int index = (int)(yyvsp[(4) - (8)].d), index2 = (int)(yyvsp[(6) - (8)].d);
	if(index >= 0 && index < (int)PView::list.size() &&
           index2 >= 0 && index2 < (int)PView::list.size()){
          PView::list[index2]->setOptions(PView::list[index]->getOptions());
        }
        else
	  yymsg(0, "Unknown view %d or %d", index, index2);
      }
#endif
      Free((yyvsp[(2) - (8)].c));
    ;}
    break;

  case 39:
#line 579 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewData = new PViewDataList();
#endif
    ;}
    break;

  case 46:
#line 594 "Gmsh.y"
    { ViewCoord.push_back((yyvsp[(1) - (1)].d)); ;}
    break;

  case 47:
#line 596 "Gmsh.y"
    { ViewCoord.push_back((yyvsp[(3) - (3)].d)); ;}
    break;

  case 48:
#line 601 "Gmsh.y"
    { if(ViewValueList) ViewValueList->push_back((yyvsp[(1) - (1)].d)); ;}
    break;

  case 49:
#line 603 "Gmsh.y"
    { if(ViewValueList) ViewValueList->push_back((yyvsp[(3) - (3)].d)); ;}
    break;

  case 50:
#line 608 "Gmsh.y"
    {
#if defined(HAVE_POST)
      // the list of the element type named by the 2 first letters (e.g. ST
      // for scalar triangles), of order 2 if followed by 2 (e.g. ST2)
      ViewValueList = 0;
      for(int i = 0; i < 24; i++){
        const PViewDataList::listKind &k = PViewDataList::listKinds[i];
        if(!strncmp((yyvsp[(1) - (1)].c), k.name, 2)){
          ViewValueList = ViewData->incrementList(k.numComp, k.type);
          if(strlen((yyvsp[(1) - (1)].c)) > 2 && k.type != TYPE_PNT) ViewData->setOrder2(k.type);
          break;
        }
      }
      if(!ViewValueList) yymsg(0, "Unknown element type '%s'", (yyvsp[(1) - (1)].c));
#endif
      ViewCoord.clear();
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 51:
#line 627 "Gmsh.y"
    {
#if defined(HAVE_POST)
      if(ViewValueList){
	for(int i = 0; i < 3; i++)
	  for(std::size_t j = 0; j < ViewCoord.size() / 3; j++)
	    ViewValueList->push_back(ViewCoord[3 * j + i]);
      }
#endif
    ;}
    break;

  case 53:
#line 641 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(1) - (1)].c));
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 54:
#line 646 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(3) - (3)].c));
      Free((yyvsp[(3) - (3)].c));
    ;}
    break;

  case 55:
#line 654 "Gmsh.y"
    {
      ViewStrings.clear();
    ;}
    break;

  case 56:
#line 658 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewData->addString2D((yyvsp[(3) - (13)].d), (yyvsp[(5) - (13)].d), (yyvsp[(7) - (13)].d), ViewStrings);
#endif
    ;}
    break;

  case 57:
#line 667 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(1) - (1)].c));
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 58:
#line 672 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(3) - (3)].c));
      Free((yyvsp[(3) - (3)].c));
    ;}
    break;

  case 59:
#line 680 "Gmsh.y"
    {
      ViewStrings.clear();
    ;}
    break;

  case 60:
#line 684 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewData->addString3D((yyvsp[(3) - (15)].d), (yyvsp[(5) - (15)].d), (yyvsp[(7) - (15)].d), (yyvsp[(9) - (15)].d), ViewStrings);
#endif
    ;}
    break;

  case 61:
#line 694 "Gmsh.y"
    {
#if defined(HAVE_POST)
      int type =
	ViewData->getNumLines() ? TYPE_LIN :
	ViewData->getNumTriangles() ? TYPE_TRI :
	ViewData->getNumQuadrangles() ? TYPE_QUA :
	ViewData->getNumTetrahedra() ? TYPE_TET :
	ViewData->getNumPyramids() ? TYPE_PYR :
	ViewData->getNumPrisms() ? TYPE_PRI :
      	ViewData->getNumHexahedra() ? TYPE_HEX :
	0;
      ViewData->setInterpolationMatrices(type, ListOfListOfDouble2Matrix((yyvsp[(3) - (8)].l)),
                                         ListOfListOfDouble2Matrix((yyvsp[(6) - (8)].l)));
#endif
    ;}
    break;

  case 62:
#line 713 "Gmsh.y"
    {
#if defined(HAVE_POST)
      int type =
	ViewData->getNumLines() ? TYPE_LIN :
	ViewData->getNumTriangles() ? TYPE_TRI :
	ViewData->getNumQuadrangles() ? TYPE_QUA :
	ViewData->getNumTetrahedra() ? TYPE_TET :
      	ViewData->getNumHexahedra() ? TYPE_HEX :
	0;
      ViewData->setInterpolationMatrices(type, ListOfListOfDouble2Matrix((yyvsp[(3) - (14)].l)),
                                         ListOfListOfDouble2Matrix((yyvsp[(6) - (14)].l)),
                                         ListOfListOfDouble2Matrix((yyvsp[(9) - (14)].l)),
                                         ListOfListOfDouble2Matrix((yyvsp[(12) - (14)].l)));
#endif
    ;}
    break;

  case 63:
#line 732 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewTime.clear();
      ViewValueList = &ViewTime;
#endif
    ;}
    break;

  case 64:
#line 739 "Gmsh.y"
    {
#if defined(HAVE_POST)
      for(auto t : ViewTime) ViewData->addTime(t);
#endif
    ;}
    break;

  case 65:
#line 749 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 66:
#line 750 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 67:
#line 751 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 68:
#line 752 "Gmsh.y"
    { (yyval.i) = 3; ;}
    break;

  case 69:
#line 753 "Gmsh.y"
    { (yyval.i) = 4; ;}
    break;

  case 70:
#line 757 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 71:
#line 758 "Gmsh.y"
    { (yyval.i) = -1; ;}
    break;

  case 72:
#line 764 "Gmsh.y"
    { (yyval.c) = (char*)"("; ;}
    break;

  case 73:
#line 764 "Gmsh.y"
    { (yyval.c) = (char*)"["; ;}
    break;

  case 74:
#line 766 "Gmsh.y"
    { (yyval.c) = (char*)")"; ;}
    break;

  case 75:
#line 766 "Gmsh.y"
    { (yyval.c) = (char*)"]"; ;}
    break;

  case 76:
#line 771 "Gmsh.y"
    { (yyval.c) = (yyvsp[(1) - (1)].c); ;}
    break;

  case 77:
#line 772 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(4 * sizeof(char)); strcpy((yyval.c), "Min"); ;}
    break;

  case 78:
#line 773 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(4 * sizeof(char)); strcpy((yyval.c), "Max"); ;}
    break;

  case 79:
#line 774 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(5 * sizeof(char)); strcpy((yyval.c), "Step"); ;}
    break;

  case 80:
#line 775 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(4 * sizeof(char)); strcpy((yyval.c), "Box"); ;}
    break;

  case 81:
#line 776 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(9 * sizeof(char)); strcpy((yyval.c), "Cylinder"); ;}
    break;

  case 85:
#line 786 "Gmsh.y"
    {
      Msg::SetOnelabNumber((yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].d));
      Free((yyvsp[(3) - (7)].c));
    ;}
    break;

  case 86:
#line 791 "Gmsh.y"
    {
      Msg::SetOnelabString((yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].c));
      Free((yyvsp[(3) - (7)].c));
      Free((yyvsp[(5) - (7)].c));
    ;}
    break;

  case 87:
#line 797 "Gmsh.y"
    {
      if(!gmsh_yysymbols.count((yyvsp[(1) - (4)].c)) && (yyvsp[(2) - (4)].i) && List_Nbr((yyvsp[(3) - (4)].l)) == 1){
        yymsg(0, "Unknown variable '%s'", (yyvsp[(1) - (4)].c));
      }
      else{
        gmsh_yysymbol &s(gmsh_yysymbols[(yyvsp[(1) - (4)].c)]);
        if(!(yyvsp[(2) - (4)].i)) s.list = (List_Nbr((yyvsp[(3) - (4)].l)) != 1); // list if 0 or > 1 elements
        if(!s.list){ // single expression
          if(List_Nbr((yyvsp[(3) - (4)].l)) != 1){
            yymsg(0, "Cannot assign list to variable '%s'", (yyvsp[(1) - (4)].c));
          }
          else{
            double d;
            List_Read((yyvsp[(3) - (4)].l), 0, &d);
            if(s.value.empty()){
              if((yyvsp[(2) - (4)].i)) yymsg(1, "Uninitialized variable '%s'", (yyvsp[(1) - (4)].c));
              s.value.resize(1, 0.);
            }
            switch((yyvsp[(2) - (4)].i)){
            case 0 : s.value[0] = d; break;
            case 1 : s.value[0] += d; break;
            case 2 : s.value[0] -= d; break;
            case 3 : s.value[0] *= d; break;
            case 4 :
              if(d) s.value[0] /= d;
              else yymsg(0, "Division by zero in '%s /= %g'", (yyvsp[(1) - (4)].c), d);
              break;
            }
          }
        }
        else{
          // list of expressions; this is not recommended (should use [] or ()
          // notation instead)
          switch((yyvsp[(2) - (4)].i)){
          case 0: // affect
            s.value.clear(); // fall-through
          case 1: // append
            for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
              double d;
              List_Read((yyvsp[(3) - (4)].l), i, &d);
              s.value.push_back(d);
            }
            break;
          case 2: // remove
            for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
              double d;
              List_Read((yyvsp[(3) - (4)].l), i, &d);
              auto it = std::find(s.value.begin(), s.value.end(), d);
              if(it != s.value.end()) s.value.erase(it);
            }
            break;
          default:
            yymsg(0, "Operators *= and /= not available for lists");
            break;
          }
        }
      }
      Free((yyvsp[(1) - (4)].c));
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 88:
#line 858 "Gmsh.y"
    {
      if(!gmsh_yysymbols.count((yyvsp[(1) - (3)].c)))
	yymsg(0, "Unknown variable '%s'", (yyvsp[(1) - (3)].c));
      else{
        gmsh_yysymbol &s(gmsh_yysymbols[(yyvsp[(1) - (3)].c)]);
        if(!s.list && s.value.empty())
          yymsg(0, "Uninitialized variable '%s'", (yyvsp[(1) - (3)].c));
        else if(!s.list)
          s.value[0] += (yyvsp[(2) - (3)].i);
        else
          yymsg(0, "Variable '%s' is a list", (yyvsp[(1) - (3)].c));
      }
      Free((yyvsp[(1) - (3)].c));
    ;}
    break;

  case 89:
#line 873 "Gmsh.y"
    {
      gmsh_yysymbol &s(gmsh_yysymbols[(yyvsp[(1) - (6)].c)]);
      s.list = true;
      double d;
      switch((yyvsp[(4) - (6)].i)){
      case 0: // affect
        s.value.clear(); // fall-through
      case 1: // append
        for(int i = 0; i < List_Nbr((yyvsp[(5) - (6)].l)); i++){
          List_Read((yyvsp[(5) - (6)].l), i, &d);
          s.value.push_back(d);
        }
        break;
      case 2: // remove
        for(int i = 0; i < List_Nbr((yyvsp[(5) - (6)].l)); i++){
          List_Read((yyvsp[(5) - (6)].l), i, &d);
          auto it = std::find(s.value.begin(), s.value.end(), d);
          if(it != s.value.end()) s.value.erase(it);
        }
        break;
      default:
        yymsg(0, "Operators *= and /= not available for lists");
        break;
      }
      Free((yyvsp[(1) - (6)].c));
      List_Delete((yyvsp[(5) - (6)].l));
    ;}
    break;

  case 90:
#line 901 "Gmsh.y"
    {
      assignVariables((yyvsp[(1) - (9)].c), (yyvsp[(4) - (9)].l), (yyvsp[(7) - (9)].i), (yyvsp[(8) - (9)].l));
      Free((yyvsp[(1) - (9)].c));
      List_Delete((yyvsp[(4) - (9)].l));
      List_Delete((yyvsp[(8) - (9)].l));
    ;}
    break;

  case 91:
#line 910 "Gmsh.y"
    {
      assignVariable((yyvsp[(1) - (7)].c), (int)(yyvsp[(3) - (7)].d), (yyvsp[(5) - (7)].i), (yyvsp[(6) - (7)].d));
      Free((yyvsp[(1) - (7)].c));
    ;}
    break;

  case 92:
#line 915 "Gmsh.y"
    {
      incrementVariable((yyvsp[(1) - (6)].c), (int)(yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].i));
      Free((yyvsp[(1) - (6)].c));
    ;}
    break;

  case 93:
#line 923 "Gmsh.y"
    {
      assignVariable((yyvsp[(1) - (7)].c), (int)(yyvsp[(3) - (7)].d), (yyvsp[(5) - (7)].i), (yyvsp[(6) - (7)].d));
      Free((yyvsp[(1) - (7)].c));
    ;}
    break;

  case 94:
#line 928 "Gmsh.y"
    {
      incrementVariable((yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].i));
      Free((yyvsp[(1) - (6)].c));
    ;}
    break;

  case 95:
#line 936 "Gmsh.y"
    {
      gmsh_yystringsymbols[(yyvsp[(1) - (4)].c)] = std::vector<std::string>(1, (yyvsp[(3) - (4)].c));
      Free((yyvsp[(1) - (4)].c));
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 96:
#line 945 "Gmsh.y"
    {
      gmsh_yystringsymbols[(yyvsp[(1) - (8)].c)] = std::vector<std::string>();
      Free((yyvsp[(1) - (8)].c));
    ;}
    break;

  case 97:
#line 950 "Gmsh.y"
    {
      std::vector<std::string> s;
      for(int i = 0; i < List_Nbr((yyvsp[(7) - (9)].l)); i++){
        char **c = (char**)List_Pointer((yyvsp[(7) - (9)].l), i);
        s.push_back(*c);
        Free(*c);
      }
      gmsh_yystringsymbols[(yyvsp[(1) - (9)].c)] = s;
      Free((yyvsp[(1) - (9)].c));
      List_Delete((yyvsp[(7) - (9)].l));
    ;}
    break;

  case 98:
#line 962 "Gmsh.y"
    {
      if(gmsh_yystringsymbols.count((yyvsp[(1) - (9)].c))){
        for(int i = 0; i < List_Nbr((yyvsp[(7) - (9)].l)); i++){
          char **c = (char**)List_Pointer((yyvsp[(7) - (9)].l), i);
          gmsh_yystringsymbols[(yyvsp[(1) - (9)].c)].push_back(*c);
          Free(*c);
        }
      }
      else
        yymsg(0, "Uninitialized variable '%s'", (yyvsp[(1) - (9)].c));
      Free((yyvsp[(1) - (9)].c));
      List_Delete((yyvsp[(7) - (9)].l));
    ;}
    break;

  case 99:
#line 979 "Gmsh.y"
    {
      std::string tmp((yyvsp[(5) - (6)].c));
      StringOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (6)].c), 0, (yyvsp[(3) - (6)].c), tmp);
      Free((yyvsp[(1) - (6)].c)); Free((yyvsp[(3) - (6)].c)); Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 100:
#line 985 "Gmsh.y"
    {
      std::string tmp((yyvsp[(8) - (9)].c));
      StringOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (9)].c), (int)(yyvsp[(3) - (9)].d), (yyvsp[(6) - (9)].c), tmp);
      Free((yyvsp[(1) - (9)].c)); Free((yyvsp[(6) - (9)].c)); Free((yyvsp[(8) - (9)].c));
    ;}
    break;

  case 101:
#line 994 "Gmsh.y"
    {
      double d = 0.;
      if(NumberOption(GMSH_GET, (yyvsp[(1) - (6)].c), 0, (yyvsp[(3) - (6)].c), d)){
	switch((yyvsp[(4) - (6)].i)){
	case 0 : d = (yyvsp[(5) - (6)].d); break;
	case 1 : d += (yyvsp[(5) - (6)].d); break;
	case 2 : d -= (yyvsp[(5) - (6)].d); break;
	case 3 : d *= (yyvsp[(5) - (6)].d); break;
	case 4 :
	  if((yyvsp[(5) - (6)].d)) d /= (yyvsp[(5) - (6)].d);
	  else yymsg(0, "Division by zero in '%s.%s /= %g'", (yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].d));
	  break;
	}
	NumberOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (6)].c), 0, (yyvsp[(3) - (6)].c), d);
      }
      Free((yyvsp[(1) - (6)].c)); Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 102:
#line 1012 "Gmsh.y"
    {
      double d = 0.;
      if(NumberOption(GMSH_GET, (yyvsp[(1) - (9)].c), (int)(yyvsp[(3) - (9)].d), (yyvsp[(6) - (9)].c), d)){
	switch((yyvsp[(7) - (9)].i)){
	case 0 : d = (yyvsp[(8) - (9)].d); break;
	case 1 : d += (yyvsp[(8) - (9)].d); break;
	case 2 : d -= (yyvsp[(8) - (9)].d); break;
	case 3 : d *= (yyvsp[(8) - (9)].d); break;
	case 4 :
	  if((yyvsp[(8) - (9)].d)) d /= (yyvsp[(8) - (9)].d);
	  else yymsg(0, "Division by zero in '%s[%d].%s /= %g'", (yyvsp[(1) - (9)].c), (int)(yyvsp[(3) - (9)].d), (yyvsp[(6) - (9)].c), (yyvsp[(8) - (9)].d));
	  break;
	}
	NumberOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (9)].c), (int)(yyvsp[(3) - (9)].d), (yyvsp[(6) - (9)].c), d);
      }
      Free((yyvsp[(1) - (9)].c)); Free((yyvsp[(6) - (9)].c));
    ;}
    break;

  case 103:
#line 1030 "Gmsh.y"
    {
      double d = 0.;
      if(NumberOption(GMSH_GET, (yyvsp[(1) - (5)].c), 0, (yyvsp[(3) - (5)].c), d)){
	d += (yyvsp[(4) - (5)].i);
	NumberOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (5)].c), 0, (yyvsp[(3) - (5)].c), d);
      }
      Free((yyvsp[(1) - (5)].c)); Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 104:
#line 1039 "Gmsh.y"
    {
      double d = 0.;
      if(NumberOption(GMSH_GET, (yyvsp[(1) - (8)].c), (int)(yyvsp[(3) - (8)].d), (yyvsp[(6) - (8)].c), d)){
	d += (yyvsp[(7) - (8)].i);
	NumberOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (8)].c), (int)(yyvsp[(3) - (8)].d), (yyvsp[(6) - (8)].c), d);
      }
      Free((yyvsp[(1) - (8)].c)); Free((yyvsp[(6) - (8)].c));
    ;}
    break;

  case 105:
#line 1051 "Gmsh.y"
    {
      ColorOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (8)].c), 0, (yyvsp[(5) - (8)].c), (yyvsp[(7) - (8)].u));
      Free((yyvsp[(1) - (8)].c)); Free((yyvsp[(5) - (8)].c));
    ;}
    break;

  case 106:
#line 1056 "Gmsh.y"
    {
      ColorOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (11)].c), (int)(yyvsp[(3) - (11)].d), (yyvsp[(8) - (11)].c), (yyvsp[(10) - (11)].u));
      Free((yyvsp[(1) - (11)].c)); Free((yyvsp[(8) - (11)].c));
    ;}
    break;

  case 107:
#line 1064 "Gmsh.y"
    {
      GmshColorTable *ct = GetColorTable(0);
      if(!ct)
	yymsg(0, "View[%d] does not exist", 0);
      else{
	ct->size = List_Nbr((yyvsp[(5) - (6)].l));
	if(ct->size > COLORTABLE_NBMAX_COLOR)
	  yymsg(0, "Too many (%d>%d) colors in View[%d].ColorTable",
		ct->size, COLORTABLE_NBMAX_COLOR, 0);
	else
	  for(int i = 0; i < ct->size; i++) List_Read((yyvsp[(5) - (6)].l), i, &ct->table[i]);
	if(ct->size == 1){
	  ct->size = 2;
	  ct->table[1] = ct->table[0];
	}
      }
      Free((yyvsp[(1) - (6)].c));
      List_Delete((yyvsp[(5) - (6)].l));
    ;}
    break;

  case 108:
#line 1084 "Gmsh.y"
    {
      GmshColorTable *ct = GetColorTable((int)(yyvsp[(3) - (9)].d));
      if(!ct)
	yymsg(0, "View[%d] does not exist", (int)(yyvsp[(3) - (9)].d));
      else{
	ct->size = List_Nbr((yyvsp[(8) - (9)].l));
	if(ct->size > COLORTABLE_NBMAX_COLOR)
	  yymsg(0, "Too many (%d>%d) colors in View[%d].ColorTable",
		   ct->size, COLORTABLE_NBMAX_COLOR, (int)(yyvsp[(3) - (9)].d));
	else
	  for(int i = 0; i < ct->size; i++) List_Read((yyvsp[(8) - (9)].l), i, &ct->table[i]);
	if(ct->size == 1){
	  ct->size = 2;
	  ct->table[1] = ct->table[0];
	}
      }
      Free((yyvsp[(1) - (9)].c));
      List_Delete((yyvsp[(8) - (9)].l));
    ;}
    break;

  case 109:
#line 1107 "Gmsh.y"
    {
#if defined(HAVE_MESH)
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(4) - (5)].l), tags);
      if(!strcmp((yyvsp[(1) - (5)].c),"Background")) {
	if(tags.size() > 1)
	  yymsg(0, "Only 1 field can be set as a background field.");
	else if(tags.size() == 0)
	  yymsg(1, "No field given (Background Field).");
	else
	  GModel::current()->getFields()->setBackgroundFieldId((int)tags[0]);
      }
      else if(!strcmp((yyvsp[(1) - (5)].c),"BoundaryLayer"))
	GModel::current()->getFields()->addBoundaryLayerFieldId(tags);
      else
	yymsg(0, "Unknown command '%s Field'", (yyvsp[(1) - (5)].c));
#endif
      Free((yyvsp[(1) - (5)].c));
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 110:
#line 1127 "Gmsh.y"
    {
#if defined(HAVE_MESH)
      if(!GModel::current()->getFields()->newField((int)(yyvsp[(3) - (7)].d), (yyvsp[(6) - (7)].c)))
	yymsg(0, "Cannot create field %i of type '%s'", (int)(yyvsp[(3) - (7)].d), (yyvsp[(6) - (7)].c));
#endif
      Free((yyvsp[(6) - (7)].c));
    ;}
    break;

  case 111:
#line 1135 "Gmsh.y"
    {
#if defined(HAVE_MESH)
      Field *field = GModel::current()->getFields()->get((int)(yyvsp[(3) - (9)].d));
      if(field){
	FieldOption *option = field->options[(yyvsp[(6) - (9)].c)];
	if(option)
	  option->numericalValue((yyvsp[(8) - (9)].d));
	else
	  yymsg(0, "Unknown option '%s' in field %i of type '%s'",
		(yyvsp[(6) - (9)].c), (int)(yyvsp[(3) - (9)].d), field->getName());
      }
      else
	yymsg(0, "No field with id %i", (int)(yyvsp[(3) - (9)].d));
#endif
      Free((yyvsp[(6) - (9)].c));
    ;}
    break;

  case 112:
#line 1152 "Gmsh.y"
    {
#if defined(HAVE_MESH)
      Field *field = GModel::current()->getFields()->get((int)(yyvsp[(3) - (9)].d));
      if(field){
	FieldOption *option = field->options[(yyvsp[(6) - (9)].c)];
	if(option)
	  option->string((yyvsp[(8) - (9)].c));
	else
	  yymsg(0, "Unknown option '%s' in field %i of type '%s'",
		(yyvsp[(6) - (9)].c), (int)(yyvsp[(3) - (9)].d), field->getName());
      }
      else
	yymsg(0, "No field with id %i", (int)(yyvsp[(3) - (9)].d));
#endif
      Free((yyvsp[(6) - (9)].c));
      Free((yyvsp[(8) - (9)].c));
    ;}
    break;

  case 113:
#line 1170 "Gmsh.y"
    {
#if defined(HAVE_MESH)
      Field *field = GModel::current()->getFields()->get((int)(yyvsp[(3) - (9)].d));
      if(field){
	FieldOption *option = field->options[(yyvsp[(6) - (9)].c)];
	if(option){
	  if(option->getType() == FIELD_OPTION_LIST) {
	    std::list<int> vl = option->list();
	    vl.clear();
	    for(int i = 0; i < List_Nbr((yyvsp[(8) - (9)].l)); i++){
	      double id;
	      List_Read((yyvsp[(8) - (9)].l), i, &id);
	      vl.push_back((int)id);
	    }
	    option->list(vl);
	  }
	  else {
	    std::list<double> vl = option->listdouble();
	    vl.clear();
	    for(int i = 0; i < List_Nbr((yyvsp[(8) - (9)].l)); i++){
	      double id;
	      List_Read((yyvsp[(8) - (9)].l), i, &id);
	      vl.push_back(id);
	    }
	    option->listdouble(vl);
	  }
	}
	else
	  yymsg(0, "Unknown option '%s' in field %i of type '%s'",
		(yyvsp[(6) - (9)].c), (int)(yyvsp[(3) - (9)].d), field->getName());
      }
      else
	yymsg(0, "No field with id %i", (int)(yyvsp[(3) - (9)].d));
#endif
      Free((yyvsp[(6) - (9)].c));
      List_Delete((yyvsp[(8) - (9)].l));
    ;}
    break;

  case 114:
#line 1208 "Gmsh.y"
    {
#if defined(HAVE_MESH)
      Field *field = GModel::current()->getFields()->get((int)(yyvsp[(3) - (7)].d));
      if(field){
        FieldCallback *callback = field->callbacks[(yyvsp[(6) - (7)].c)];
        if(callback) {
          callback->run();
        }
        else
          yymsg(0, "Unknown callback '%s' in field %i of type '%s'",
              (yyvsp[(6) - (7)].c), (int)(yyvsp[(3) - (7)].d), field->getName());
      }
      else
	yymsg(0, "No field with id %i", (int)(yyvsp[(3) - (7)].d));
#endif
      Free((yyvsp[(6) - (7)].c));
    ;}
    break;

  case 115:
#line 1229 "Gmsh.y"
    {
#if defined(HAVE_PLUGINS)
      // a number, or a list of numbers for the options that take one
      try {
        if(List_Nbr((yyvsp[(8) - (9)].l)) == 1) {
          double d;
          List_Read((yyvsp[(8) - (9)].l), 0, &d);
          PluginManager::instance()->setPluginOption((yyvsp[(3) - (9)].c), (yyvsp[(6) - (9)].c), d);
        }
        else {
          std::vector<double> v(List_Nbr((yyvsp[(8) - (9)].l)));
          for(int i = 0; i < List_Nbr((yyvsp[(8) - (9)].l)); i++) List_Read((yyvsp[(8) - (9)].l), i, &v[i]);
          PluginManager::instance()->setPluginOption((yyvsp[(3) - (9)].c), (yyvsp[(6) - (9)].c), v);
        }
      }
      catch (const std::exception &e) {
	yymsg(0, "%s", e.what());
      }
#endif
      Free((yyvsp[(3) - (9)].c)); Free((yyvsp[(6) - (9)].c)); List_Delete((yyvsp[(8) - (9)].l));
    ;}
    break;

  case 116:
#line 1251 "Gmsh.y"
    {
#if defined(HAVE_PLUGINS)
      try {
	PluginManager::instance()->setPluginOption((yyvsp[(3) - (9)].c), (yyvsp[(6) - (9)].c), (yyvsp[(8) - (9)].c));
      }
      catch (const std::exception &e) {
	yymsg(0, "%s", e.what());
      }
#endif
      Free((yyvsp[(3) - (9)].c)); Free((yyvsp[(6) - (9)].c)); Free((yyvsp[(8) - (9)].c));
    ;}
    break;

  case 120:
#line 1269 "Gmsh.y"
    {
      std::string key((yyvsp[(3) - (3)].c));
      std::vector<double> val(1, 0.);
      if(!gmsh_yysymbols.count(key)){
        gmsh_yysymbols[key].value = val;
      }
      Free((yyvsp[(3) - (3)].c));
    ;}
    break;

  case 121:
#line 1278 "Gmsh.y"
    {
      std::string key((yyvsp[(3) - (5)].c));
      std::vector<double> val(1, (yyvsp[(5) - (5)].d));
      if(!gmsh_yysymbols.count(key)){
        gmsh_yysymbols[key].value = val;
      }
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 122:
#line 1287 "Gmsh.y"
    { init_options(); ;}
    break;

  case 123:
#line 1289 "Gmsh.y"
    {
      if(List_Nbr((yyvsp[(6) - (9)].l)) != 1)
	yymsg(1, "List notation should be used to define list '%s[]'", (yyvsp[(3) - (9)].c));
      std::string key((yyvsp[(3) - (9)].c));
      std::vector<double> val;
      for(int i = 0; i < List_Nbr((yyvsp[(6) - (9)].l)); i++){
        double d;
        List_Read((yyvsp[(6) - (9)].l), i, &d);
        val.push_back(d);
      }
      if(!gmsh_yysymbols.count(key)){
        Msg::ExchangeOnelabParameter(key, val, floatOptions, charOptions);
        gmsh_yysymbols[key].value = val;
      }
      Free((yyvsp[(3) - (9)].c));
      List_Delete((yyvsp[(6) - (9)].l));
    ;}
    break;

  case 124:
#line 1307 "Gmsh.y"
    { init_options(); ;}
    break;

  case 125:
#line 1309 "Gmsh.y"
    {
      std::string key((yyvsp[(3) - (11)].c));
      std::vector<double> val;
      for(int i = 0; i < List_Nbr((yyvsp[(8) - (11)].l)); i++){
        double d;
        List_Read((yyvsp[(8) - (11)].l), i, &d);
        val.push_back(d);
      }
      if(!gmsh_yysymbols.count(key)){
        Msg::ExchangeOnelabParameter(key, val, floatOptions, charOptions);
        gmsh_yysymbols[key].value = val;
      }
      Free((yyvsp[(3) - (11)].c));
      List_Delete((yyvsp[(8) - (11)].l));
    ;}
    break;

  case 126:
#line 1325 "Gmsh.y"
    {
      std::string key((yyvsp[(3) - (5)].c)), val((yyvsp[(5) - (5)].c));
      if(!gmsh_yystringsymbols.count(key)){
        gmsh_yystringsymbols[key] = std::vector<std::string>(1, val);
      }
      Free((yyvsp[(3) - (5)].c));
      Free((yyvsp[(5) - (5)].c));
    ;}
    break;

  case 127:
#line 1334 "Gmsh.y"
    { init_options(); ;}
    break;

  case 128:
#line 1336 "Gmsh.y"
    {
      std::string key((yyvsp[(3) - (9)].c)), val((yyvsp[(6) - (9)].c));
      if(!gmsh_yystringsymbols.count(key)){
        Msg::ExchangeOnelabParameter(key, val, floatOptions, charOptions);
        gmsh_yystringsymbols[key] = std::vector<std::string>(1, val);
      }
      Free((yyvsp[(3) - (9)].c));
      Free((yyvsp[(6) - (9)].c));
    ;}
    break;

  case 130:
#line 1350 "Gmsh.y"
    {
      std::string name((yyvsp[(3) - (3)].c));
      Msg::UndefineOnelabParameter(name);
      Free((yyvsp[(3) - (3)].c));
    ;}
    break;

  case 131:
#line 1358 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(doubleXstring));
      doubleXstring v = {(yyvsp[(1) - (3)].d), (yyvsp[(3) - (3)].c)};
      List_Add((yyval.l), &v);
    ;}
    break;

  case 132:
#line 1364 "Gmsh.y"
    {
      doubleXstring v = {(yyvsp[(3) - (5)].d), (yyvsp[(5) - (5)].c)};
      List_Add((yyval.l), &v);
    ;}
    break;

  case 133:
#line 1369 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(doubleXstring));
      int n = List_Nbr((yyvsp[(1) - (5)].l));
      if(!gmsh_yystringsymbols.count((yyvsp[(3) - (5)].c))){
	yymsg(0, "Unknown string variable '%s'", (yyvsp[(3) - (5)].c));
      }
      else{
        std::vector<std::string> &s(gmsh_yystringsymbols[(yyvsp[(3) - (5)].c)]);
        int m = s.size();
        if(n == m){
          for(int i = 0; i < n; i++){
            double d;
            List_Read((yyvsp[(1) - (5)].l), i, &d);
            doubleXstring v = {d, strsave((char*)s[i].c_str())};
            List_Add((yyval.l), &v);
          }
        }
        else{
          yymsg(0, "Size mismatch in enumeration: %d != %d", n, m);
        }
      }
      List_Delete((yyvsp[(1) - (5)].l));
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 140:
#line 1412 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      for(int i = 0; i < List_Nbr((yyvsp[(2) - (2)].l)); i++){
        double v;
        List_Read((yyvsp[(2) - (2)].l), i, &v);
        floatOptions[key].push_back(v);
        if(flag_Enum && !i) { member_ValMax = (int)v; }
      }
      Free((yyvsp[(1) - (2)].c));
      List_Delete((yyvsp[(2) - (2)].l));
    ;}
    break;

  case 141:
#line 1424 "Gmsh.y"
    {
      floatOptions["Min"].push_back((yyvsp[(2) - (2)].d));
    ;}
    break;

  case 142:
#line 1428 "Gmsh.y"
    {
      floatOptions["Max"].push_back((yyvsp[(2) - (2)].d));
    ;}
    break;

  case 143:
#line 1432 "Gmsh.y"
    {
      floatOptions["Step"].push_back((yyvsp[(2) - (2)].d));
    ;}
    break;

  case 144:
#line 1436 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (1)].c));
      double v;
      if(!flag_Enum) {
        v = 1.;
        if(key == "Enum") flag_Enum = 1;
      }
      else
        v = (double)++member_ValMax;
      floatOptions[key].push_back(v);
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 145:
#line 1449 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (4)].c));
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
        doubleXstring v;
        List_Read((yyvsp[(3) - (4)].l), i, &v);
        floatOptions[key].push_back(v.d);
        charOptions[key].push_back(v.s);
      }
      Free((yyvsp[(1) - (4)].c));
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++)
        Free(((doubleXstring*)List_Pointer((yyvsp[(3) - (4)].l), i))->s);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 146:
#line 1463 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      std::string val((yyvsp[(2) - (2)].c));
      charOptions[key].push_back(val);
      Free((yyvsp[(1) - (2)].c));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 147:
#line 1471 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      for(int i = 0; i < List_Nbr((yyvsp[(2) - (2)].l)); i++){
        char *v;
        List_Read((yyvsp[(2) - (2)].l), i, &v);
        charOptions[key].push_back(v);
      }
      Free((yyvsp[(1) - (2)].c));
      List_Delete((yyvsp[(2) - (2)].l));
    ;}
    break;

  case 152:
#line 1496 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      double val = (yyvsp[(2) - (2)].d);
      floatOptions[key].push_back(val);
      Free((yyvsp[(1) - (2)].c));
    ;}
    break;

  case 153:
#line 1504 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      std::string val((yyvsp[(2) - (2)].c));
      charOptions[key].push_back(val);
      Free((yyvsp[(1) - (2)].c));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 154:
#line 1513 "Gmsh.y"
    {
      std::string key("Macro");
      std::string val((yyvsp[(2) - (2)].c));
      charOptions[key].push_back(val);
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 155:
#line 1521 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      for(int i = 0; i < List_Nbr((yyvsp[(2) - (2)].l)); i++){
        char *s;
        List_Read((yyvsp[(2) - (2)].l), i, &s);
        std::string val(s);
        Free(s);
        charOptions[key].push_back(val);
      }
      Free((yyvsp[(1) - (2)].c));
      List_Delete((yyvsp[(2) - (2)].l));
    ;}
    break;

  case 156:
#line 1535 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      for(int i = 0; i < List_Nbr((yyvsp[(2) - (2)].l)); i++){
        char *s;
        List_Read((yyvsp[(2) - (2)].l), i, &s);
        std::string val(s);
        Free(s);
        charOptions[key].push_back(val);
      }
      Free((yyvsp[(1) - (2)].c));
      List_Delete((yyvsp[(2) - (2)].l));
    ;}
    break;

  case 157:
#line 1553 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(1) - (1)].d);
    ;}
    break;

  case 158:
#line 1557 "Gmsh.y"
    {
      (yyval.i) = GModel::current()->getPhysicalNumber(dim_entity, std::string((yyvsp[(1) - (1)].c)));

      if ((yyval.i) < 0) {
        int t = GModel::current()->getGEOInternals()->getMaxPhysicalTag();
        GModel::current()->getGEOInternals()->setMaxPhysicalTag(t + 1);
        (yyval.i) = GModel::current()->setPhysicalName(std::string((yyvsp[(1) - (1)].c)), dim_entity, t + 1);
      }
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 159:
#line 1568 "Gmsh.y"
    {
      (yyval.i) = GModel::current()->setPhysicalName(std::string((yyvsp[(1) - (3)].c)), dim_entity, (yyvsp[(3) - (3)].d));
      Free((yyvsp[(1) - (3)].c));
    ;}
    break;

  case 160:
#line 1576 "Gmsh.y"
    {
      (yyval.l) = 0;
    ;}
    break;

  case 161:
#line 1580 "Gmsh.y"
    {
      // {-2, center}
      (yyval.l) = List_Create(2, 1, sizeof(double));
      double t = -2, p = (yyvsp[(4) - (5)].d);
      List_Add((yyval.l), &t);
      List_Add((yyval.l), &p);
    ;}
    break;

  case 162:
#line 1588 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(4) - (5)].l);
    ;}
    break;

  case 163:
#line 1592 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      double flag = -1;
      List_Add((yyval.l), &flag);
      for(int i = 0; i < List_Nbr((yyvsp[(4) - (5)].l)); i++)
        List_Add((yyval.l), List_Pointer((yyvsp[(4) - (5)].l), i));
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 164:
#line 1603 "Gmsh.y"
    {
      for(int i = 0; i < 4; i++) (yyval.v)[i] = 0.;
    ;}
    break;

  case 165:
#line 1607 "Gmsh.y"
    {
      for(int i = 0; i < 4; i++) (yyval.v)[i] = (yyvsp[(2) - (2)].v)[i];
    ;}
    break;

  case 166:
#line 1613 "Gmsh.y"
    {
      (yyval.d) = 0;
    ;}
    break;

  case 167:
#line 1617 "Gmsh.y"
    {
      (yyval.d) = 1;
    ;}
    break;

  case 168:
#line 1623 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      double x = CTX::instance()->geom.scalingFactor * (yyvsp[(6) - (7)].v)[0];
      double y = CTX::instance()->geom.scalingFactor * (yyvsp[(6) - (7)].v)[1];
      double z = CTX::instance()->geom.scalingFactor * (yyvsp[(6) - (7)].v)[2];
      double lc = CTX::instance()->geom.scalingFactor * (yyvsp[(6) - (7)].v)[3];
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->addVertex(num, x, y, z, lc);
      }
      else{
        if(!myGmshSurface)
          r = GModel::current()->getGEOInternals()->addVertex(num, x, y, z, lc);
        else
          r = GModel::current()->getGEOInternals()->addVertex(num, x, y,
                                                              myGmshSurface, lc);
      }
      if(!r) yymsg(0, "Could not add point");
      AddToTemporaryBoundingBox(x, y, z);
      (yyval.s).Type = MSH_POINT;
      (yyval.s).Num = num;
    ;}
    break;

  case 169:
#line 1646 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(6) - (7)].l), tags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->addLine(num, tags);
      }
      else{
        r = GModel::current()->getGEOInternals()->addLine(num, tags);
      }
      if(!r) yymsg(0, "Could not add line");
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Type = MSH_SEGM_LINE;
      (yyval.s).Num = num;
    ;}
    break;

  case 170:
#line 1662 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(6) - (7)].l), tags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->addSpline(num, tags);
      }
      else{
        r = GModel::current()->getGEOInternals()->addSpline(num, tags);
      }
      if(!r) yymsg(0, "Could not add spline");
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Type = MSH_SEGM_SPLN;
      (yyval.s).Num = num;
    ;}
    break;

  case 171:
#line 1678 "Gmsh.y"
    {
      int num = (int)(yyvsp[(4) - (10)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(7) - (10)].l), tags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        yymsg(0, "Compound spline only available with built-in geometry kernel");
      }
      else{
        r = GModel::current()->getGEOInternals()->addCompoundSpline(num, tags,
                                                                    (int)(yyvsp[(9) - (10)].d));
      }
      if(!r) yymsg(0, "Could not add compound spline");
      List_Delete((yyvsp[(7) - (10)].l));
      (yyval.s).Type = MSH_SEGM_SPLN;
      (yyval.s).Num = num;
    ;}
    break;

  case 172:
#line 1695 "Gmsh.y"
    {
      int num = (int)(yyvsp[(4) - (10)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(7) - (10)].l), tags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        yymsg(0, "Compound spline only available with built-in geometry kernel");
      }
      else{
        r = GModel::current()->getGEOInternals()->addCompoundBSpline(num, tags,
                                                                     (int)(yyvsp[(9) - (10)].d));
      }
      if(!r) yymsg(0, "Could not add compound spline");
      List_Delete((yyvsp[(7) - (10)].l));
      (yyval.s).Type = MSH_SEGM_BSPLN;
      (yyval.s).Num = num;
    ;}
    break;

  case 173:
#line 1712 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (8)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(6) - (8)].l), tags);
      std::vector<double> param; ListOfDouble2Vector((yyvsp[(6) - (8)].l), param);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        if(tags.size() == 3){
          r = GModel::current()->getOCCInternals()->addCircleArc
            (num, tags[0], tags[1], tags[2]);
        }
        else if(param.size() >= 4 && param.size() <= 6){
          double r = param[3];
          double a1 = (param.size() == 6) ? param[4] : 0.;
          double a2 = (param.size() == 6) ? param[5] :
            (param.size() == 5) ? param[4] : 2.*M_PI;
          r = GModel::current()->getOCCInternals()->addCircle
            (num, param[0], param[1], param[2], r, a1, a2);
        }
        else{
          yymsg(0, "Circle requires 3 points or 4 to 6 parameters");
        }
      }
      else{
        if(tags.size() == 3){
          r = GModel::current()->getGEOInternals()->addCircleArc
            (num, tags[0], tags[1], tags[2], (yyvsp[(7) - (8)].v)[0], (yyvsp[(7) - (8)].v)[1], (yyvsp[(7) - (8)].v)[2]);
        }
        else{
          yymsg(0, "Circle requires 3 points");
        }
      }
      if(!r) yymsg(0, "Could not add circle");
      List_Delete((yyvsp[(6) - (8)].l));
      (yyval.s).Type = MSH_SEGM_CIRC;
      (yyval.s).Num = num;
    ;}
    break;

  case 174:
#line 1749 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (8)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(6) - (8)].l), tags);
      std::vector<double> param; ListOfDouble2Vector((yyvsp[(6) - (8)].l), param);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        if(tags.size() == 3){ // keep this for backward compatibility
          r = GModel::current()->getOCCInternals()->addEllipseArc
            (num, tags[0], tags[1], tags[0], tags[2]);
        }
        else if(tags.size() == 4){
          r = GModel::current()->getOCCInternals()->addEllipseArc
            (num, tags[0], tags[1], tags[2], tags[3]);
        }
        else if(param.size() >= 5 && param.size() <= 7){
          double a1 = (param.size() == 7) ? param[5] : 0.;
          double a2 = (param.size() == 7) ? param[6] :
            (param.size() == 6) ? param[5] : 2.*M_PI;
          r = GModel::current()->getOCCInternals()->addEllipse
            (num, param[0], param[1], param[2], param[3], param[4], a1, a2);
        }
        else{
          yymsg(0, "Ellipse requires 4 points, or 5 to 7 parameters");
        }
      }
      else{
        if(tags.size() == 3){ // to match occ
          r = GModel::current()->getGEOInternals()->addEllipseArc
            (num, tags[0], tags[1], tags[0], tags[2], (yyvsp[(7) - (8)].v)[0], (yyvsp[(7) - (8)].v)[1], (yyvsp[(7) - (8)].v)[2]);
        }
        else if(tags.size() == 4){
          r = GModel::current()->getGEOInternals()->addEllipseArc
            (num, tags[0], tags[1], tags[2], tags[3], (yyvsp[(7) - (8)].v)[0], (yyvsp[(7) - (8)].v)[1], (yyvsp[(7) - (8)].v)[2]);
        }
        else{
          yymsg(0, "Ellipse requires 4 points");
        }
      }
      if(!r) yymsg(0, "Could not add ellipse");
      List_Delete((yyvsp[(6) - (8)].l));
      (yyval.s).Type = MSH_SEGM_ELLI;
      (yyval.s).Num = num;
    ;}
    break;

  case 175:
#line 1793 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(6) - (7)].l), tags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->addBSpline(num, tags);
      }
      else{
        r = GModel::current()->getGEOInternals()->addBSpline(num, tags);
      }
      if(!r) yymsg(0, "Could not add BSpline");
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Type = MSH_SEGM_BSPLN;
      (yyval.s).Num = num;
    ;}
    break;

  case 176:
#line 1809 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(6) - (7)].l), tags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->addBezier(num, tags);
      }
      else{
        r = GModel::current()->getGEOInternals()->addBezier(num, tags);
      }
      if(!r) yymsg(0, "Could not add Bezier");
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Type = MSH_SEGM_BEZIER;
      (yyval.s).Num = num;
    ;}
    break;

  case 177:
#line 1826 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (11)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(6) - (11)].l), tags);
      std::vector<double> seqknots; ListOfDouble2Vector((yyvsp[(8) - (11)].l), seqknots);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        int degree = (int)(yyvsp[(10) - (11)].d);
        std::vector<double> weights, knots;
        std::vector<int> mults;
        for(std::size_t i = 0; i < seqknots.size(); i++){
          if(!i || (i && fabs(seqknots[i] - seqknots[i - 1]) > 1e-12)){
            knots.push_back(seqknots[i]);
            mults.push_back(1);
          }
          else{
            mults.back() += 1;
          }
        }
        r = GModel::current()->getOCCInternals()->addBSpline
          (num, tags, degree, weights, knots, mults);
      }
      else{
        r = GModel::current()->getGEOInternals()->addBSpline(num, tags, seqknots);
      }
      if(!r) yymsg(0, "Could not add nurbs");
      List_Delete((yyvsp[(6) - (11)].l));
      List_Delete((yyvsp[(8) - (11)].l));
      (yyval.s).Type = MSH_SEGM_NURBS;
      (yyval.s).Num = num;
    ;}
    break;

  case 178:
#line 1857 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(6) - (7)].l), tags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->addWire(num, tags, false);
      }
      else{
        yymsg(0, "Wire only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not add wire");
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Type = MSH_SEGM_LOOP;
      (yyval.s).Num = num;
    ;}
    break;

  case 179:
#line 1873 "Gmsh.y"
    {
      int num = (int)(yyvsp[(4) - (8)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(7) - (8)].l), tags);
      bool r = true;
      // ("Loop" is not a keyword, so that it can be the name of a variable)
      if(strcmp((yyvsp[(2) - (8)].c), "Loop")){
        yymsg(0, "Unknown command 'Curve %s' ('Curve Loop' expected)", (yyvsp[(2) - (8)].c));
      }
      else if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->addCurveLoop(num, tags);
      }
      else{
        r = GModel::current()->getGEOInternals()->addCurveLoop(num, tags);
      }
      if(!r) yymsg(0, "Could not add curve loop");
      List_Delete((yyvsp[(7) - (8)].l));
      Free((yyvsp[(2) - (8)].c));
      (yyval.s).Type = MSH_SEGM_LOOP;
      (yyval.s).Num = num;
    ;}
    break;

  case 180:
#line 1894 "Gmsh.y"
    {
      int num = (int)(yyvsp[(4) - (8)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(7) - (8)].l), tags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->addPlaneSurface(num, tags);
      }
      else{
        r = GModel::current()->getGEOInternals()->addPlaneSurface(num, tags);
      }
      if(!r) yymsg(0, "Could not add plane surface");
      List_Delete((yyvsp[(7) - (8)].l));
      (yyval.s).Type = MSH_SURF_PLAN;
      (yyval.s).Num = num;
    ;}
    break;

  case 181:
#line 1910 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (8)].d);
      std::vector<int> wires; ListOfDouble2Vector((yyvsp[(6) - (8)].l), wires);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        if(wires.size() != 1){
          yymsg(0, "OpenCASCADE surface filling requires a single curve loop");
        }
        else{
          std::vector<int> constraints; ListOfDouble2Vector((yyvsp[(7) - (8)].l), constraints);
          std::vector<int> points, surfaces, continuity;
          if(constraints.size() == 2 && constraints[0] == -2){
            yymsg(1, "In Sphere is only available with the built-in kernel: "
                  "ignored");
          }
          else if(constraints.size() >= 3 && constraints[0] < 0){
            // {-1, type, ent, type, ent, ...}
            for(std::size_t i = 2; i < constraints.size(); i+=2){
              int type = constraints[i - 1];
              if(type == 0){
                points.push_back(constraints[i]);
              }
              else if(type == 1 || type == 2){
                surfaces.push_back(constraints[i]);
                continuity.push_back(type);
              }
              else
                yymsg(0, "Unknown type of constraint for surface filling");
            }
          }
          else if(constraints.size() > 0){
            // {point, point, ...}
            points = constraints;
          }
          r = GModel::current()->getOCCInternals()->addSurfaceFilling
            (num, wires[0], points, surfaces, continuity);
        }
      }
      else{
        int sphereCenter = surfaceSphereCenter((yyvsp[(7) - (8)].l));
        r = GModel::current()->getGEOInternals()->addSurfaceFilling
          (num, wires, sphereCenter);
      }
      if(!r) yymsg(0, "Could not add surface");
      List_Delete((yyvsp[(6) - (8)].l));
      List_Delete((yyvsp[(7) - (8)].l));
      (yyval.s).Type = MSH_SURF_REGL;
      (yyval.s).Num = num;
    ;}
    break;

  case 182:
#line 1960 "Gmsh.y"
    {
      yymsg(2, "'Ruled Surface' command is deprecated: use 'Surface' instead");
      int num = (int)(yyvsp[(4) - (9)].d);
      std::vector<int> wires; ListOfDouble2Vector((yyvsp[(7) - (9)].l), wires);
      int sphereCenter = surfaceSphereCenter((yyvsp[(8) - (9)].l));
      bool r = GModel::current()->getGEOInternals()->addSurfaceFilling
        (num, wires, sphereCenter);
      if(!r) yymsg(0, "Could not add surface");
      List_Delete((yyvsp[(7) - (9)].l));
      List_Delete((yyvsp[(8) - (9)].l));
      (yyval.s).Type =  MSH_SURF_REGL;
      (yyval.s).Num = num;
    ;}
    break;

  case 183:
#line 1974 "Gmsh.y"
    {
      int num = (int)(yyvsp[(4) - (8)].d);
      std::vector<int> wires; ListOfDouble2Vector((yyvsp[(7) - (8)].l), wires);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        if(wires.size() != 1) {
          yymsg(0, "OpenCASCADE BSpline filling requires a single curve loop");
        }
        else {
          r = GModel::current()->getOCCInternals()->addBSplineFilling(num, wires[0]);
        }
      }
      else{
        yymsg(0, "BSpline surface only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not add BSpline surface");
      List_Delete((yyvsp[(7) - (8)].l));
      (yyval.s).Type = MSH_SURF_REGL;
      (yyval.s).Num = num;
    ;}
    break;

  case 184:
#line 1995 "Gmsh.y"
    {
      int num = (int)(yyvsp[(4) - (8)].d);
      std::vector<int> wires; ListOfDouble2Vector((yyvsp[(7) - (8)].l), wires);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        if(wires.size() != 1) {
          yymsg(0, "OpenCASCADE BSpline filling requires a single curve loop");
        }
        else {
          r = GModel::current()->getOCCInternals()->addBezierFilling(num, wires[0]);
        }
      }
      else{
        yymsg(0, "Bezier surface only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not add Bezier surface");
      List_Delete((yyvsp[(7) - (8)].l));
      (yyval.s).Type = MSH_SURF_REGL;
      (yyval.s).Num = num;
    ;}
    break;

  case 185:
#line 2016 "Gmsh.y"
    {
      myGmshSurface = 0;
      (yyval.s).Type = 0;
      (yyval.s).Num = 0;
    ;}
    break;

  case 186:
#line 2022 "Gmsh.y"
    {
      myGmshSurface = gmshSurface::getSurface((int)(yyvsp[(3) - (4)].d));
      (yyval.s).Type = 0;
      (yyval.s).Num = 0;
    ;}
    break;

  case 187:
#line 2028 "Gmsh.y"
    {
      int num = (int)(yyvsp[(4) - (10)].d);
      myGmshSurface = gmshParametricSurface::NewParametricSurface(num, (yyvsp[(7) - (10)].c), (yyvsp[(8) - (10)].c), (yyvsp[(9) - (10)].c));
      (yyval.s).Type = 0;
      (yyval.s).Num = num;
    ;}
    break;

  case 188:
#line 2035 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(6) - (7)].l), tags);
      std::vector<double> param; ListOfDouble2Vector((yyvsp[(6) - (7)].l), param);
      (yyval.s).Type = 0;
      bool r = true;
      if(param.size() >= 4 && param.size() <= 7){
        if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
          double a1 = (param.size() >= 5) ? param[4] : -M_PI/2;
          double a2 = (param.size() >= 6) ? param[5] : M_PI/2;
          double a3 = (param.size() >= 7) ? param[6] : 2.*M_PI;
          r = GModel::current()->getOCCInternals()->addSphere
            (num, param[0], param[1], param[2], param[3], a1, a2, a3);
        }
#if defined(HAVE_DISCRETECAD)
        else if(DiscreteCAD_Internals *d = discreteFactory()){
          if(param.size() == 4)
            r = d->addSphere
              (num, param[0], param[1], param[2], param[3], -1.);
          else
            yymsg(0, "Sphere requires 4 parameters with the Discrete geometry kernel");
        }
#endif
        else{
          yymsg(0, "Sphere only available with OpenCASCADE geometry kernel");
        }
        (yyval.s).Type = MSH_VOLUME;
      }
      else if(tags.size() == 2){
        myGmshSurface = GModel::current()->getGEOInternals()->newGeometrySphere
          (num, tags[0], tags[1]);
      }
      else{
        yymsg(0, "Sphere requires 2 points or from 4 to 7 parameters");
      }
      if(!r) yymsg(0, "Could not add sphere");
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Num = num;
    ;}
    break;

  case 189:
#line 2075 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(6) - (7)].l), tags);
      if(tags.size() == 2){
        myGmshSurface = GModel::current()->getGEOInternals()->newGeometryPolarSphere
          (num, tags[0], tags[1]);
      }
      else{
        yymsg(0, "PolarSphere requires 2 points");
      }
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Type = 0;
      (yyval.s).Num = num;
    ;}
    break;

  case 190:
#line 2090 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<double> param; ListOfDouble2Vector((yyvsp[(6) - (7)].l), param);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        if(param.size() == 6){
          r = GModel::current()->getOCCInternals()->addBox
            (num, param[0], param[1], param[2], param[3], param[4], param[5]);
        }
        else{
          yymsg(0, "Box requires 6 parameters");
        }
      }
#if defined(HAVE_DISCRETECAD)
      else if(DiscreteCAD_Internals *d = discreteFactory()){
        if(param.size() == 6)
          r = d->addBox
            (num, param[0], param[1], param[2], param[3], param[4], param[5]);
        else
          yymsg(0, "Box requires 6 parameters with the Discrete geometry kernel");
      }
#endif
      else{
        yymsg(0, "Box only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not add block");
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Type = MSH_VOLUME;
      (yyval.s).Num = num;
    ;}
    break;

  case 191:
#line 2121 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<double> param; ListOfDouble2Vector((yyvsp[(6) - (7)].l), param);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        if(param.size() == 5 || param.size() == 6){
          double alpha = (param.size() == 6) ? param[5] : 2*M_PI;
          r = GModel::current()->getOCCInternals()->addTorus
            (num, param[0], param[1], param[2], param[3], param[4], alpha);
        }
        else{
          yymsg(0, "Torus requires 5 ou 6 parameters");
        }
      }
#if defined(HAVE_DISCRETECAD)
      else if(DiscreteCAD_Internals *d = discreteFactory()){
        if(param.size() == 5)
          r = d->addTorus
            (num, param[0], param[1], param[2], param[3], param[4],
             std::vector<double>(), -1.);
        else
          yymsg(0, "Torus requires 5 parameters with the Discrete geometry kernel");
      }
#endif
      else{
        yymsg(0, "Torus only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not add torus");
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Type = MSH_VOLUME;
      (yyval.s).Num = num;
    ;}
    break;

  case 192:
#line 2154 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<double> param; ListOfDouble2Vector((yyvsp[(6) - (7)].l), param);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        if(param.size() == 5 || param.size() == 6){
          double r = (param.size() == 6) ? param[5] : 0.;
          r = GModel::current()->getOCCInternals()->addRectangle
            (num, param[0], param[1], param[2], param[3], param[4], r);
        }
        else{
          yymsg(0, "Rectangle requires 5 ou 6 parameters");
        }
      }
#if defined(HAVE_DISCRETECAD)
      else if(DiscreteCAD_Internals *d = discreteFactory()){
        if(param.size() == 5)
          r = d->addRectangle
            (num, param[0], param[1], param[2], param[3], param[4]);
        else
          yymsg(0, "Rectangle requires 5 parameters with the Discrete geometry kernel");
      }
#endif
      else{
        yymsg(0, "Rectangle only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not add rectangle");
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Type = MSH_SURF_PLAN;
      (yyval.s).Num = num;
    ;}
    break;

  case 193:
#line 2186 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<double> param; ListOfDouble2Vector((yyvsp[(6) - (7)].l), param);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        if(param.size() == 4 || param.size() == 5){
          double ry = (param.size() == 5) ? param[4] : param[3];
          r = GModel::current()->getOCCInternals()->addDisk
            (num, param[0], param[1], param[2], param[3], ry);
        }
        else{
          yymsg(0, "Disk requires 4 or 5 parameters");
        }
      }
#if defined(HAVE_DISCRETECAD)
      else if(DiscreteCAD_Internals *d = discreteFactory()){
        if(param.size() == 4 || param.size() == 5)
          r = d->addDisk
            (num, param[0], param[1], param[2], param[3],
             param.size() == 5 ? param[4] : param[3], std::vector<double>(),
             std::vector<double>(), -1.);
        else
          yymsg(0, "Disk requires 4 or 5 parameters with the Discrete geometry kernel");
      }
#endif
      else{
        yymsg(0, "Disk only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not add disk");
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Type = MSH_SURF_PLAN;
      (yyval.s).Num = num;
    ;}
    break;

  case 194:
#line 2220 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<double> param; ListOfDouble2Vector((yyvsp[(6) - (7)].l), param);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        if(param.size() == 7 || param.size() == 8){
          double angle = (param.size() == 8) ? param[7] : 2*M_PI;
          r = GModel::current()->getOCCInternals()->addCylinder
            (num, param[0], param[1], param[2], param[3], param[4], param[5],
             param[6], angle);
        }
        else{
          yymsg(0, "Cylinder requires 7 or 8 parameters");
        }
      }
#if defined(HAVE_DISCRETECAD)
      else if(DiscreteCAD_Internals *d = discreteFactory()){
        if(param.size() == 7)
          r = d->addCylinder
            (num, param[0], param[1], param[2], param[3], param[4], param[5],
             param[6], -1.);
        else
          yymsg(0, "Cylinder requires 7 parameters with the Discrete geometry kernel");
      }
#endif
      else{
        yymsg(0, "Cylinder only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not add cylinder");
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Type = MSH_VOLUME;
      (yyval.s).Num = num;
    ;}
    break;

  case 195:
#line 2254 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<double> param; ListOfDouble2Vector((yyvsp[(6) - (7)].l), param);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        if(param.size() == 8 || param.size() == 9){
          double alpha = (param.size() == 9) ? param[8] : 2*M_PI;
          r = GModel::current()->getOCCInternals()->addCone
            (num, param[0], param[1], param[2], param[3], param[4], param[5],
             param[6], param[7], alpha);
        }
        else{
          yymsg(0, "Cone requires 8 or 9 parameters");
        }
      }
#if defined(HAVE_DISCRETECAD)
      else if(DiscreteCAD_Internals *d = discreteFactory()){
        if(param.size() == 8)
          r = d->addCone
            (num, param[0], param[1], param[2], param[3], param[4], param[5],
             param[6], param[7], -1.);
        else
          yymsg(0, "Cone requires 8 parameters with the Discrete geometry kernel");
      }
#endif
      else{
        yymsg(0, "Cone only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not add cone");
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Type = MSH_VOLUME;
      (yyval.s).Num = num;
    ;}
    break;

  case 196:
#line 2288 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<double> param; ListOfDouble2Vector((yyvsp[(6) - (7)].l), param);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        if(param.size() == 6 || param.size() == 7){
          double ltx = (param.size() == 7) ? param[6] : 0.;
          r = GModel::current()->getOCCInternals()->addWedge
            (num, param[0], param[1], param[2], param[3], param[4], param[5],
             ltx);
        }
        else{
          yymsg(0, "Wedge requires 7 parameters");
        }
      }
      else{
        yymsg(0, "Wedge only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not add wedge");
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Type = MSH_VOLUME;
      (yyval.s).Num = num;
    ;}
    break;

  case 197:
#line 2312 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<double> param; ListOfDouble2Vector((yyvsp[(6) - (7)].l), param);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        if(param.size() >= 2){
          int in = (int)param[0];
          double offset = param[1];
          std::vector<int> exclude;
          for(std::size_t i = 2; i < param.size(); i++)
            exclude.push_back(param[i]);
          std::vector<std::pair<int, int> > outDimTags;
          r = GModel::current()->getOCCInternals()->addThickSolid
            (num, in, exclude, offset, outDimTags);
        }
        else{
          yymsg(0, "ThickSolid requires at least 2 parameters");
        }
      }
      else{
        yymsg(0, "ThickSolid only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not add thick solid");
      List_Delete((yyvsp[(6) - (7)].l));
    ;}
    break;

  case 198:
#line 2338 "Gmsh.y"
    {
      int num = (int)(yyvsp[(4) - (9)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(7) - (9)].l), tags);
      bool r = true;
      if(strcmp((yyvsp[(2) - (9)].c), "Loop")){
        yymsg(0, "Unknown command 'Surface %s' ('Surface Loop' expected)", (yyvsp[(2) - (9)].c));
      }
      else if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->addSurfaceLoop(num, tags, (yyvsp[(8) - (9)].d));
      }
      else{
        r = GModel::current()->getGEOInternals()->addSurfaceLoop(num, tags);
      }
      if(!r) yymsg(0, "Could not add surface loop");
      List_Delete((yyvsp[(7) - (9)].l));
      Free((yyvsp[(2) - (9)].c));
      (yyval.s).Type = MSH_SURF_LOOP;
      (yyval.s).Num = num;
    ;}
    break;

  case 199:
#line 2358 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(6) - (7)].l), tags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->addVolume(num, tags);
      }
      else{
        r = GModel::current()->getGEOInternals()->addVolume(num, tags);
      }
      if(!r) yymsg(0, "Could not add volume");
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Type = MSH_VOLUME;
      (yyval.s).Num = num;
    ;}
    break;

  case 200:
#line 2374 "Gmsh.y"
    {
      int num = (int)(yyvsp[(3) - (7)].d);
      std::vector<int> wires; ListOfDouble2Vector((yyvsp[(6) - (7)].l), wires);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        std::vector<std::pair<int, int> > outDimTags;
        r = GModel::current()->getOCCInternals()->addThruSections
          (num, wires, true, false, outDimTags);
      }
      else{
        yymsg(0, "ThruSections only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not add thrusections");
      List_Delete((yyvsp[(6) - (7)].l));
      (yyval.s).Type = MSH_VOLUME;
      (yyval.s).Num = num;
    ;}
    break;

  case 201:
#line 2392 "Gmsh.y"
    {
      int num = (int)(yyvsp[(4) - (8)].d);
      std::vector<int> wires; ListOfDouble2Vector((yyvsp[(7) - (8)].l), wires);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        std::vector<std::pair<int, int> > outDimTags;
        r = GModel::current()->getOCCInternals()->addThruSections
          (num, wires, true, true, outDimTags);
      }
      else{
        yymsg(0, "ThruSections only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not add ruled thrusections");
      List_Delete((yyvsp[(7) - (8)].l));
      (yyval.s).Type = MSH_VOLUME;
      (yyval.s).Num = num;
    ;}
    break;

  case 202:
#line 2410 "Gmsh.y"
    {
      if((yyvsp[(2) - (8)].i) == 1)
        yymsg(0, "`Compound Line (...) = {...};' is deprecated: use `Compound "
              "Spline|BSpline (...) = {...} Using ...;' instead, or the compound "
              "meshing constraint `Compound Curve {...};'");
      else
        yymsg(0, "`Compound Surface (...) = {...};' is deprecated: use the "
              "compound meshing constraint `Compound Surface {...};' instead");
      (yyval.s).Type = 0;
      (yyval.s).Num = 0;
    ;}
    break;

  case 203:
#line 2423 "Gmsh.y"
    {
      if((yyvsp[(2) - (12)].i) == 1)
        yymsg(0, "`Compound Line (...) = {...};' is deprecated: use `Compound "
              "Spline|BSpline (...) = {...} Using ...;' instead, or the compound "
              "meshing constraint `Compound Curve {...};'");
      else
        yymsg(0, "`Compound Surface (...) = {...};' is deprecated: use the "
              "compound meshing constraint `Compound Surface {...};' instead");
      (yyval.s).Type = 0;
      (yyval.s).Num = 0;
    ;}
    break;

  case 204:
#line 2435 "Gmsh.y"
    {
      dim_entity = (yyvsp[(2) - (2)].i);
    ;}
    break;

  case 205:
#line 2439 "Gmsh.y"
    {
      int num = (int)(yyvsp[(5) - (9)].i);
      int op = (yyvsp[(7) - (9)].i);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(8) - (9)].l), tags);
      bool r = GModel::current()->getGEOInternals()->modifyPhysicalGroup
        ((yyvsp[(2) - (9)].i), num, op, tags);
      if(!r)
        switch ((yyvsp[(2) - (9)].i)) {
        case 0: yymsg(0, "Could not modify physical point"); break;
        case 1: yymsg(0, "Could not modify physical line"); break;
        case 2: yymsg(0, "Could not modify physical surface"); break;
        case 3: yymsg(0, "Could not modify physical volume"); break;
        }
      List_Delete((yyvsp[(8) - (9)].l));
      switch ((yyvsp[(2) - (9)].i)) {
      case 0: (yyval.s).Type = MSH_PHYSICAL_POINT  ; break;
      case 1: (yyval.s).Type = MSH_PHYSICAL_LINE   ; break;
      case 2: (yyval.s).Type = MSH_PHYSICAL_SURFACE; break;
      case 3: (yyval.s).Type = MSH_PHYSICAL_VOLUME ; break;
      }
      (yyval.s).Num = num;
    ;}
    break;

  case 206:
#line 2465 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 207:
#line 2467 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 208:
#line 2469 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 209:
#line 2471 "Gmsh.y"
    { (yyval.i) = 3; ;}
    break;

  case 210:
#line 2473 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i) < 0 || (yyval.i) > 3) yymsg(0, "GeoEntity dim out of range [0,3]");
    ;}
    break;

  case 211:
#line 2481 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 212:
#line 2483 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 213:
#line 2485 "Gmsh.y"
    { (yyval.i) = 3; ;}
    break;

  case 214:
#line 2487 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i)<1 || (yyval.i)>3) yymsg(0, "GeoEntity dim out of range [1,3]");
    ;}
    break;

  case 215:
#line 2495 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 216:
#line 2497 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 217:
#line 2499 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i)<1 || (yyval.i)>2) yymsg(0, "GeoEntity dim out of range [1,2]");
    ;}
    break;

  case 218:
#line 2507 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 219:
#line 2509 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 220:
#line 2511 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 221:
#line 2513 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i) < 0 || (yyval.i) > 2) yymsg(0, "GeoEntity dim out of range [0,2]");
    ;}
    break;

  case 222:
#line 2523 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->translate
          (dimTags, (yyvsp[(2) - (5)].v)[0], (yyvsp[(2) - (5)].v)[1], (yyvsp[(2) - (5)].v)[2]);
      }
      else{
        r = GModel::current()->getGEOInternals()->translate
          (dimTags, (yyvsp[(2) - (5)].v)[0], (yyvsp[(2) - (5)].v)[1], (yyvsp[(2) - (5)].v)[2]);
      }
      if(!r) yymsg(0, "Could not translate shapes");
      (yyval.l) = (yyvsp[(4) - (5)].l);
    ;}
    break;

  case 223:
#line 2539 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(10) - (11)].l), dimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->rotate
          (dimTags, (yyvsp[(5) - (11)].v)[0], (yyvsp[(5) - (11)].v)[1], (yyvsp[(5) - (11)].v)[2], (yyvsp[(3) - (11)].v)[0], (yyvsp[(3) - (11)].v)[1], (yyvsp[(3) - (11)].v)[2], (yyvsp[(7) - (11)].d));
      }
      else{
        r = GModel::current()->getGEOInternals()->rotate
          (dimTags, (yyvsp[(5) - (11)].v)[0], (yyvsp[(5) - (11)].v)[1], (yyvsp[(5) - (11)].v)[2], (yyvsp[(3) - (11)].v)[0], (yyvsp[(3) - (11)].v)[1], (yyvsp[(3) - (11)].v)[2], (yyvsp[(7) - (11)].d));
      }
      if(!r) yymsg(0, "Could not rotate shapes");
      (yyval.l) = (yyvsp[(10) - (11)].l);
    ;}
    break;

  case 224:
#line 2555 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->symmetry
          (dimTags, (yyvsp[(2) - (5)].v)[0], (yyvsp[(2) - (5)].v)[1], (yyvsp[(2) - (5)].v)[2], (yyvsp[(2) - (5)].v)[3]);
      }
      else{
        r = GModel::current()->getGEOInternals()->symmetry
          (dimTags, (yyvsp[(2) - (5)].v)[0], (yyvsp[(2) - (5)].v)[1], (yyvsp[(2) - (5)].v)[2], (yyvsp[(2) - (5)].v)[3]);
      }
      if(!r) yymsg(0, "Could not apply symmetry transform");
      (yyval.l) = (yyvsp[(4) - (5)].l);
    ;}
    break;

  case 225:
#line 2571 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(8) - (9)].l), dimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->dilate
          (dimTags, (yyvsp[(3) - (9)].v)[0], (yyvsp[(3) - (9)].v)[1], (yyvsp[(3) - (9)].v)[2], (yyvsp[(5) - (9)].d), (yyvsp[(5) - (9)].d), (yyvsp[(5) - (9)].d));
      }
      else{
        r = GModel::current()->getGEOInternals()->dilate
          (dimTags, (yyvsp[(3) - (9)].v)[0], (yyvsp[(3) - (9)].v)[1], (yyvsp[(3) - (9)].v)[2], (yyvsp[(5) - (9)].d), (yyvsp[(5) - (9)].d), (yyvsp[(5) - (9)].d));
      }
      if(!r) yymsg(0, "Could not dilate shapes");
      (yyval.l) = (yyvsp[(8) - (9)].l);
    ;}
    break;

  case 226:
#line 2587 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(8) - (9)].l), dimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->dilate
          (dimTags, (yyvsp[(3) - (9)].v)[0], (yyvsp[(3) - (9)].v)[1], (yyvsp[(3) - (9)].v)[2], (yyvsp[(5) - (9)].v)[0], (yyvsp[(5) - (9)].v)[1], (yyvsp[(5) - (9)].v)[2]);
      }
      else{
        r = GModel::current()->getGEOInternals()->dilate
          (dimTags, (yyvsp[(3) - (9)].v)[0], (yyvsp[(3) - (9)].v)[1], (yyvsp[(3) - (9)].v)[2], (yyvsp[(5) - (9)].v)[0], (yyvsp[(5) - (9)].v)[1], (yyvsp[(5) - (9)].v)[2]);
      }
      if(!r) yymsg(0, "Could not dilate shapes");
      (yyval.l) = (yyvsp[(8) - (9)].l);
    ;}
    break;

  case 227:
#line 2603 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(6) - (7)].l), dimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        std::vector<double> mat;
        ListOfDouble2Vector((yyvsp[(3) - (7)].l), mat);
        r = GModel::current()->getOCCInternals()->affine(dimTags, mat);
      }
      else{
        yymsg(0, "Affine transform only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not transform shapes");
      List_Delete((yyvsp[(3) - (7)].l));
      (yyval.l) = (yyvsp[(6) - (7)].l);
    ;}
    break;

  case 228:
#line 2620 "Gmsh.y"
    {
      std::vector<double> xyz; ListOfDouble2Vector((yyvsp[(3) - (7)].l), xyz);
      std::vector<std::pair<int, int> > dimTags, outDimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(6) - (7)].l), dimTags);
      (yyval.l) = (yyvsp[(6) - (7)].l);
      List_Reset((yyval.l));
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        if(xyz.size() == 3) {
          std::vector<double> dist, coord;
          r = GModel::current()->getOCCInternals()->getClosestEntities
            (xyz[0], xyz[1], xyz[2], dimTags, outDimTags, dist, coord,
             (int)dimTags.size());
        }
        else {
          yymsg(0, "Closest first argument should contain 3 coordinates");
        }
      }
      else{
        yymsg(0, "Closest entity only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Closest entity search failed");
      else VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
      List_Delete((yyvsp[(3) - (7)].l));
    ;}
    break;

  case 229:
#line 2646 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > inDimTags, outDimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (4)].l), inDimTags);
      (yyval.l) = (yyvsp[(3) - (4)].l);
      List_Reset((yyval.l));
      std::string action((yyvsp[(1) - (4)].c));
      bool r = true;
      if(action == "Duplicata"){
        if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
          r = GModel::current()->getOCCInternals()->copy(inDimTags, outDimTags);
        }
        else{
          r = GModel::current()->getGEOInternals()->copy(inDimTags, outDimTags);
        }
      }
      else if(action == "Boundary" || action == "CombinedBoundary" ||
              action == "OrientedBoundary" || action == "OrientedCombinedBoundary" ||
              action == "PointsOf"){
        // boundary operations are performed directly on GModel, which enables
        // to compute the boundary of hybrid CAD models; this also automatically
        // binds all boundary entities for OCC models
        syncCAD();
        bool combined = (action == "CombinedBoundary" ||
                         action == "OrientedCombinedBoundary");
        bool oriented = (action == "OrientedBoundary" ||
                         action == "OrientedCombinedBoundary");
        bool recursive = action == "PointsOf";
        r = GModel::current()->getBoundaryTags
          (inDimTags, outDimTags, combined, oriented, recursive);
      }
      else{
        yymsg(0, "Unknown action on multiple shapes '%s'", (yyvsp[(1) - (4)].c));
      }
      if(!r) yymsg(0, "Could not apply operation on shapes");
      VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
      Free((yyvsp[(1) - (4)].c));
    ;}
    break;

  case 230:
#line 2684 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        yymsg(0, "Intersect line not available with OpenCASCADE geometry kernel");
      }
      else{
        std::vector<int> in, out; ListOfDouble2Vector((yyvsp[(4) - (9)].l), in);
        r = GModel::current()->getGEOInternals()->intersectCurvesWithSurface
          (in, (int)(yyvsp[(8) - (9)].d), out);
        for(std::size_t i = 0; i < out.size(); i++){
          Shape s;
          s.Type = MSH_POINT;
          s.Num = out[i];
          List_Add((yyval.l), &s);
        }
      }
      if(!r) yymsg(0, "Could not intersect line");
      List_Delete((yyvsp[(4) - (9)].l));
    ;}
    break;

  case 231:
#line 2705 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        yymsg(0, "Split Curve not available with OpenCASCADE geometry kernel");
      }
      else{
        std::vector<int> vertices, curves; ListOfDouble2Vector((yyvsp[(8) - (10)].l), vertices);
        r = GModel::current()->getGEOInternals()->splitCurve
          ((int)(yyvsp[(4) - (10)].d), vertices, curves);
        for(std::size_t i = 0; i < curves.size(); i++){
          Shape s;
          s.Type = MSH_SEGM_LINE;
          s.Num = curves[i];
          List_Add((yyval.l), &s);
        }
      }
      if(!r) yymsg(0, "Could not split curve");
      List_Delete((yyvsp[(8) - (10)].l));
    ;}
    break;

  case 232:
#line 2726 "Gmsh.y"
    {
      yymsg(2, "'Split Curve(c) {...}' is deprecated: "
            "use 'Split Curve {c} Point {...}' instead");
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        yymsg(0, "Split Curve not available with OpenCASCADE geometry kernel");
      }
      else{
        std::vector<int> vertices, curves; ListOfDouble2Vector((yyvsp[(7) - (9)].l), vertices);
        r = GModel::current()->getGEOInternals()->splitCurve
          ((int)(yyvsp[(4) - (9)].d), vertices, curves);
        for(std::size_t i = 0; i < curves.size(); i++){
          Shape s;
          s.Type = MSH_SEGM_LINE;
          s.Num = curves[i];
          List_Add((yyval.l), &s);
        }
      }
      if(!r) yymsg(0, "Could not split curve");
      List_Delete((yyvsp[(7) - (9)].l));
    ;}
    break;

  case 233:
#line 2751 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 234:
#line 2752 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 235:
#line 2757 "Gmsh.y"
    {
      (yyval.l) = List_Create(3, 3, sizeof(Shape));
    ;}
    break;

  case 236:
#line 2761 "Gmsh.y"
    {
      List_Add((yyval.l), &(yyvsp[(2) - (2)].s));
    ;}
    break;

  case 237:
#line 2765 "Gmsh.y"
    {
      for(int i = 0; i < List_Nbr((yyvsp[(4) - (6)].l)); i++){
	double d;
	List_Read((yyvsp[(4) - (6)].l), i, &d);
	Shape s;
	s.Num = (int)d;
        switch ((yyvsp[(2) - (6)].i)) {
        case 0: s.Type = MSH_POINT    ; break;
        case 1: s.Type = MSH_SEGM_LINE; break;
        case 2: s.Type = MSH_SURF_PLAN; break; // we don't care about the actual type
        case 3: s.Type = MSH_VOLUME   ; break;
        }
        List_Add((yyval.l), &s);
      }
      List_Delete((yyvsp[(4) - (6)].l));
    ;}
    break;

  case 238:
#line 2782 "Gmsh.y"
    {
      List_T *tmp = List_Create(10, 10, sizeof(double));
      getElementaryTagsForPhysicalGroups((yyvsp[(3) - (7)].i), (yyvsp[(5) - (7)].l), tmp);
      for(int i = 0; i < List_Nbr(tmp); i++){
	double d;
	List_Read(tmp, i, &d);
 	Shape s;
	s.Num = (int)d;
        switch ((yyvsp[(3) - (7)].i)) {
        case 0: s.Type = MSH_POINT    ; break;
        case 1: s.Type = MSH_SEGM_LINE; break;
        case 2: s.Type = MSH_SURF_PLAN; break; // we don't care about the actual type
        case 3: s.Type = MSH_VOLUME   ; break;
        }
        List_Add((yyval.l), &s);
      }
      List_Delete(tmp);
      List_Delete((yyvsp[(5) - (7)].l));
    ;}
    break;

  case 239:
#line 2802 "Gmsh.y"
    {
      List_T *tmp = List_Create(10, 10, sizeof(double));
      getElementaryTagsForPhysicalNames((yyvsp[(3) - (7)].i), (yyvsp[(5) - (7)].l), tmp);
      for(int i = 0; i < List_Nbr(tmp); i++){
	double d;
	List_Read(tmp, i, &d);
 	Shape s;
	s.Num = (int)d;
        switch ((yyvsp[(3) - (7)].i)) {
        case 0: s.Type = MSH_POINT    ; break;
        case 1: s.Type = MSH_SEGM_LINE; break;
        case 2: s.Type = MSH_SURF_PLAN; break; // we don't care about the actual type
        case 3: s.Type = MSH_VOLUME   ; break;
        }
        List_Add((yyval.l), &s);
      }
      List_Delete(tmp);
      List_Delete((yyvsp[(5) - (7)].l));
    ;}
    break;

  case 240:
#line 2822 "Gmsh.y"
    {
      List_T *tmp = List_Create(10, 10, sizeof(double));
      getParentTags((yyvsp[(3) - (7)].i), (yyvsp[(5) - (7)].l), tmp);
      for(int i = 0; i < List_Nbr(tmp); i++){
	double d;
	List_Read(tmp, i, &d);
 	Shape s;
	s.Num = (int)d;
        switch ((yyvsp[(3) - (7)].i)) {
        case 0: s.Type = MSH_POINT    ; break;
        case 1: s.Type = MSH_SEGM_LINE; break;
        case 2: s.Type = MSH_SURF_PLAN; break; // we don't care about the actual type
        case 3: s.Type = MSH_VOLUME   ; break;
        }
        List_Add((yyval.l), &s);
      }
      List_Delete(tmp);
      List_Delete((yyvsp[(5) - (7)].l));
    ;}
    break;

  case 241:
#line 2842 "Gmsh.y"
    {
      List_T *tmp = List_Create(10, 10, sizeof(double));
      getAllElementaryTags((yyvsp[(2) - (6)].i), tmp);
      for(int i = 0; i < List_Nbr(tmp); i++){
	double d;
	List_Read(tmp, i, &d);
	Shape s;
	s.Num = (int)d;
        switch ((yyvsp[(2) - (6)].i)) {
        case 0: s.Type = MSH_POINT    ; break;
        case 1: s.Type = MSH_SEGM_LINE; break;
        case 2: s.Type = MSH_SURF_PLAN; break; // we don't care about the actual type
        case 3: s.Type = MSH_VOLUME   ; break;
        }
        List_Add((yyval.l), &s);
      }
      List_Delete(tmp);
    ;}
    break;

  case 242:
#line 2861 "Gmsh.y"
    {
      List_T *tmp = List_Create(10, 10, sizeof(double));
      List_T *tmp2 = List_Create(10, 10, sizeof(double));
      getAllPhysicalTags((yyvsp[(3) - (7)].i), tmp2);
      getElementaryTagsForPhysicalGroups((yyvsp[(3) - (7)].i), tmp2, tmp);
      for(int i = 0; i < List_Nbr(tmp); i++){
	double d;
	List_Read(tmp, i, &d);
 	Shape s;
	s.Num = (int)d;
        switch ((yyvsp[(3) - (7)].i)) {
        case 0: s.Type = MSH_POINT    ; break;
        case 1: s.Type = MSH_SEGM_LINE; break;
        case 2: s.Type = MSH_SURF_PLAN; break; // we don't care about the actual type
        case 3: s.Type = MSH_VOLUME   ; break;
        }
        List_Add((yyval.l), &s);
      }
      List_Delete(tmp);
      List_Delete(tmp2);
    ;}
    break;

  case 243:
#line 2888 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (4)].l), dimTags);
      bool changed = false;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        GModel::current()->getOCCInternals()->remove(dimTags);
        changed = GModel::current()->getOCCInternals()->getChanged();
        if(changed)
          GModel::current()->getOCCInternals()->synchronize(GModel::current());
      }
#if defined(HAVE_DISCRETECAD)
      else if(DiscreteCAD_Internals *d = discreteFactory()){
        d->remove(dimTags);
        changed = d->getChanged();
        GModel::current()->synchronizeDiscreteCADInternals();
      }
#endif
      else{
        GModel::current()->getGEOInternals()->remove(dimTags);
        changed = GModel::current()->getGEOInternals()->getChanged();
        if(changed)
          GModel::current()->getGEOInternals()->synchronize(GModel::current());
      }
      if(!changed){
        std::vector<GEntity*> removed;
        GModel::current()->remove(dimTags, removed);
        Msg::Debug("Destroying %zu entities in model", removed.size());
        for(std::size_t i = 0; i < removed.size(); i++) delete removed[i];
      }
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 244:
#line 2920 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      bool changed = false;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        GModel::current()->getOCCInternals()->remove(dimTags, true);
        changed = GModel::current()->getOCCInternals()->getChanged();
        if(changed)
          GModel::current()->getOCCInternals()->synchronize(GModel::current());
      }
#if defined(HAVE_DISCRETECAD)
      else if(DiscreteCAD_Internals *d = discreteFactory()){
        d->remove(dimTags, true);
        changed = d->getChanged();
        GModel::current()->synchronizeDiscreteCADInternals();
      }
#endif
      else{
        GModel::current()->getGEOInternals()->remove(dimTags, true);
        changed = GModel::current()->getGEOInternals()->getChanged();
        if(changed)
          GModel::current()->getGEOInternals()->synchronize(GModel::current());
      }
      if(!changed){
        std::vector<GEntity*> removed;
        GModel::current()->remove(dimTags, removed, true);
        Msg::Debug("Destroying %zu entities in model", removed.size());
        for(std::size_t i = 0; i < removed.size(); i++) delete removed[i];
      }
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 245:
#line 2952 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      if(!strcmp((yyvsp[(2) - (5)].c), "Embedded")){
        removeEmbedded(dimTags, -1);
      }
      else
	yymsg(0, "Unknown command 'Delete %s'", (yyvsp[(2) - (5)].c));
      List_Delete((yyvsp[(4) - (5)].l));
      Free((yyvsp[(2) - (5)].c));
    ;}
    break;

  case 246:
#line 2964 "Gmsh.y"
    {
#if defined(HAVE_MESH)
      GModel::current()->getFields()->deleteField((int)(yyvsp[(4) - (6)].d));
#endif
    ;}
    break;

  case 247:
#line 2970 "Gmsh.y"
    {
#if defined(HAVE_POST)
      if(!strcmp((yyvsp[(2) - (6)].c), "View")){
	int index = (int)(yyvsp[(4) - (6)].d);
	if(index >= 0 && index < (int)PView::list.size())
	  delete PView::list[index];
	else
	  yymsg(0, "Unknown view %d", index);
      }
      else
	yymsg(0, "Unknown command 'Delete %s'", (yyvsp[(2) - (6)].c));
#endif
      Free((yyvsp[(2) - (6)].c));
    ;}
    break;

  case 248:
#line 2985 "Gmsh.y"
    {
      if(!strcmp((yyvsp[(2) - (3)].c), "All")){
        ClearProject();
      }
      else if(!strcmp((yyvsp[(2) - (3)].c), "Meshes")){
	GModel::current()->deleteMesh();
      }
      else if(!strcmp((yyvsp[(2) - (3)].c), "Model")){
	GModel::current()->destroy(true); // destroy, but keep name/filename
	GModel::current()->getGEOInternals()->destroy();
      }
      else if(!strcmp((yyvsp[(2) - (3)].c), "Physicals")){
	GModel::current()->getGEOInternals()->resetPhysicalGroups();
	GModel::current()->removePhysicalGroups();
      }
      else if(!strcmp((yyvsp[(2) - (3)].c), "Variables")){
	gmsh_yysymbols.clear();
      }
      else if(!strcmp((yyvsp[(2) - (3)].c), "Options")){
        ReInitOptions(0);
        InitOptionsGUI(0);
      }
      else{
	if(gmsh_yysymbols.count((yyvsp[(2) - (3)].c)))
	  gmsh_yysymbols.erase((yyvsp[(2) - (3)].c));
	else
	  yymsg(0, "Unknown object or expression to delete '%s'", (yyvsp[(2) - (3)].c));
      }
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 249:
#line 3016 "Gmsh.y"
    {
#if defined(HAVE_POST)
      if(!strcmp((yyvsp[(2) - (4)].c), "Empty") && !strcmp((yyvsp[(3) - (4)].c), "Views")){
	for(int i = PView::list.size() - 1; i >= 0; i--)
	  if(PView::list[i]->getData()->empty()) delete PView::list[i];
      }
      else
	yymsg(0, "Unknown command 'Delete %s %s'", (yyvsp[(2) - (4)].c), (yyvsp[(3) - (4)].c));
#endif
      Free((yyvsp[(2) - (4)].c)); Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 250:
#line 3028 "Gmsh.y"
    {
      gmsh_yynamespaces.clear();
    ;}
    break;

  case 251:
#line 3037 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      setColor(dimTags, (yyvsp[(2) - (5)].u), false);
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 252:
#line 3044 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(5) - (6)].l), dimTags);
      setColor(dimTags, (yyvsp[(3) - (6)].u), true);
      List_Delete((yyvsp[(5) - (6)].l));
    ;}
    break;

  case 253:
#line 3056 "Gmsh.y"
    {
      yymsg(2, "'SetPartition' command is deprecated");
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      for(std::size_t i = 0; i < dimTags.size(); i++){
        GEntity *ge = GModel::current()->getEntityByTag
          (dimTags[i].first, dimTags[i].second);
        if(ge){
          for(std::size_t j = 0; j < ge->getNumMeshElements(); j++)
            ge->getMeshElement(j)->setPartition((int)(yyvsp[(2) - (5)].d));
        }
      }
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 254:
#line 3076 "Gmsh.y"
    {
      setVisibility(-1, 1, false);
    ;}
    break;

  case 255:
#line 3080 "Gmsh.y"
    {
      setVisibility(-1, 1, false);
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 256:
#line 3085 "Gmsh.y"
    {
      setVisibility(-1, 0, false);
    ;}
    break;

  case 257:
#line 3089 "Gmsh.y"
    {
      setVisibility(-1, 0, false);
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 258:
#line 3094 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (4)].l), dimTags);
      setVisibility(dimTags, 1, false);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 259:
#line 3101 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      setVisibility(dimTags, 1, true);
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 260:
#line 3108 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (4)].l), dimTags);
      setVisibility(dimTags, 0, false);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 261:
#line 3115 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      setVisibility(dimTags, 0, true);
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 262:
#line 3127 "Gmsh.y"
    {
      if(!strcmp((yyvsp[(1) - (3)].c), "Include")){
        std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(2) - (3)].c));
	Msg::StatusBar(true, "Reading '%s'...", tmp.c_str());
	// Warning: we explicitly ask ParseFile not to fclose() the included
        // file, in order to allow user functions definitions in these files.
        // The files will be closed in the next time OpenFile terminates. If
        // you need to include many many files and don't have functions in
        // the files, use "Merge" instead of "Include", as some OSes limit
        // the number of files a process can open simultaneously. (A better
        // solution would be to modify FunctionManager to reopen the files
        // instead of using the FILE pointer...)
	ParseFile(tmp, false, true);
	SetBoundingBox();
	Msg::StatusBar(true, "Done reading '%s'", tmp.c_str());
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "Print")){
	// make sure we have the latest data from CAD internals in GModel (fixes
	// bug where we would have no geometry in the picture if the print
	// command is in the same file as the geometry)
        syncCAD();
        std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(2) - (3)].c));
	CreateOutputFile(tmp, CTX::instance()->print.fileFormat);
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "Save")){
        syncCAD();
        std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(2) - (3)].c));
	CreateOutputFile(tmp, CTX::instance()->mesh.fileFormat);
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "Merge") || !strcmp((yyvsp[(1) - (3)].c), "MergeWithBoundingBox")){
	// sync CAD internals here, so that if we e.g. import a STEP file, we
        // have the correct entity tags and the numberings don't clash
        syncCAD();
        std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(2) - (3)].c));
        MergeFile(tmp, true);
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "NonBlockingSystemCall")){
	SystemCall((yyvsp[(2) - (3)].c));
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "System") || !strcmp((yyvsp[(1) - (3)].c), "SystemCall")){
	SystemCall((yyvsp[(2) - (3)].c), true);
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "SetName")){
	GModel::current()->setName((yyvsp[(2) - (3)].c));
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "CreateDir")){
        std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(2) - (3)].c));
	CreateSingleDir(tmp);
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "OnelabRun")){
        Msg::RunOnelabClient((yyvsp[(2) - (3)].c));
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "OptimizeMesh")){
        GModel::current()->optimizeMesh((yyvsp[(2) - (3)].c));
      }
      else{
	yymsg(0, "Unknown command '%s'", (yyvsp[(1) - (3)].c));
      }
      Free((yyvsp[(1) - (3)].c)); Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 263:
#line 3188 "Gmsh.y"
    {
      int n = List_Nbr((yyvsp[(3) - (5)].l));
      if(n == 1){
        char *s; List_Read((yyvsp[(3) - (5)].l), 0, &s);
        Msg::RunOnelabClient(s);
        Free(s);
      }
      else if(n == 2){
        char *s, *t; List_Read((yyvsp[(3) - (5)].l), 0, &s); List_Read((yyvsp[(3) - (5)].l), 1, &t);
        Msg::RunOnelabClient(s, t);
        Free(s); Free(t);
      }
      else{
        yymsg(0, "OnelabRun takes one or two arguments");
      }
      List_Delete((yyvsp[(3) - (5)].l));
    ;}
    break;

  case 264:
#line 3206 "Gmsh.y"
    {
#if defined(HAVE_POST)
      if(!strcmp((yyvsp[(2) - (7)].c), "View")){
	int index = (int)(yyvsp[(4) - (7)].d);
	if(index >= 0 && index < (int)PView::list.size()){
          if(!strcmp((yyvsp[(1) - (7)].c), "Save")){
            std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(6) - (7)].c));
            PView::list[index]->write(tmp, CTX::instance()->post.fileFormat);
          }
          else if(!strcmp((yyvsp[(1) - (7)].c), "SendToServer")){
            PView::list[index]->sendToServer((yyvsp[(6) - (7)].c));
          }
          else{
            yymsg(0, "Unknown operation '%s' on view %d", (yyvsp[(1) - (7)].c), index);
          }
	}
	else
	  yymsg(0, "Unknown view %d", index);
      }
      else
	yymsg(0, "Unknown command '%s %s'", (yyvsp[(1) - (7)].c), (yyvsp[(2) - (7)].c));
#endif
      Free((yyvsp[(1) - (7)].c)); Free((yyvsp[(2) - (7)].c)); Free((yyvsp[(6) - (7)].c));
    ;}
    break;

  case 265:
#line 3231 "Gmsh.y"
    {
#if defined(HAVE_POST) && defined(HAVE_MESH)
      if(!strcmp((yyvsp[(1) - (7)].c), "Background") && !strcmp((yyvsp[(2) - (7)].c), "Mesh") && !strcmp((yyvsp[(3) - (7)].c), "View")){
	int index = (int)(yyvsp[(5) - (7)].d);
	if(index >= 0 && index < (int)PView::list.size())
	  GModel::current()->getFields()->setBackgroundMesh(index);
	else
	  yymsg(0, "Unknown view %d", index);
      }
      else
	yymsg(0, "Unknown command '%s'", (yyvsp[(1) - (7)].c));
#endif
      Free((yyvsp[(1) - (7)].c)); Free((yyvsp[(2) - (7)].c)); Free((yyvsp[(3) - (7)].c));
    ;}
    break;

  case 266:
#line 3246 "Gmsh.y"
    {
      if(!strcmp((yyvsp[(1) - (3)].c), "Sleep")) {
	SleepInSeconds((yyvsp[(2) - (3)].d));
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "Remesh")) {
	yymsg(0, "Surface remeshing must be reinterfaced");
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "Mesh")) {
        // part of the operation reading the script, which may hold the lock
        syncCAD();
	GModel::current()->mesh((int)(yyvsp[(2) - (3)].d), true);
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "SetOrder")) {
        // (as the API: also fixes periodic meshes and renumbers)
        GModel::current()->setOrderN((yyvsp[(2) - (3)].d), CTX::instance()->mesh.secondOrderLinear,
                                     CTX::instance()->mesh.secondOrderIncomplete,
                                     CTX::instance()->mesh.meshOnlyVisible);
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "PartitionMesh")) {
        GModel::current()->partitionMesh((yyvsp[(2) - (3)].d));
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "CreateOverlaps")) {
        GModel::current()->createOverlaps((yyvsp[(2) - (3)].d));
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "SetCurrentWindow")) {
        Gui()->setCurrentWindow((int)(yyvsp[(2) - (3)].d));
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "SplitCurrentWindowHorizontal")) {
        Gui()->splitCurrentWindow('h', (yyvsp[(2) - (3)].d));
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "SplitCurrentWindowVertical")) {
        Gui()->splitCurrentWindow('v', (yyvsp[(2) - (3)].d));
      }
      else {
	yymsg(0, "Unknown command '%s'", (yyvsp[(1) - (3)].c));
      }
      Free((yyvsp[(1) - (3)].c));
    ;}
    break;

  case 267:
#line 3285 "Gmsh.y"
    {
      Gui()->splitCurrentWindow('u', 0.5);
    ;}
    break;

  case 268:
#line 3289 "Gmsh.y"
    {
#if defined(HAVE_PLUGINS)
       try {
	 PluginManager::instance()->action((yyvsp[(3) - (7)].c), (yyvsp[(6) - (7)].c), 0);
       }
       catch(...) {
	 yymsg(0, "Failed action '%s' or unknown plugin '%s'", (yyvsp[(6) - (7)].c), (yyvsp[(3) - (7)].c));
       }
#endif
       Free((yyvsp[(3) - (7)].c)); Free((yyvsp[(6) - (7)].c));
     ;}
    break;

  case 269:
#line 3301 "Gmsh.y"
    {
#if defined(HAVE_POST)
      if(!strcmp((yyvsp[(2) - (3)].c), "ElementsFromAllViews"))
	PView::combine(false, 1, CTX::instance()->post.combineRemoveOrig,
                       CTX::instance()->post.combineCopyOptions);
      else if(!strcmp((yyvsp[(2) - (3)].c), "ElementsFromVisibleViews"))
	PView::combine(false, 0, CTX::instance()->post.combineRemoveOrig,
                       CTX::instance()->post.combineCopyOptions);
      else if(!strcmp((yyvsp[(2) - (3)].c), "ElementsByViewName"))
	PView::combine(false, 2, CTX::instance()->post.combineRemoveOrig,
                       CTX::instance()->post.combineCopyOptions);
      else if(!strcmp((yyvsp[(2) - (3)].c), "TimeStepsFromAllViews"))
	PView::combine(true, 1, CTX::instance()->post.combineRemoveOrig,
                       CTX::instance()->post.combineCopyOptions);
      else if(!strcmp((yyvsp[(2) - (3)].c), "TimeStepsFromVisibleViews"))
	PView::combine(true, 0, CTX::instance()->post.combineRemoveOrig,
                       CTX::instance()->post.combineCopyOptions);
      else if(!strcmp((yyvsp[(2) - (3)].c), "TimeStepsByViewName"))
	PView::combine(true, 2, CTX::instance()->post.combineRemoveOrig,
                       CTX::instance()->post.combineCopyOptions);
      else if(!strcmp((yyvsp[(2) - (3)].c), "Views"))
	PView::combine(false, 1, CTX::instance()->post.combineRemoveOrig,
                       CTX::instance()->post.combineCopyOptions);
      else if(!strcmp((yyvsp[(2) - (3)].c), "TimeSteps"))
	PView::combine(true, 2, CTX::instance()->post.combineRemoveOrig,
                       CTX::instance()->post.combineCopyOptions);
      else
	yymsg(0, "Unknown 'Combine' command");
#endif
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 270:
#line 3333 "Gmsh.y"
    {
      Msg::Exit(0, false); // will return 0 only if no meshing error occurred
    ;}
    break;

  case 271:
#line 3337 "Gmsh.y"
    {
      Msg::Exit((int)(yyvsp[(2) - (3)].d), true); // will always return the specified value
    ;}
    break;

  case 272:
#line 3341 "Gmsh.y"
    {
      gmsh_yyerrorstate = 999; // this will be checked when yyparse returns
      YYABORT;
    ;}
    break;

  case 273:
#line 3346 "Gmsh.y"
    {
      // force sync
      if(GModel::current()->getOCCInternals())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      GModel::current()->getGEOInternals()->synchronize(GModel::current());
    ;}
    break;

  case 274:
#line 3354 "Gmsh.y"
    {
      new GModel();
      GModel::current(GModel::list.size() - 1);
    ;}
    break;

  case 275:
#line 3359 "Gmsh.y"
    {
      CTX::instance()->forcedBBox = 0;
      syncCAD();
      SetBoundingBox();
    ;}
    break;

  case 276:
#line 3365 "Gmsh.y"
    {
      CTX::instance()->forcedBBox = 1;
      SetBoundingBox((yyvsp[(3) - (15)].d), (yyvsp[(5) - (15)].d), (yyvsp[(7) - (15)].d), (yyvsp[(9) - (15)].d), (yyvsp[(11) - (15)].d), (yyvsp[(13) - (15)].d));
    ;}
    break;

  case 277:
#line 3370 "Gmsh.y"
    {
#if defined(HAVE_OPENGL)
      drawContext::global()->draw(false); // not rate limited
#endif
    ;}
    break;

  case 278:
#line 3376 "Gmsh.y"
    {
#if defined(HAVE_OPENGL)
     CTX::instance()->meshChanged();
     for(std::size_t index = 0; index < PView::list.size(); index++)
       PView::list[index]->setChanged(true);
#endif
    ;}
    break;

  case 279:
#line 3384 "Gmsh.y"
    {
      if((yyvsp[(3) - (7)].d)) {
        GModel::current()->makeDiscreteRegionsSimplyConnected();
        GModel::current()->makeDiscreteFacesSimplyConnected();
      }
      GModel::current()->createTopologyFromMesh();
      if((yyvsp[(5) - (7)].d)) {
        GModel::current()->exportDiscreteGEOInternals();
      }
    ;}
    break;

  case 280:
#line 3395 "Gmsh.y"
    {
      GModel::current()->makeDiscreteRegionsSimplyConnected();
      GModel::current()->makeDiscreteFacesSimplyConnected();
      GModel::current()->createTopologyFromMesh();
      // Warning: this clears GEO_Internals!
      GModel::current()->exportDiscreteGEOInternals();
    ;}
    break;

  case 281:
#line 3403 "Gmsh.y"
    {
      GModel::current()->classifySurfaces((yyvsp[(3) - (9)].d), (yyvsp[(5) - (9)].d), (yyvsp[(7) - (9)].d), M_PI);
    ;}
    break;

  case 282:
#line 3407 "Gmsh.y"
    {
      GModel::current()->classifySurfaces((yyvsp[(3) - (11)].d), (yyvsp[(5) - (11)].d), (yyvsp[(7) - (11)].d), (yyvsp[(9) - (11)].d));
    ;}
    break;

  case 283:
#line 3411 "Gmsh.y"
    {
      GModel::current()->createGeometryOfDiscreteEntities();
    ;}
    break;

  case 284:
#line 3415 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (4)].l), dimTags);
      GModel::current()->createGeometryOfDiscreteEntities(dimTags);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 285:
#line 3422 "Gmsh.y"
    {
      GModel::current()->renumberMeshVertices();
    ;}
    break;

  case 286:
#line 3426 "Gmsh.y"
    {
      GModel::current()->renumberMeshElements();
    ;}
    break;

  case 287:
#line 3430 "Gmsh.y"
    {
      GModel::current()->createMEdges();
    ;}
    break;

  case 288:
#line 3434 "Gmsh.y"
    {
      GModel::current()->createMFaces();
    ;}
    break;

  case 289:
#line 3438 "Gmsh.y"
    {
      syncCAD();
      GModel::current()->refineMesh(CTX::instance()->mesh.secondOrderLinear,
                                    CTX::instance()->mesh.algoSubdivide == 1,
                                    CTX::instance()->mesh.algoSubdivide == 2,
                                    CTX::instance()->mesh.algoSubdivide == 3);
    ;}
    break;

  case 290:
#line 3446 "Gmsh.y"
    {
      syncCAD();
      GModel::current()->recombineMesh();
    ;}
    break;

  case 291:
#line 3451 "Gmsh.y"
    {
      std::vector<double> affineTransform;
      ListOfDouble2Vector((yyvsp[(3) - (5)].l), affineTransform);
      if(affineTransform.size() >= 12) {
        std::vector<GEntity *> entities;
        GModel::current()->getEntities(entities);
        for(auto e : entities) {
          for(std::size_t j = 0; j < e->getNumMeshVertices(); j++) {
            MVertex *v = e->getMeshVertex(j);
            SPoint3 pt = v->point();
            pt.transform(affineTransform);
            v->setXYZ(pt);
          }
        }
      }
      else
        yymsg(0, "Affine transform matrix requires at least 12 entries");
      List_Delete((yyvsp[(3) - (5)].l));
    ;}
    break;

  case 292:
#line 3471 "Gmsh.y"
    {
      std::vector<double> affineTransform;
      ListOfDouble2Vector((yyvsp[(3) - (8)].l), affineTransform);
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(6) - (8)].l), dimTags);
      for(std::size_t i = 0; i < dimTags.size(); i++) {
        GEntity *e = GModel::current()->getEntityByTag
          (dimTags[i].first, dimTags[i].second);
        if(e){
          for(std::size_t j = 0; j < e->getNumMeshVertices(); j++) {
            MVertex *v = e->getMeshVertex(j);
            SPoint3 pt = v->point();
            pt.transform(affineTransform);
            v->setXYZ(pt);
          }
        }
      }
      List_Delete((yyvsp[(3) - (8)].l));
      List_Delete((yyvsp[(6) - (8)].l));
    ;}
    break;

  case 293:
#line 3497 "Gmsh.y"
    {
#if defined(HAVE_POPPLER)
       std::vector<int> is;
       for(int i = 0; i < List_Nbr((yyvsp[(4) - (11)].l)); i++){
	 double d;
	 List_Read((yyvsp[(4) - (11)].l), i, &d);
	 is.push_back ((int) d);
       }
       gmshPopplerWrapper::instance()->setMacroForPages(is, (yyvsp[(7) - (11)].c), (yyvsp[(9) - (11)].c) );
#endif
     ;}
    break;

  case 294:
#line 3513 "Gmsh.y"
    {
      LoopControlVariablesTab[ImbricatedLoop][0] = (yyvsp[(3) - (6)].d);
      LoopControlVariablesTab[ImbricatedLoop][1] = (yyvsp[(5) - (6)].d);
      LoopControlVariablesTab[ImbricatedLoop][2] = 1.0;
      LoopControlVariablesNameTab[ImbricatedLoop] = "";
      fgetpos(gmsh_yyin, &yyposImbricatedLoopsTab[ImbricatedLoop]);
      yylinenoImbricatedLoopsTab[ImbricatedLoop] = gmsh_yylineno;
      if((yyvsp[(3) - (6)].d) > (yyvsp[(5) - (6)].d))
	skip("For", "EndFor");
      else
	ImbricatedLoop++;
      if(ImbricatedLoop > MAX_RECUR_LOOPS - 1){
	yymsg(0, "Reached maximum number of imbricated loops");
	ImbricatedLoop = MAX_RECUR_LOOPS - 1;
      }
    ;}
    break;

  case 295:
#line 3530 "Gmsh.y"
    {
      LoopControlVariablesTab[ImbricatedLoop][0] = (yyvsp[(3) - (8)].d);
      LoopControlVariablesTab[ImbricatedLoop][1] = (yyvsp[(5) - (8)].d);
      LoopControlVariablesTab[ImbricatedLoop][2] = (yyvsp[(7) - (8)].d);
      LoopControlVariablesNameTab[ImbricatedLoop] = "";
      fgetpos(gmsh_yyin, &yyposImbricatedLoopsTab[ImbricatedLoop]);
      yylinenoImbricatedLoopsTab[ImbricatedLoop] = gmsh_yylineno;
      if(((yyvsp[(7) - (8)].d) > 0. && (yyvsp[(3) - (8)].d) > (yyvsp[(5) - (8)].d)) || ((yyvsp[(7) - (8)].d) < 0. && (yyvsp[(3) - (8)].d) < (yyvsp[(5) - (8)].d)))
	skip("For", "EndFor");
      else
	ImbricatedLoop++;
      if(ImbricatedLoop > MAX_RECUR_LOOPS - 1){
	yymsg(0, "Reached maximum number of imbricated loops");
	ImbricatedLoop = MAX_RECUR_LOOPS - 1;
      }
    ;}
    break;

  case 296:
#line 3547 "Gmsh.y"
    {
      LoopControlVariablesTab[ImbricatedLoop][0] = (yyvsp[(5) - (8)].d);
      LoopControlVariablesTab[ImbricatedLoop][1] = (yyvsp[(7) - (8)].d);
      LoopControlVariablesTab[ImbricatedLoop][2] = 1.0;
      LoopControlVariablesNameTab[ImbricatedLoop] = (yyvsp[(2) - (8)].c);
      gmsh_yysymbol &s(gmsh_yysymbols[(yyvsp[(2) - (8)].c)]);
      s.list = false;
      s.value.resize(1);
      s.value[0] = (yyvsp[(5) - (8)].d);
      fgetpos(gmsh_yyin, &yyposImbricatedLoopsTab[ImbricatedLoop]);
      yylinenoImbricatedLoopsTab[ImbricatedLoop] = gmsh_yylineno;
      if((yyvsp[(5) - (8)].d) > (yyvsp[(7) - (8)].d))
	skip("For", "EndFor");
      else
	ImbricatedLoop++;
      if(ImbricatedLoop > MAX_RECUR_LOOPS - 1){
	yymsg(0, "Reached maximum number of imbricated loops");
	ImbricatedLoop = MAX_RECUR_LOOPS - 1;
      }
      Free((yyvsp[(2) - (8)].c));
    ;}
    break;

  case 297:
#line 3569 "Gmsh.y"
    {
      LoopControlVariablesTab[ImbricatedLoop][0] = (yyvsp[(5) - (10)].d);
      LoopControlVariablesTab[ImbricatedLoop][1] = (yyvsp[(7) - (10)].d);
      LoopControlVariablesTab[ImbricatedLoop][2] = (yyvsp[(9) - (10)].d);
      LoopControlVariablesNameTab[ImbricatedLoop] = (yyvsp[(2) - (10)].c);
      gmsh_yysymbol &s(gmsh_yysymbols[(yyvsp[(2) - (10)].c)]);
      s.list = false;
      s.value.resize(1);
      s.value[0] = (yyvsp[(5) - (10)].d);
      fgetpos(gmsh_yyin, &yyposImbricatedLoopsTab[ImbricatedLoop]);
      yylinenoImbricatedLoopsTab[ImbricatedLoop] = gmsh_yylineno;
      if(((yyvsp[(9) - (10)].d) > 0. && (yyvsp[(5) - (10)].d) > (yyvsp[(7) - (10)].d)) || ((yyvsp[(9) - (10)].d) < 0. && (yyvsp[(5) - (10)].d) < (yyvsp[(7) - (10)].d)))
	skip("For", "EndFor");
      else
	ImbricatedLoop++;
      if(ImbricatedLoop > MAX_RECUR_LOOPS - 1){
	yymsg(0, "Reached maximum number of imbricated loops");
	ImbricatedLoop = MAX_RECUR_LOOPS - 1;
      }
      Free((yyvsp[(2) - (10)].c));
    ;}
    break;

  case 298:
#line 3591 "Gmsh.y"
    {
      if(ImbricatedLoop <= 0){
	yymsg(0, "Invalid For/EndFor loop");
	ImbricatedLoop = 0;
      }
      else{
	double step = LoopControlVariablesTab[ImbricatedLoop - 1][2];
        std::string name = LoopControlVariablesNameTab[ImbricatedLoop - 1];
        if(name.size()){
          if(!gmsh_yysymbols.count(name))
            yymsg(0, "Unknown loop variable '%s'", name.c_str());
          else{
            gmsh_yysymbol &s(gmsh_yysymbols[name]);
            if(!s.list && s.value.size()){
              s.value[0] += step;
              LoopControlVariablesTab[ImbricatedLoop - 1][0] = s.value[0];
            }
            else
              yymsg(0, "Bad loop variable %s", name.c_str());
          }
        }
        else{
          LoopControlVariablesTab[ImbricatedLoop - 1][0] += step;
        }
	double x0 = LoopControlVariablesTab[ImbricatedLoop - 1][0];
	double x1 = LoopControlVariablesTab[ImbricatedLoop - 1][1];
        if((step > 0. && x0 <= x1) || (step < 0. && x0 >= x1)){
	  fsetpos(gmsh_yyin, &yyposImbricatedLoopsTab[ImbricatedLoop - 1]);
	  gmsh_yylineno = yylinenoImbricatedLoopsTab[ImbricatedLoop - 1];
	}
	else
	  ImbricatedLoop--;
      }
    ;}
    break;

  case 299:
#line 3626 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->createFunction
         (std::string((yyvsp[(2) - (2)].c)), gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Redefinition of function %s", (yyvsp[(2) - (2)].c));
      skip(nullptr, "Return");
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 300:
#line 3634 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->createFunction
         (std::string((yyvsp[(2) - (2)].c)), gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Redefinition of function %s", (yyvsp[(2) - (2)].c));
      skip(nullptr, "Return");
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 301:
#line 3642 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->leaveFunction
         (&gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Error while exiting function");
    ;}
    break;

  case 302:
#line 3648 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->enterFunction
         (std::string((yyvsp[(2) - (3)].c)), &gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Unknown function '%s'", (yyvsp[(2) - (3)].c));
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 303:
#line 3655 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->enterFunction
         (std::string((yyvsp[(2) - (3)].c)), &gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Unknown function '%s'", (yyvsp[(2) - (3)].c));
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 304:
#line 3662 "Gmsh.y"
    {
      ImbricatedTest++;
      if(ImbricatedTest > MAX_RECUR_TESTS-1){
	yymsg(0, "Reached maximum number of imbricated tests");
        ImbricatedTest = MAX_RECUR_TESTS-1;
      }

      if((yyvsp[(3) - (4)].d)){
        // Current test is true
        statusImbricatedTests[ImbricatedTest] = 1;
      }
      else{
        statusImbricatedTests[ImbricatedTest] = 0;
        // Go after the next ElseIf or Else or EndIf
        int type_until2 = 0;
        skipTest("If", "EndIf", "ElseIf", 4, &type_until2);
        if(!type_until2) ImbricatedTest--; // EndIf reached
      }
    ;}
    break;

  case 305:
#line 3682 "Gmsh.y"
    {
      if(ImbricatedTest > 0){
        if(statusImbricatedTests[ImbricatedTest]){
          // Last test (If or ElseIf) was true, thus go after EndIf (out of If EndIf)
          skip("If", "EndIf");
          ImbricatedTest--;
        }
        else{
          // Previous test(s) (If and ElseIf) not yet true
          if((yyvsp[(3) - (4)].d)){
            statusImbricatedTests[ImbricatedTest] = 1;
          }
          else{
            // Current test still not true: statusImbricatedTests[ImbricatedTest] = 0;
            // Go after the next ElseIf or Else or EndIf
            int type_until2 = 0;
            skipTest("If", "EndIf", "ElseIf", 4, &type_until2);
            if(!type_until2) ImbricatedTest--;
          }
        }
      }
      else{
	yymsg(0, "Orphan ElseIf");
      }
    ;}
    break;

  case 306:
#line 3708 "Gmsh.y"
    {
      if(ImbricatedTest > 0){
        if(statusImbricatedTests[ImbricatedTest]){
          skip("If", "EndIf");
          ImbricatedTest--;
        }
      }
      else{
	yymsg(0, "Orphan Else");
      }
    ;}
    break;

  case 307:
#line 3720 "Gmsh.y"
    {
      ImbricatedTest--;
      if(ImbricatedTest < 0)
        yymsg(1, "Orphan EndIf");
    ;}
    break;

  case 308:
#line 3731 "Gmsh.y"
    {
      extr = ExtrudeParams(); // (nothing kept from a previous extrusion)
    ;}
    break;

  case 309:
#line 3735 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > inDimTags, outDimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (7)].l), inDimTags);
      ExtrudeParams *e = (yyvsp[(6) - (7)].i) ? &extr : nullptr;
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->extrude
          (inDimTags, (yyvsp[(2) - (7)].v)[0], (yyvsp[(2) - (7)].v)[1], (yyvsp[(2) - (7)].v)[2], outDimTags, e);
      }
      else{
        r = GModel::current()->getGEOInternals()->extrude
          (inDimTags, (yyvsp[(2) - (7)].v)[0], (yyvsp[(2) - (7)].v)[1], (yyvsp[(2) - (7)].v)[2], outDimTags, e);
      }
      (yyval.l) = extrudeOutput(r, (yyvsp[(4) - (7)].l), outDimTags);
    ;}
    break;

  case 310:
#line 3751 "Gmsh.y"
    {
      extr = ExtrudeParams();
    ;}
    break;

  case 311:
#line 3755 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > inDimTags, outDimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(10) - (13)].l), inDimTags);
      ExtrudeParams *e = (yyvsp[(12) - (13)].i) ? &extr : nullptr;
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->revolve
          (inDimTags, (yyvsp[(5) - (13)].v)[0], (yyvsp[(5) - (13)].v)[1], (yyvsp[(5) - (13)].v)[2], (yyvsp[(3) - (13)].v)[0], (yyvsp[(3) - (13)].v)[1], (yyvsp[(3) - (13)].v)[2], (yyvsp[(7) - (13)].d), outDimTags,
           e);
      }
      else{
        r = GModel::current()->getGEOInternals()->revolve
          (inDimTags, (yyvsp[(5) - (13)].v)[0], (yyvsp[(5) - (13)].v)[1], (yyvsp[(5) - (13)].v)[2], (yyvsp[(3) - (13)].v)[0], (yyvsp[(3) - (13)].v)[1], (yyvsp[(3) - (13)].v)[2], (yyvsp[(7) - (13)].d), outDimTags,
           e);
      }
      (yyval.l) = extrudeOutput(r, (yyvsp[(10) - (13)].l), outDimTags);
    ;}
    break;

  case 312:
#line 3773 "Gmsh.y"
    {
      extr = ExtrudeParams();
    ;}
    break;

  case 313:
#line 3777 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > inDimTags, outDimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(12) - (15)].l), inDimTags);
      ExtrudeParams *e = (yyvsp[(14) - (15)].i) ? &extr : nullptr;
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        yymsg(0, "Twisting extrude not available with OpenCASCADE geometry kernel");
      }
      else{
        r = GModel::current()->getGEOInternals()->twist
          (inDimTags, (yyvsp[(7) - (15)].v)[0], (yyvsp[(7) - (15)].v)[1], (yyvsp[(7) - (15)].v)[2], (yyvsp[(3) - (15)].v)[0], (yyvsp[(3) - (15)].v)[1], (yyvsp[(3) - (15)].v)[2], (yyvsp[(5) - (15)].v)[0], (yyvsp[(5) - (15)].v)[1], (yyvsp[(5) - (15)].v)[2],
           (yyvsp[(9) - (15)].d), outDimTags, e);
      }
      (yyval.l) = extrudeOutput(r, (yyvsp[(12) - (15)].l), outDimTags);
    ;}
    break;

  case 314:
#line 3793 "Gmsh.y"
    {
      extr = ExtrudeParams(); // (nothing kept from a previous extrusion)
    ;}
    break;

  case 315:
#line 3797 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > inDimTags, outDimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (7)].l), inDimTags);
      bool r = true;
      std::vector<int> regions, sources;
      for(auto &dt : inDimTags) {
        if(dt.first == 3) regions.push_back(dt.second);
        else if(dt.first == 2) sources.push_back(dt.second);
      }
      if((yyvsp[(7) - (7)].v)[0] == 0 && !regions.empty()){
        // volumes: mesh by extrusion those that are sweeps of one of their
        // surfaces, from the given surfaces if they can be
        syncCAD();
        std::vector<int> n, tags;
        std::vector<double> h;
        if(extr.mesh.ExtrudeMesh) {
          n = extr.mesh.NbElmLayer;
          h = extr.mesh.hLayer;
        }
        tags = GModel::current()->addAutomaticExtrusionConstraints
          (regions, sources, n, h, extr.mesh.Recombine);
        for(auto t : tags) outDimTags.push_back(std::make_pair(3, t));
      }
      else if((yyvsp[(7) - (7)].v)[0] == 1 || (yyvsp[(7) - (7)].v)[0] == 2){ // pipe or offset, with extruded meshes
        if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
          if((yyvsp[(7) - (7)].v)[0] == 1)
            r = GModel::current()->getOCCInternals()->addPipe
              (inDimTags, (int)(yyvsp[(7) - (7)].v)[1], outDimTags, "", &extr);
          else
            r = GModel::current()->getOCCInternals()->offset
              (inDimTags, (yyvsp[(7) - (7)].v)[1], outDimTags, &extr);
        }
        else{
          yymsg(0, "%s only available with OpenCASCADE geometry kernel",
                (yyvsp[(7) - (7)].v)[0] == 1 ? "Pipe" : "Offset");
        }
      }
      else if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        yymsg(0, "Boundary layer extrusion not available with OpenCASCADE geometry kernel");
      }
      else{
        r = GModel::current()->getGEOInternals()->boundaryLayer
          (inDimTags, outDimTags, &extr);
      }
      if(!r) yymsg(0, "Could not extrude shapes");
      (yyval.l) = (yyvsp[(3) - (7)].l);
      List_Reset((yyval.l));
      VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
    ;}
    break;

  case 316:
#line 3847 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > inDimTags, outDimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (9)].l), inDimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->offset(inDimTags, (yyvsp[(8) - (9)].d), outDimTags);
      }
      else{
        yymsg(0, "Offset only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not extrude shapes");
      (yyval.l) = (yyvsp[(3) - (9)].l);
      List_Reset((yyval.l));
      VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
    ;}
    break;

  case 317:
#line 3863 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > inDimTags, outDimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (9)].l), inDimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->addPipe(inDimTags, (int)(yyvsp[(8) - (9)].d), outDimTags);
      }
      else{
        yymsg(0, "Pipe only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not extrude shapes");
      (yyval.l) = (yyvsp[(3) - (9)].l);
      List_Reset((yyval.l));
      VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
    ;}
    break;

  case 318:
#line 3879 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        std::vector<int> wires; ListOfDouble2Vector((yyvsp[(2) - (2)].l), wires);
        std::vector<std::pair<int, int> > outDimTags;
        r = GModel::current()->getOCCInternals()->addThruSections
          (-1, wires, false, false, outDimTags);
        VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
      }
      else{
        yymsg(0, "ThruSections only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not add thrusections");
      List_Delete((yyvsp[(2) - (2)].l));
    ;}
    break;

  case 319:
#line 3896 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        std::vector<int> wires; ListOfDouble2Vector((yyvsp[(3) - (3)].l), wires);
        std::vector<std::pair<int, int> > outDimTags;
        r = GModel::current()->getOCCInternals()->addThruSections
          (-1, wires, false, true, outDimTags);
        VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
      }
      else{
        yymsg(0, "ThruSections only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not add ruled thrusections");
      List_Delete((yyvsp[(3) - (3)].l));
    ;}
    break;

  case 320:
#line 3914 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        std::vector<int> regions, edges;
        ListOfDouble2Vector((yyvsp[(3) - (10)].l), regions); ListOfDouble2Vector((yyvsp[(6) - (10)].l), edges);
        std::vector<double> radii;
        ListOfDouble2Vector((yyvsp[(9) - (10)].l), radii);
        std::vector<std::pair<int, int> > outDimTags;
        r = GModel::current()->getOCCInternals()->fillet
          (regions, edges, radii, outDimTags, true);
        VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
      }
#if defined(HAVE_DISCRETECAD)
      else if(DiscreteCAD_Internals *d = discreteFactory()){
        std::vector<int> regions, edges;
        ListOfDouble2Vector((yyvsp[(3) - (10)].l), regions); ListOfDouble2Vector((yyvsp[(6) - (10)].l), edges);
        std::vector<double> radii;
        ListOfDouble2Vector((yyvsp[(9) - (10)].l), radii);
        std::vector<std::pair<int, int> > outDimTags;
        r = d->fillet
          (regions, edges, radii, outDimTags, true);
        VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
      }
#endif
      else{
        yymsg(0, "Fillet only available with OpenCASCADE and Discrete geometry "
              "kernels");
      }
      if(!r) yymsg(0, "Could not fillet shapes");
      List_Delete((yyvsp[(3) - (10)].l));
      List_Delete((yyvsp[(6) - (10)].l));
      List_Delete((yyvsp[(9) - (10)].l));
    ;}
    break;

  case 321:
#line 3950 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        std::vector<int> regions, edges, surfaces;
        ListOfDouble2Vector((yyvsp[(3) - (13)].l), regions); ListOfDouble2Vector((yyvsp[(6) - (13)].l), edges);
        ListOfDouble2Vector((yyvsp[(9) - (13)].l), surfaces);
        std::vector<double> distances;
        ListOfDouble2Vector((yyvsp[(12) - (13)].l), distances);
        std::vector<std::pair<int, int> > outDimTags;
        r = GModel::current()->getOCCInternals()->chamfer
          (regions, edges, surfaces, distances, outDimTags, true);
        VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
      }
      else{
        yymsg(0, "Chamfer only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not chamfer shapes");
      List_Delete((yyvsp[(3) - (13)].l));
      List_Delete((yyvsp[(6) - (13)].l));
      List_Delete((yyvsp[(9) - (13)].l));
      List_Delete((yyvsp[(12) - (13)].l));
    ;}
    break;

  case 322:
#line 3978 "Gmsh.y"
    {
      (yyval.v)[0] = 0.; (yyval.v)[1] = 0.;
    ;}
    break;

  case 323:
#line 3982 "Gmsh.y"
    {
      (yyval.v)[0] = 1.; (yyval.v)[1] = (yyvsp[(4) - (5)].d);
    ;}
    break;

  case 324:
#line 3986 "Gmsh.y"
    {
      (yyval.v)[0] = 2.; (yyval.v)[1] = (yyvsp[(4) - (5)].d);
    ;}
    break;

  case 325:
#line 3993 "Gmsh.y"
    {
    ;}
    break;

  case 326:
#line 3996 "Gmsh.y"
    {
    ;}
    break;

  case 327:
#line 4001 "Gmsh.y"
    {
      (yyval.i) = 0;
    ;}
    break;

  case 328:
#line 4005 "Gmsh.y"
    {
      (yyval.i) = 1;
    ;}
    break;

  case 329:
#line 4012 "Gmsh.y"
    {
      // (Layers{0} disables the layers)
      if(!(int)(yyvsp[(3) - (5)].d))
        extr.mesh.ExtrudeMesh = false;
      else if(!extr.setLayers({(int)(yyvsp[(3) - (5)].d)}, {}))
        yymsg(0, "Wrong layer definition");
    ;}
    break;

  case 330:
#line 4020 "Gmsh.y"
    {
      std::vector<int> n;
      std::vector<double> h;
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (7)].l)); i++){
        double d;
        List_Read((yyvsp[(3) - (7)].l), i, &d);
        n.push_back((int)d);
      }
      for(int i = 0; i < List_Nbr((yyvsp[(5) - (7)].l)); i++){
        double d;
        List_Read((yyvsp[(5) - (7)].l), i, &d);
        h.push_back(d);
      }
      if(h.empty() || !extr.setLayers(n, h))
        yymsg(0, "Wrong layer definition");
      List_Delete((yyvsp[(3) - (7)].l));
      List_Delete((yyvsp[(5) - (7)].l));
    ;}
    break;

  case 331:
#line 4039 "Gmsh.y"
    {
      extr.mesh.ScaleLast = true;
    ;}
    break;

  case 332:
#line 4043 "Gmsh.y"
    {
      extr.mesh.Recombine = true;
    ;}
    break;

  case 333:
#line 4047 "Gmsh.y"
    {
      extr.mesh.Recombine = (yyvsp[(2) - (3)].d) ? true : false;
    ;}
    break;

  case 334:
#line 4051 "Gmsh.y"
    {
      quadTriIgnored();
    ;}
    break;

  case 335:
#line 4055 "Gmsh.y"
    {
      quadTriIgnored();
    ;}
    break;

  case 336:
#line 4059 "Gmsh.y"
    {
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(6) - (9)].l), tags);
      int num = (int)(yyvsp[(3) - (9)].d);
      GModel::current()->getGEOInternals()->addDiscreteSurface(num);
      extr.mesh.Holes[num].first = (yyvsp[(8) - (9)].d);
      extr.mesh.Holes[num].second = tags;
      List_Delete((yyvsp[(6) - (9)].l));
    ;}
    break;

  case 337:
#line 4068 "Gmsh.y"
    {
      if(!strcmp((yyvsp[(2) - (6)].c), "Index"))
        extr.mesh.BoundaryLayerIndex = (yyvsp[(4) - (6)].d);
      else if(!strcmp((yyvsp[(2) - (6)].c), "View"))
        extr.mesh.ViewIndex = (yyvsp[(4) - (6)].d);
      Free((yyvsp[(2) - (6)].c));
    ;}
    break;

  case 338:
#line 4080 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Union; ;}
    break;

  case 339:
#line 4081 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Intersection; ;}
    break;

  case 340:
#line 4082 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Difference; ;}
    break;

  case 341:
#line 4083 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Section; ;}
    break;

  case 342:
#line 4084 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Fragments; ;}
    break;

  case 343:
#line 4088 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 344:
#line 4089 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 345:
#line 4090 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 346:
#line 4091 "Gmsh.y"
    { (yyval.i) = (yyvsp[(2) - (3)].d) ? 1 : 0; ;}
    break;

  case 347:
#line 4092 "Gmsh.y"
    { (yyval.i) = (yyvsp[(3) - (4)].d) ? 2 : 0; ;}
    break;

  case 348:
#line 4097 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        std::vector<std::pair<int, int > > object, tool, out;
        std::vector<std::vector<std::pair<int, int > > > outMap;
        ListOfShapes2VectorOfPairs((yyvsp[(3) - (9)].l), object);
        ListOfShapes2VectorOfPairs((yyvsp[(7) - (9)].l), tool);
        // currently we don't distinguish between Delete and Recursive Delete:
        // we always delete recursively. Let us know if you have examples where
        // having the choice would be interesting
        r = GModel::current()->getOCCInternals()->booleanOperator
          (-1, (OCC_Internals::BooleanOperator)(yyvsp[(1) - (9)].i), object, tool, out, outMap, (yyvsp[(4) - (9)].i), (yyvsp[(8) - (9)].i));
        VectorOfPairs2ListOfShapes(out, (yyval.l));
      }
#if defined(HAVE_DISCRETECAD)
      else if(DiscreteCAD_Internals *d = discreteFactory()){
        std::vector<std::pair<int, int > > object, tool, out;
        std::vector<std::vector<std::pair<int, int > > > outMap;
        ListOfShapes2VectorOfPairs((yyvsp[(3) - (9)].l), object);
        ListOfShapes2VectorOfPairs((yyvsp[(7) - (9)].l), tool);
        if((yyvsp[(1) - (9)].i) > OCC_Internals::Difference)
          yymsg(0, "Only BooleanUnion, BooleanIntersection and BooleanDifference "
                "available with the Discrete geometry kernel");
        else
          r = d->booleanOperation
            ((yyvsp[(1) - (9)].i), object, tool, out, outMap, -1, (yyvsp[(4) - (9)].i), (yyvsp[(8) - (9)].i));
        VectorOfPairs2ListOfShapes(out, (yyval.l));
      }
#endif
      else{
        yymsg(0, "Boolean operators only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could not apply boolean operator");
      List_Delete((yyvsp[(3) - (9)].l));
      List_Delete((yyvsp[(7) - (9)].l));
    ;}
    break;

  case 349:
#line 4135 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        std::vector<std::pair<int, int> > out;
        std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(3) - (4)].c));
        GModel::current()->getOCCInternals()->importShapes(tmp, true, out);
        VectorOfPairs2ListOfShapes(out, (yyval.l));
      }
      else{
        yymsg(0, "ShapeFromFile only available with OpenCASCADE geometry kernel");
      }
      if(!r) yymsg(0, "Could import shape");
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 350:
#line 4151 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteShapeFromFile((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].d), M_PI, -1., (yyval.l));
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 351:
#line 4157 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteShapeFromFile((yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].d), (yyvsp[(7) - (8)].d), -1., (yyval.l));
      Free((yyvsp[(3) - (8)].c));
    ;}
    break;

  case 352:
#line 4163 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteShapeFromFile((yyvsp[(3) - (10)].c), (yyvsp[(5) - (10)].d), (yyvsp[(7) - (10)].d), (yyvsp[(9) - (10)].d), (yyval.l));
      Free((yyvsp[(3) - (10)].c));
    ;}
    break;

  case 353:
#line 4173 "Gmsh.y"
    {
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        std::vector<std::pair<int, int> > object, tool, out;
        std::vector<std::vector<std::pair<int, int > > > outMap;
        ListOfShapes2VectorOfPairs((yyvsp[(7) - (14)].l), object);
        ListOfShapes2VectorOfPairs((yyvsp[(11) - (14)].l), tool);
        // currently we don't distinguish between Delete and Recursive Delete:
        // we always delete recursively. Let us know if you have examples where
        // having the choice would be interesting
        r = GModel::current()->getOCCInternals()->booleanOperator
          ((int)(yyvsp[(3) - (14)].d), (OCC_Internals::BooleanOperator)(yyvsp[(1) - (14)].i), object, tool, out, outMap, (yyvsp[(8) - (14)].i), (yyvsp[(12) - (14)].i));
      }
#if defined(HAVE_DISCRETECAD)
      else if(DiscreteCAD_Internals *d = discreteFactory()){
        std::vector<std::pair<int, int> > object, tool, out;
        std::vector<std::vector<std::pair<int, int > > > outMap;
        ListOfShapes2VectorOfPairs((yyvsp[(7) - (14)].l), object);
        ListOfShapes2VectorOfPairs((yyvsp[(11) - (14)].l), tool);
        if((yyvsp[(1) - (14)].i) > OCC_Internals::Difference)
          yymsg(0, "Only BooleanUnion, BooleanIntersection and BooleanDifference "
                "available with the Discrete geometry kernel");
        else
          r = d->booleanOperation
            ((yyvsp[(1) - (14)].i), object, tool, out, outMap, (int)(yyvsp[(3) - (14)].d), (yyvsp[(8) - (14)].i), (yyvsp[(12) - (14)].i));
      }
#endif
      if(!r) yymsg(0, "Could not apply boolean operator");
      List_Delete((yyvsp[(7) - (14)].l));
      List_Delete((yyvsp[(11) - (14)].l));
    ;}
    break;

  case 354:
#line 4208 "Gmsh.y"
    {
      (yyval.v)[0] = (yyval.v)[1] = 1.;
    ;}
    break;

  case 355:
#line 4212 "Gmsh.y"
    {
      (yyval.v)[0] = transfiniteCurveType((yyvsp[(2) - (3)].c));
      if(!(yyval.v)[0]){
        yymsg(0, "Unknown transfinite mesh type '%s'", (yyvsp[(2) - (3)].c));
        (yyval.v)[0] = 1.;
      }
      (yyval.v)[1] = (yyvsp[(3) - (3)].d);
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 356:
#line 4224 "Gmsh.y"
    {
      (yyval.i) = -1; // left
    ;}
    break;

  case 357:
#line 4228 "Gmsh.y"
    {
      (yyval.i) = transfiniteSurfaceArrangement((yyvsp[(1) - (1)].c));
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 360:
#line 4240 "Gmsh.y"
    {
     (yyval.l) = List_Create(1, 1, sizeof(double));
   ;}
    break;

  case 361:
#line 4244 "Gmsh.y"
    {
     (yyval.l) = (yyvsp[(2) - (2)].l);
   ;}
    break;

  case 362:
#line 4249 "Gmsh.y"
    {
      (yyval.i) = 45;
    ;}
    break;

  case 363:
#line 4253 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(2) - (2)].d);
    ;}
    break;

  case 364:
#line 4259 "Gmsh.y"
    {
      (yyval.l) = List_Create(1, 1, sizeof(double));
    ;}
    break;

  case 365:
#line 4263 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (2)].l);
    ;}
    break;

  case 366:
#line 4270 "Gmsh.y"
    {
      // mesh sizes at vertices are stored in internal CAD data, as they can be
      // specified during vertex creation and copied around during CAD
      // operations
      List_T *tmp = (yyvsp[(2) - (5)].l);
      if(!(yyvsp[(2) - (5)].l)){
        tmp = List_Create(100, 100, sizeof(double));
        getAllElementaryTags(0, tmp);
      }
      for(int i = 0; i < List_Nbr(tmp); i++){
        double d;
        List_Read(tmp, i, &d);
        int tag = (int)d;
        if(GModel::current()->getOCCInternals())
          GModel::current()->getOCCInternals()->setMeshSize(0, tag, (yyvsp[(4) - (5)].d));
        GModel::current()->getGEOInternals()->setMeshSize(0, tag, (yyvsp[(4) - (5)].d));
        GVertex *gv = GModel::current()->getVertexByTag(tag);
        if(gv) gv->setPrescribedMeshSizeAtVertex((yyvsp[(4) - (5)].d));
      }
      List_Delete(tmp);
    ;}
    break;

  case 367:
#line 4293 "Gmsh.y"
    {
      List_T *tmp = (yyvsp[(3) - (6)].l);
      if(!(yyvsp[(3) - (6)].l)){
        tmp = List_Create(100, 100, sizeof(double));
        getAllElementaryTags(0, tmp);
      }
      for(int i = 0; i < List_Nbr(tmp); i++){
        double d;
        List_Read(tmp, i, &d);
        int tag = (int)d;
        if(GModel::current()->getOCCInternals())
          GModel::current()->getOCCInternals()->setMeshSize(0, tag, (yyvsp[(5) - (6)].d));
        GModel::current()->getGEOInternals()->setMeshSize(0, tag, (yyvsp[(5) - (6)].d));
        GVertex *gv = GModel::current()->getVertexByTag(tag);
        if(gv) gv->setPrescribedMeshSizeAtVertex((yyvsp[(5) - (6)].d));
      }
      List_Delete(tmp);
    ;}
    break;

  case 368:
#line 4312 "Gmsh.y"
    {
      // transfinite constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      syncCAD(false);
      int type = (int)(yyvsp[(6) - (7)].v)[0];
      double coef = (yyvsp[(6) - (7)].v)[1];
      transfiniteCurveLaw(type, coef);
      int npoints = ((int)(yyvsp[(5) - (7)].d) < 2) ? 2 : (int)(yyvsp[(5) - (7)].d);
      if(!(yyvsp[(3) - (7)].l)){
        GModel::current()->getGEOInternals()->setTransfiniteLine
          (0, npoints, type, coef);
        for(GModel::eiter it = GModel::current()->firstEdge();
            it != GModel::current()->lastEdge(); it++){
          (*it)->meshAttributes.method = MESH_TRANSFINITE;
          (*it)->meshAttributes.nbPointsTransfinite = npoints;
          (*it)->meshAttributes.typeTransfinite = type;
          (*it)->meshAttributes.coeffTransfinite = coef;
        }
      }
      else{
        for(int i = 0; i < List_Nbr((yyvsp[(3) - (7)].l)); i++){
          double d;
          List_Read((yyvsp[(3) - (7)].l), i, &d);
          int j = (int)fabs(d);
          bool found = false;
          for(int sig = -1; sig <= 1; sig += 2){
            if(GModel::current()->getGEOInternals()->setTransfiniteLine
               (sig * j, npoints, type * gmsh_sign(d), coef))
              found = true;
            GEdge *ge = GModel::current()->getEdgeByTag(sig * j);
            if(ge){
              found = true;
              ge->meshAttributes.method = MESH_TRANSFINITE;
              ge->meshAttributes.nbPointsTransfinite = npoints;
              ge->meshAttributes.typeTransfinite = type * gmsh_sign(d);
              ge->meshAttributes.coeffTransfinite = coef;
            }
          }
          if(!found) yymsg(1, "Unknown curve %d", j);
        }
        List_Delete((yyvsp[(3) - (7)].l));
      }
    ;}
    break;

  case 369:
#line 4356 "Gmsh.y"
    {
      // transfinite constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      syncCAD(false);
      std::vector<int> corners; ListOfDouble2Vector((yyvsp[(4) - (6)].l), corners);
      if(!(yyvsp[(3) - (6)].l)){
        GModel::current()->getGEOInternals()->setTransfiniteSurface(0, (yyvsp[(5) - (6)].i), corners);
        for(GModel::fiter it = GModel::current()->firstFace();
            it != GModel::current()->lastFace(); it++){
          (*it)->meshAttributes.method = MESH_TRANSFINITE;
          (*it)->meshAttributes.transfiniteArrangement = (yyvsp[(5) - (6)].i);
        }
      }
      else{
        for(int i = 0; i < List_Nbr((yyvsp[(3) - (6)].l)); i++){
          double d;
          List_Read((yyvsp[(3) - (6)].l), i, &d);
          int tag = (int)d;
          bool found = GModel::current()->getGEOInternals()->setTransfiniteSurface
            (tag, (yyvsp[(5) - (6)].i), corners);
          GFace *gf = GModel::current()->getFaceByTag(tag);
          if(!gf && !found) yymsg(1, "Unknown surface %d", tag);
          if(gf){
            gf->meshAttributes.method = MESH_TRANSFINITE;
            gf->meshAttributes.transfiniteArrangement = (yyvsp[(5) - (6)].i);
            gf->meshAttributes.corners.clear();
            if(corners.empty() || corners.size() == 3 || corners.size() == 4){
              for(std::size_t j = 0; j < corners.size(); j++){
                GVertex *gv = GModel::current()->getVertexByTag(corners[j]);
                if(gv)
                  gf->meshAttributes.corners.push_back(gv);
                else
                  yymsg(0, "Unknown model point with tag %d", corners[j]);
              }
            }
            else{
              yymsg(0, "Transfinite surface requires 3 or 4 corners vertices");
            }
          }
        }
        List_Delete((yyvsp[(3) - (6)].l));
      }
      List_Delete((yyvsp[(4) - (6)].l));
    ;}
    break;

  case 370:
#line 4401 "Gmsh.y"
    {
      // transfinite constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      syncCAD(false);
      std::vector<int> corners; ListOfDouble2Vector((yyvsp[(4) - (5)].l), corners);
      if(!(yyvsp[(3) - (5)].l)){
        GModel::current()->getGEOInternals()->setTransfiniteVolume(0, corners);
        for(GModel::riter it = GModel::current()->firstRegion();
            it != GModel::current()->lastRegion(); it++){
          (*it)->meshAttributes.method = MESH_TRANSFINITE;
        }
      }
      else{
        for(int i = 0; i < List_Nbr((yyvsp[(3) - (5)].l)); i++){
          double d;
          List_Read((yyvsp[(3) - (5)].l), i, &d);
          int tag = (int)d;
          bool found = GModel::current()->getGEOInternals()->setTransfiniteVolume
            (tag, corners);
          GRegion *gr = GModel::current()->getRegionByTag(tag);
          if(!gr && !found) yymsg(1, "Unknown volume %d", tag);
          if(gr){
            gr->meshAttributes.method = MESH_TRANSFINITE;
            gr->meshAttributes.corners.clear();
            if(corners.empty() || corners.size() == 6 || corners.size() == 8){
              for(std::size_t i = 0; i < corners.size(); i++){
                GVertex *gv = GModel::current()->getVertexByTag(corners[i]);
                if(gv)
                  gr->meshAttributes.corners.push_back(gv);
                else
                  yymsg(0, "Unknown model point with tag %d", corners[i]);
              }
            }
          }
        }
        List_Delete((yyvsp[(3) - (5)].l));
      }
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 371:
#line 4441 "Gmsh.y"
    {
      // automatic constraints on the 4-sided surfaces of the entities (of the
      // whole model if none) and on the 6-sided volumes, with the corner angle
      // and the recombination given after the braces
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (6)].l), dimTags);
      double angle = 2.35, recombine = 1.;
      if(List_Nbr((yyvsp[(5) - (6)].l)) > 0) List_Read((yyvsp[(5) - (6)].l), 0, &angle);
      if(List_Nbr((yyvsp[(5) - (6)].l)) > 1) List_Read((yyvsp[(5) - (6)].l), 1, &recombine);
      syncCAD();
#if defined(HAVE_MESH)
      MeshSetTransfiniteAutomatic(GModel::current(), dimTags, angle,
                                  recombine != 0.);
#else
      yymsg(0, "Automatic transfinite constraints require the mesh module");
#endif
      List_Delete((yyvsp[(3) - (6)].l));
      List_Delete((yyvsp[(5) - (6)].l));
    ;}
    break;

  case 372:
#line 4461 "Gmsh.y"
    {
      quadTriIgnored();
      if((yyvsp[(2) - (3)].l)) List_Delete((yyvsp[(2) - (3)].l));
    ;}
    break;

  case 373:
#line 4466 "Gmsh.y"
    {
      int dim = (int)(yyvsp[(2) - (8)].i);
      int tag = (int)(yyvsp[(4) - (8)].d);
      int new_tag = (int)(yyvsp[(6) - (8)].d);
      GModel::current()->changeEntityTag(dim, tag, new_tag);
    ;}
    break;

  case 374:
#line 4473 "Gmsh.y"
    {
      int dim = (int)(yyvsp[(2) - (6)].i);
      int tag = (int)(yyvsp[(4) - (6)].d);
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        GModel::current()->getOCCInternals()->setMaxTag(dim, tag);
      }
      else {
        GModel::current()->getGEOInternals()->setMaxTag(dim, tag);
      }
    ;}
    break;

  case 375:
#line 4484 "Gmsh.y"
    {
      // mesh algorithm constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      syncCAD(false);
      for(int i = 0; i < List_Nbr((yyvsp[(4) - (8)].l)); i++){
        double d;
        List_Read((yyvsp[(4) - (8)].l), i, &d);
        int tag = (int)d;
        GModel::current()->getGEOInternals()->setMeshAlgorithm(2, tag, (int)(yyvsp[(7) - (8)].d));
        GFace *gf = GModel::current()->getFaceByTag(tag);
        if(gf) gf->setMeshingAlgo((int)(yyvsp[(7) - (8)].d));
      }
      List_Delete((yyvsp[(4) - (8)].l));
    ;}
    break;

  case 376:
#line 4499 "Gmsh.y"
    {
      // mesh size from boundary onstraints are stored in GEO internals in
      // addition to GModel, as they can be copied around during GEO operations
      syncCAD(false);
      for(int i = 0; i < List_Nbr((yyvsp[(4) - (8)].l)); i++){
        double d;
        List_Read((yyvsp[(4) - (8)].l), i, &d);
        int tag = (int)d;
        GModel::current()->getGEOInternals()->setMeshSizeFromBoundary(2, tag, (int)(yyvsp[(7) - (8)].d));
        GFace *gf = GModel::current()->getFaceByTag(tag);
        if(gf) gf->setMeshSizeFromBoundary((int)(yyvsp[(7) - (8)].d));
      }
      List_Delete((yyvsp[(4) - (8)].l));
    ;}
    break;

  case 377:
#line 4514 "Gmsh.y"
    {
      // recombine constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      syncCAD(false);
      if(!(yyvsp[(3) - (5)].l)){
        GModel::current()->getGEOInternals()->setRecombine(2, 0, (yyvsp[(4) - (5)].i));
        for(GModel::fiter it = GModel::current()->firstFace();
            it != GModel::current()->lastFace(); it++){
          (*it)->meshAttributes.recombine = 1;
          (*it)->meshAttributes.recombineAngle = (yyvsp[(4) - (5)].i);
        }
      }
      else{
        for(int i = 0; i < List_Nbr((yyvsp[(3) - (5)].l)); i++){
          double d;
          List_Read((yyvsp[(3) - (5)].l), i, &d);
          int tag = (int)d;
          GModel::current()->getGEOInternals()->setRecombine(2, tag, (yyvsp[(4) - (5)].i));
          GFace *gf = GModel::current()->getFaceByTag(tag);
          if(gf){
            gf->meshAttributes.recombine = 1;
            gf->meshAttributes.recombineAngle = (yyvsp[(4) - (5)].i);
          }
        }
        List_Delete((yyvsp[(3) - (5)].l));
      }
    ;}
    break;

  case 378:
#line 4542 "Gmsh.y"
    {
      // recombine constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      syncCAD(false);
      if(!(yyvsp[(3) - (4)].l)){
        GModel::current()->getGEOInternals()->setRecombine(3, 0, 0.);
        for(GModel::riter it = GModel::current()->firstRegion();
            it != GModel::current()->lastRegion(); it++){
          (*it)->meshAttributes.recombine3D = 1;
        }
      }
      else{
        for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
          double d;
          List_Read((yyvsp[(3) - (4)].l), i, &d);
          int tag = (int)d;
          GModel::current()->getGEOInternals()->setRecombine(3, tag, 0.);
          GRegion *gr = GModel::current()->getRegionByTag(tag);
          if(gr) gr->meshAttributes.recombine3D = 1;
        }
        List_Delete((yyvsp[(3) - (4)].l));
      }
    ;}
    break;

  case 379:
#line 4566 "Gmsh.y"
    {
      // smoothing constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      syncCAD(false);
      if(!(yyvsp[(3) - (6)].l)){
        GModel::current()->getGEOInternals()->setSmoothing(0, (int)(yyvsp[(5) - (6)].d));
        for(GModel::fiter it = GModel::current()->firstFace();
            it != GModel::current()->lastFace(); it++){
          (*it)->meshAttributes.transfiniteSmoothing = (int)(yyvsp[(5) - (6)].d);
        }
      }
      else{
        for(int i = 0; i < List_Nbr((yyvsp[(3) - (6)].l)); i++){
          double d;
          List_Read((yyvsp[(3) - (6)].l), i, &d);
          int tag = (int)d;
          GModel::current()->getGEOInternals()->setSmoothing(tag, (int)(yyvsp[(5) - (6)].d));
          GFace *gf = GModel::current()->getFaceByTag(tag);
          if(gf) gf->meshAttributes.transfiniteSmoothing = (int)(yyvsp[(5) - (6)].d);
        }
        List_Delete((yyvsp[(3) - (6)].l));
      }
    ;}
    break;

  case 380:
#line 4591 "Gmsh.y"
    {
      if(List_Nbr((yyvsp[(4) - (11)].l)) != List_Nbr((yyvsp[(8) - (11)].l))){
        yymsg(0, "Wrong number of curves in periodicity constraint (%d -> %d)",
              List_Nbr((yyvsp[(8) - (11)].l)), List_Nbr((yyvsp[(4) - (11)].l)));
      }
      else{
        std::vector<double> transfo;
        if(List_Nbr((yyvsp[(10) - (11)].l)) != 0) {
          if(List_Nbr((yyvsp[(10) - (11)].l)) < 12){
            yymsg(0, "Affine transformation requires at least 12 entries "
                  "(%d provided)", List_Nbr((yyvsp[(10) - (11)].l)));
          }
          else {
            transfo.resize(List_Nbr((yyvsp[(10) - (11)].l)));
            for(int i = 0; i < List_Nbr((yyvsp[(10) - (11)].l)); i++)
              List_Read((yyvsp[(10) - (11)].l), i, &transfo[i]);
          }
        }
        for(int i = 0; i < List_Nbr((yyvsp[(4) - (11)].l)); i++){
          double d_master, d_slave;
          List_Read((yyvsp[(8) - (11)].l), i, &d_master);
          List_Read((yyvsp[(4) - (11)].l), i, &d_slave);
          int j_master = (int)d_master;
          int j_slave  = (int)d_slave;
          addPeriodicEdge(j_slave, j_master, transfo);
        }
      }
      List_Delete((yyvsp[(4) - (11)].l));
      List_Delete((yyvsp[(8) - (11)].l));
    ;}
    break;

  case 381:
#line 4623 "Gmsh.y"
    {
      if(List_Nbr((yyvsp[(4) - (11)].l)) != List_Nbr((yyvsp[(8) - (11)].l))){
        yymsg(0, "Wrong number surfaces in periodicity constraint (%d -> %d)",
              List_Nbr((yyvsp[(8) - (11)].l)), List_Nbr((yyvsp[(4) - (11)].l)));
      }
      else{
        if(List_Nbr((yyvsp[(10) - (11)].l)) < 12){
          // FIXME full automatic case here if List_Nbr($10) == 0)
          yymsg(0, "Affine transformation requires at least 12 entries "
                "(%d provided)", List_Nbr((yyvsp[(10) - (11)].l)));
        }
        else {
          std::vector<double> transfo(16,0);
          for(int i = 0; i < List_Nbr((yyvsp[(10) - (11)].l)); i++)
            List_Read((yyvsp[(10) - (11)].l), i, &transfo[i]);
          for(int i = 0; i < List_Nbr((yyvsp[(4) - (11)].l)); i++){
            double d_master, d_slave;
            List_Read((yyvsp[(8) - (11)].l), i, &d_master);
            List_Read((yyvsp[(4) - (11)].l), i, &d_slave);
            addPeriodicFace(d_slave, d_master, transfo);
          }
        }
      }
      List_Delete((yyvsp[(4) - (11)].l));
      List_Delete((yyvsp[(8) - (11)].l));
    ;}
    break;

  case 382:
#line 4651 "Gmsh.y"
    {
      if(List_Nbr((yyvsp[(4) - (18)].l)) != List_Nbr((yyvsp[(8) - (18)].l))){
        yymsg(0, "Wrong number of curves in periodicity constraint (%d -> %d)",
              List_Nbr((yyvsp[(8) - (18)].l)), List_Nbr((yyvsp[(4) - (18)].l)));
      }
      else{
        SPoint3 axis((yyvsp[(12) - (18)].v)[0], (yyvsp[(12) - (18)].v)[1], (yyvsp[(12) - (18)].v)[2]);
        SPoint3 origin((yyvsp[(14) - (18)].v)[0], (yyvsp[(14) - (18)].v)[1], (yyvsp[(14) - (18)].v)[2]);
        double  angle((yyvsp[(16) - (18)].d));
        SPoint3 translation(0, 0, 0);

        std::vector<double> transfo;
        computeAffineTransformation(origin, axis, angle, translation, transfo);

        for(int i = 0; i < List_Nbr((yyvsp[(4) - (18)].l)); i++){
          double d_master, d_slave;
          List_Read((yyvsp[(8) - (18)].l), i, &d_master);
          List_Read((yyvsp[(4) - (18)].l), i, &d_slave);
          addPeriodicEdge(d_slave,d_master,transfo);
        }
      }
      List_Delete((yyvsp[(4) - (18)].l));
      List_Delete((yyvsp[(8) - (18)].l));
    ;}
    break;

  case 383:
#line 4677 "Gmsh.y"
    {
      if(List_Nbr((yyvsp[(4) - (18)].l)) != List_Nbr((yyvsp[(8) - (18)].l))){
        yymsg(0, "Wrong number of surfaces in periodicity constraint (%d -> %d)",
              List_Nbr((yyvsp[(8) - (18)].l)), List_Nbr((yyvsp[(4) - (18)].l)));
      }
      else{
        SPoint3 origin((yyvsp[(14) - (18)].v)[0], (yyvsp[(14) - (18)].v)[1], (yyvsp[(14) - (18)].v)[2]);
        SPoint3 axis((yyvsp[(12) - (18)].v)[0], (yyvsp[(12) - (18)].v)[1], (yyvsp[(12) - (18)].v)[2]);
        double  angle((yyvsp[(16) - (18)].d));
        SPoint3 translation(0, 0, 0);

        std::vector<double> transfo;
        computeAffineTransformation(origin, axis, angle, translation, transfo);

        for(int i = 0; i < List_Nbr((yyvsp[(4) - (18)].l)); i++){
          double d_master, d_slave;
          List_Read((yyvsp[(8) - (18)].l), i, &d_master);
          List_Read((yyvsp[(4) - (18)].l), i, &d_slave);
          addPeriodicFace(d_slave, d_master, transfo);
        }
      }
      List_Delete((yyvsp[(4) - (18)].l));
      List_Delete((yyvsp[(8) - (18)].l));
    ;}
    break;

  case 384:
#line 4703 "Gmsh.y"
    {
      if(List_Nbr((yyvsp[(4) - (12)].l)) != List_Nbr((yyvsp[(8) - (12)].l))){
        yymsg(0, "Wrong number of curves in periodicity constraint (%d -> %d)",
              List_Nbr((yyvsp[(8) - (12)].l)), List_Nbr((yyvsp[(4) - (12)].l)));
      }
      else{
        SPoint3 origin(0, 0, 0);
        SPoint3 axis(0, 0, 0);
        double  angle(0);
        SPoint3 translation((yyvsp[(11) - (12)].v)[0], (yyvsp[(11) - (12)].v)[1], (yyvsp[(11) - (12)].v)[2]);

        std::vector<double> transfo;
        computeAffineTransformation(origin, axis, angle, translation, transfo);

        for(int i = 0; i < List_Nbr((yyvsp[(4) - (12)].l)); i++){
          double d_master, d_slave;
          List_Read((yyvsp[(8) - (12)].l), i, &d_master);
          List_Read((yyvsp[(4) - (12)].l), i, &d_slave);
          addPeriodicEdge(d_slave,d_master,transfo);
        }
      }
      List_Delete((yyvsp[(4) - (12)].l));
      List_Delete((yyvsp[(8) - (12)].l));
    ;}
    break;

  case 385:
#line 4729 "Gmsh.y"
    {
      if(List_Nbr((yyvsp[(4) - (12)].l)) != List_Nbr((yyvsp[(8) - (12)].l))){
        yymsg(0, "Wrong number of surfaces in periodicity constraint (%d -> %d)",
              List_Nbr((yyvsp[(8) - (12)].l)), List_Nbr((yyvsp[(4) - (12)].l)));
      }
      else{
        SPoint3 origin(0, 0, 0);
        SPoint3 axis(0, 0, 0);
        double  angle(0);
        SPoint3 translation((yyvsp[(11) - (12)].v)[0], (yyvsp[(11) - (12)].v)[1], (yyvsp[(11) - (12)].v)[2]);

        std::vector<double> transfo;
        computeAffineTransformation(origin, axis, angle, translation, transfo);

        for(int i = 0; i < List_Nbr((yyvsp[(4) - (12)].l)); i++){
          double d_master, d_slave;
          List_Read((yyvsp[(8) - (12)].l), i, &d_master);
          List_Read((yyvsp[(4) - (12)].l), i, &d_slave);
          addPeriodicFace(d_slave, d_master, transfo);
        }
      }
      List_Delete((yyvsp[(4) - (12)].l));
      List_Delete((yyvsp[(8) - (12)].l));
    ;}
    break;

  case 386:
#line 4755 "Gmsh.y"
    {
      if(List_Nbr((yyvsp[(5) - (12)].l)) != List_Nbr((yyvsp[(10) - (12)].l))){
        yymsg(0, "Wrong number of surface curves in periodicity constraint (%d -> %d)",
              List_Nbr((yyvsp[(10) - (12)].l)), List_Nbr((yyvsp[(5) - (12)].l)));
      }
      else{
        int j_master = (int)(yyvsp[(8) - (12)].d);
        int j_slave = (int)(yyvsp[(3) - (12)].d);
        std::map<int,int> edgeCounterParts;
        for(int i = 0; i < List_Nbr((yyvsp[(5) - (12)].l)); i++){
          double ds,dm;
          List_Read((yyvsp[(5) - (12)].l),i,&ds);
          List_Read((yyvsp[(10) - (12)].l),i,&dm);
          edgeCounterParts[(int) ds] = (int) dm;
        }
        addPeriodicFace(j_slave, j_master, edgeCounterParts);
      }
      List_Delete((yyvsp[(5) - (12)].l));
      List_Delete((yyvsp[(10) - (12)].l));
    ;}
    break;

  case 387:
#line 4776 "Gmsh.y"
    {
      if(((yyvsp[(6) - (10)].i) == 2 || (yyvsp[(6) - (10)].i) == 3) && (yyvsp[(1) - (10)].i) < (yyvsp[(6) - (10)].i)) {
        std::vector<int> tags; ListOfDouble2Vector((yyvsp[(3) - (10)].l), tags);
        addEmbedded((yyvsp[(1) - (10)].i), tags, (yyvsp[(6) - (10)].i), (int)(yyvsp[(8) - (10)].d));
      }
      else {
        yymsg(0, "Entity of dimension %d cannot be embedded in entity of dimension %d",
              (yyvsp[(1) - (10)].i), (yyvsp[(6) - (10)].i));
      }
      List_Delete((yyvsp[(3) - (10)].l));
    ;}
    break;

  case 388:
#line 4788 "Gmsh.y"
    {
      // reverse mesh constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      syncCAD(false);
      if(!(yyvsp[(3) - (4)].l)){
        GModel::current()->getGEOInternals()->setReverseMesh((yyvsp[(2) - (4)].i), 0);
        switch ((yyvsp[(2) - (4)].i)) {
        case 1:
          for(GModel::eiter it = GModel::current()->firstEdge();
              it != GModel::current()->lastEdge(); it++){
            (*it)->meshAttributes.reverseMesh = 1;
          }
          break;
        case 2:
          for(GModel::fiter it = GModel::current()->firstFace();
              it != GModel::current()->lastFace(); it++){
            (*it)->meshAttributes.reverseMesh = 1;
          }
          break;
        }
      }
      else{
        for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
          double d;
          List_Read((yyvsp[(3) - (4)].l), i, &d);
          int num = (int)d;
          GModel::current()->getGEOInternals()->setReverseMesh((yyvsp[(2) - (4)].i), num);
          switch ((yyvsp[(2) - (4)].i)) {
          case 1:
            {
              GEdge *ge = GModel::current()->getEdgeByTag(num);
              if(ge) ge->meshAttributes.reverseMesh = 1;
            }
            break;
          case 2:
            {
              GFace *gf = GModel::current()->getFaceByTag(num);
              if(gf) gf->meshAttributes.reverseMesh = 1;
            }
            break;
          }
        }
        List_Delete((yyvsp[(3) - (4)].l));
      }
    ;}
    break;

  case 389:
#line 4834 "Gmsh.y"
    {
      syncCAD();
      if(!(yyvsp[(3) - (4)].l)){
        switch ((yyvsp[(2) - (4)].i)) {
        case 0:
          for(GModel::viter it = GModel::current()->firstVertex();
              it != GModel::current()->lastVertex(); it++)
            (*it)->relocateMeshVertices();
          break;
        case 1:
          for(GModel::eiter it = GModel::current()->firstEdge();
              it != GModel::current()->lastEdge(); it++)
            (*it)->relocateMeshVertices();
          break;
        case 2:
          for(GModel::fiter it = GModel::current()->firstFace();
              it != GModel::current()->lastFace(); it++)
            (*it)->relocateMeshVertices();
          break;
        }
      }
      else{
        for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
          double d;
          List_Read((yyvsp[(3) - (4)].l), i, &d);
          switch ((yyvsp[(2) - (4)].i)) {
          case 0:
            {
              GVertex *gv = GModel::current()->getVertexByTag((int)d);
              if(gv) gv->relocateMeshVertices();
            }
            break;
          case 1:
            {
              GEdge *ge = GModel::current()->getEdgeByTag((int)d);
              if(ge) ge->relocateMeshVertices();
            }
            break;
          case 2:
            {
              GFace *gf = GModel::current()->getFaceByTag((int)d);
              if(gf) gf->relocateMeshVertices();
            }
            break;
          }
        }
        List_Delete((yyvsp[(3) - (4)].l));
      }
    ;}
    break;

  case 390:
#line 4884 "Gmsh.y"
    {
      syncCAD();
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
        double d;
        List_Read((yyvsp[(3) - (4)].l), i, &d);
        GRegion *gr = GModel::current()->getRegionByTag((int)d);
        if(gr) gr->setOutwardOrientationMeshConstraint();
      }
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 391:
#line 4895 "Gmsh.y"
    {
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
	double dnum;
	List_Read((yyvsp[(3) - (4)].l), i, &dnum);
	int num = (int)dnum;
        GModel::current()->getGEOInternals()->setDegenerated(1, num);
        GEdge *ge = GModel::current()->getEdgeByTag(num);
        if(ge) ge->setTooSmall(true);
      }
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 392:
#line 4907 "Gmsh.y"
    {
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(3) - (4)].l), tags);
      GModel::current()->getGEOInternals()->setCompoundMesh((yyvsp[(2) - (4)].i), tags);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 393:
#line 4913 "Gmsh.y"
    {
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(3) - (6)].l), tags);
      tags.push_back(- (int) (yyvsp[(5) - (6)].d));
      GModel::current()->getGEOInternals()->setCompoundMesh((yyvsp[(2) - (6)].i), tags);
      List_Delete((yyvsp[(3) - (6)].l));
    ;}
    break;

  case 394:
#line 4925 "Gmsh.y"
    {
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals())
        GModel::current()->getOCCInternals()->removeAllDuplicates();
      else
        GModel::current()->getGEOInternals()->removeAllDuplicates();
    ;}
    break;

  case 395:
#line 4932 "Gmsh.y"
    {
      if(!strcmp((yyvsp[(2) - (3)].c), "Geometry")){
        if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals())
          GModel::current()->getOCCInternals()->removeAllDuplicates();
        else
          GModel::current()->getGEOInternals()->removeAllDuplicates();
      }
      else if(!strcmp((yyvsp[(2) - (3)].c), "Mesh")){
        GModel::current()->removeDuplicateMeshVertices(CTX::instance()->geom.tolerance);
      }
      else
        yymsg(0, "Unknown coherence command");
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 396:
#line 4947 "Gmsh.y"
    {
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(4) - (6)].l), tags);
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals())
        GModel::current()->getOCCInternals()->mergeVertices(tags);
      else
        GModel::current()->getGEOInternals()->mergeVertices(tags);
      List_Delete((yyvsp[(4) - (6)].l));
    ;}
    break;

  case 397:
#line 4956 "Gmsh.y"
    {
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()) {
        std::vector<std::pair<int, int> > in, out;
        GModel::current()->getOCCInternals()->healShapes
          (in, out, CTX::instance()->geom.tolerance,
           CTX::instance()->geom.occFixDegenerated,
           CTX::instance()->geom.occFixSmallEdges,
           CTX::instance()->geom.occFixSmallFaces,
           CTX::instance()->geom.occSewFaces,
           CTX::instance()->geom.occMakeSolids,
           CTX::instance()->geom.occFixTolerances);
      }
      else {
        yymsg(0, "HealShapes only available with OpenCASCADE geometry kernel");
      }
    ;}
    break;

  case 398:
#line 4977 "Gmsh.y"
    { (yyval.c) = (char*)"Homology"; ;}
    break;

  case 399:
#line 4978 "Gmsh.y"
    { (yyval.c) = (char*)"Cohomology"; ;}
    break;

  case 400:
#line 4979 "Gmsh.y"
    { (yyval.c) = (char*)"Betti"; ;}
    break;

  case 401:
#line 4984 "Gmsh.y"
    {
      std::vector<int> domain, subdomain, dim;
      for(int i = 0; i < 4; i++) dim.push_back(i);
      GModel::current()->addHomologyRequest((yyvsp[(1) - (2)].c), domain, subdomain, dim);
    ;}
    break;

  case 402:
#line 4990 "Gmsh.y"
    {
      std::vector<int> domain, subdomain, dim;
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (5)].l)); i++){
        double d;
        List_Read((yyvsp[(3) - (5)].l), i, &d);
        domain.push_back((int)d);
      }
      for(int i = 0; i < 4; i++) dim.push_back(i);
      GModel::current()->addHomologyRequest((yyvsp[(1) - (5)].c), domain, subdomain, dim);
      List_Delete((yyvsp[(3) - (5)].l));
    ;}
    break;

  case 403:
#line 5002 "Gmsh.y"
    {
      std::vector<int> domain, subdomain, dim;
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (7)].l)); i++){
        double d;
        List_Read((yyvsp[(3) - (7)].l), i, &d);
        domain.push_back((int)d);
      }
      for(int i = 0; i < List_Nbr((yyvsp[(5) - (7)].l)); i++){
        double d;
        List_Read((yyvsp[(5) - (7)].l), i, &d);
        subdomain.push_back((int)d);
      }
      for(int i = 0; i < 4; i++) dim.push_back(i);
      GModel::current()->addHomologyRequest((yyvsp[(1) - (7)].c), domain, subdomain, dim);
      List_Delete((yyvsp[(3) - (7)].l));
      List_Delete((yyvsp[(5) - (7)].l));
    ;}
    break;

  case 404:
#line 5020 "Gmsh.y"
    {
      std::vector<int> domain, subdomain, dim;
      for(int i = 0; i < List_Nbr((yyvsp[(6) - (10)].l)); i++){
        double d;
        List_Read((yyvsp[(6) - (10)].l), i, &d);
        domain.push_back((int)d);
      }
      for(int i = 0; i < List_Nbr((yyvsp[(8) - (10)].l)); i++){
        double d;
        List_Read((yyvsp[(8) - (10)].l), i, &d);
        subdomain.push_back((int)d);
      }
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (10)].l)); i++){
        double d;
        List_Read((yyvsp[(3) - (10)].l), i, &d);
        dim.push_back((int)d);
      }
      GModel::current()->addHomologyRequest((yyvsp[(1) - (10)].c), domain, subdomain, dim);
      List_Delete((yyvsp[(6) - (10)].l));
      List_Delete((yyvsp[(8) - (10)].l));
      List_Delete((yyvsp[(3) - (10)].l));
    ;}
    break;

  case 405:
#line 5047 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (1)].d);           ;}
    break;

  case 406:
#line 5048 "Gmsh.y"
    { (yyval.d) = (yyvsp[(2) - (3)].d);           ;}
    break;

  case 407:
#line 5049 "Gmsh.y"
    { (yyval.d) = -(yyvsp[(2) - (2)].d);          ;}
    break;

  case 408:
#line 5050 "Gmsh.y"
    { (yyval.d) = (yyvsp[(2) - (2)].d);           ;}
    break;

  case 409:
#line 5051 "Gmsh.y"
    { (yyval.d) = !(yyvsp[(2) - (2)].d);          ;}
    break;

  case 410:
#line 5052 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) - (yyvsp[(3) - (3)].d);      ;}
    break;

  case 411:
#line 5053 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) + (yyvsp[(3) - (3)].d);      ;}
    break;

  case 412:
#line 5054 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) * (yyvsp[(3) - (3)].d);      ;}
    break;

  case 413:
#line 5056 "Gmsh.y"
    {
      if(!(yyvsp[(3) - (3)].d))
	yymsg(0, "Division by zero in '%g / %g'", (yyvsp[(1) - (3)].d), (yyvsp[(3) - (3)].d));
      else
	(yyval.d) = (yyvsp[(1) - (3)].d) / (yyvsp[(3) - (3)].d);
    ;}
    break;

  case 414:
#line 5062 "Gmsh.y"
    { (yyval.d) = (int)(yyvsp[(1) - (3)].d) | (int)(yyvsp[(3) - (3)].d); ;}
    break;

  case 415:
#line 5063 "Gmsh.y"
    { (yyval.d) = (int)(yyvsp[(1) - (3)].d) & (int)(yyvsp[(3) - (3)].d); ;}
    break;

  case 416:
#line 5064 "Gmsh.y"
    { (yyval.d) = (int)(yyvsp[(1) - (3)].d) % (int)(yyvsp[(3) - (3)].d); ;}
    break;

  case 417:
#line 5065 "Gmsh.y"
    { (yyval.d) = pow((yyvsp[(1) - (3)].d), (yyvsp[(3) - (3)].d));  ;}
    break;

  case 418:
#line 5066 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) < (yyvsp[(3) - (3)].d);      ;}
    break;

  case 419:
#line 5067 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) > (yyvsp[(3) - (3)].d);      ;}
    break;

  case 420:
#line 5068 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) <= (yyvsp[(3) - (3)].d);     ;}
    break;

  case 421:
#line 5069 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) >= (yyvsp[(3) - (3)].d);     ;}
    break;

  case 422:
#line 5070 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) == (yyvsp[(3) - (3)].d);     ;}
    break;

  case 423:
#line 5071 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) != (yyvsp[(3) - (3)].d);     ;}
    break;

  case 424:
#line 5072 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) && (yyvsp[(3) - (3)].d);     ;}
    break;

  case 425:
#line 5073 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) || (yyvsp[(3) - (3)].d);     ;}
    break;

  case 426:
#line 5074 "Gmsh.y"
    { (yyval.d) = ((int)(yyvsp[(1) - (3)].d) >> (int)(yyvsp[(3) - (3)].d)); ;}
    break;

  case 427:
#line 5075 "Gmsh.y"
    { (yyval.d) = ((int)(yyvsp[(1) - (3)].d) << (int)(yyvsp[(3) - (3)].d)); ;}
    break;

  case 428:
#line 5076 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (5)].d) ? (yyvsp[(3) - (5)].d) : (yyvsp[(5) - (5)].d); ;}
    break;

  case 429:
#line 5077 "Gmsh.y"
    { (yyval.d) = ((yyvsp[(3) - (4)].d) < 0) ? 0 : 1; ;}
    break;

  case 430:
#line 5078 "Gmsh.y"
    { (yyval.d) = exp((yyvsp[(3) - (4)].d));      ;}
    break;

  case 431:
#line 5079 "Gmsh.y"
    { (yyval.d) = log((yyvsp[(3) - (4)].d));      ;}
    break;

  case 432:
#line 5080 "Gmsh.y"
    { (yyval.d) = log10((yyvsp[(3) - (4)].d));    ;}
    break;

  case 433:
#line 5081 "Gmsh.y"
    { (yyval.d) = sqrt((yyvsp[(3) - (4)].d));     ;}
    break;

  case 434:
#line 5082 "Gmsh.y"
    { (yyval.d) = sin((yyvsp[(3) - (4)].d));      ;}
    break;

  case 435:
#line 5083 "Gmsh.y"
    { (yyval.d) = asin((yyvsp[(3) - (4)].d));     ;}
    break;

  case 436:
#line 5084 "Gmsh.y"
    { (yyval.d) = cos((yyvsp[(3) - (4)].d));      ;}
    break;

  case 437:
#line 5085 "Gmsh.y"
    { (yyval.d) = acos((yyvsp[(3) - (4)].d));     ;}
    break;

  case 438:
#line 5086 "Gmsh.y"
    { (yyval.d) = tan((yyvsp[(3) - (4)].d));      ;}
    break;

  case 439:
#line 5087 "Gmsh.y"
    { (yyval.d) = atan((yyvsp[(3) - (4)].d));     ;}
    break;

  case 440:
#line 5088 "Gmsh.y"
    { (yyval.d) = atan2((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d));;}
    break;

  case 441:
#line 5089 "Gmsh.y"
    { (yyval.d) = sinh((yyvsp[(3) - (4)].d));     ;}
    break;

  case 442:
#line 5090 "Gmsh.y"
    { (yyval.d) = cosh((yyvsp[(3) - (4)].d));     ;}
    break;

  case 443:
#line 5091 "Gmsh.y"
    { (yyval.d) = tanh((yyvsp[(3) - (4)].d));     ;}
    break;

  case 444:
#line 5092 "Gmsh.y"
    { (yyval.d) = fabs((yyvsp[(3) - (4)].d));     ;}
    break;

  case 445:
#line 5093 "Gmsh.y"
    { (yyval.d) = std::abs((yyvsp[(3) - (4)].d)); ;}
    break;

  case 446:
#line 5094 "Gmsh.y"
    { (yyval.d) = floor((yyvsp[(3) - (4)].d));    ;}
    break;

  case 447:
#line 5095 "Gmsh.y"
    { (yyval.d) = ceil((yyvsp[(3) - (4)].d));     ;}
    break;

  case 448:
#line 5096 "Gmsh.y"
    { (yyval.d) = floor((yyvsp[(3) - (4)].d) + 0.5); ;}
    break;

  case 449:
#line 5097 "Gmsh.y"
    { (yyval.d) = fmod((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 450:
#line 5098 "Gmsh.y"
    { (yyval.d) = fmod((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 451:
#line 5099 "Gmsh.y"
    { (yyval.d) = sqrt((yyvsp[(3) - (6)].d) * (yyvsp[(3) - (6)].d) + (yyvsp[(5) - (6)].d) * (yyvsp[(5) - (6)].d)); ;}
    break;

  case 452:
#line 5100 "Gmsh.y"
    { (yyval.d) = (yyvsp[(3) - (4)].d) * (double)rand() / (double)RAND_MAX; ;}
    break;

  case 453:
#line 5101 "Gmsh.y"
    { (yyval.d) = std::max((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 454:
#line 5102 "Gmsh.y"
    { (yyval.d) = std::min((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 455:
#line 5111 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (1)].d); ;}
    break;

  case 456:
#line 5112 "Gmsh.y"
    { (yyval.d) = 3.141592653589793; ;}
    break;

  case 457:
#line 5113 "Gmsh.y"
    { (yyval.d) = (double)ImbricatedTest; ;}
    break;

  case 458:
#line 5114 "Gmsh.y"
    { (yyval.d) = Msg::GetCommRank(); ;}
    break;

  case 459:
#line 5115 "Gmsh.y"
    { (yyval.d) = Msg::GetCommSize(); ;}
    break;

  case 460:
#line 5116 "Gmsh.y"
    { (yyval.d) = GetGmshMajorVersion(); ;}
    break;

  case 461:
#line 5117 "Gmsh.y"
    { (yyval.d) = GetGmshMinorVersion(); ;}
    break;

  case 462:
#line 5118 "Gmsh.y"
    { (yyval.d) = GetGmshPatchVersion(); ;}
    break;

  case 463:
#line 5119 "Gmsh.y"
    { (yyval.d) = Cpu(); ;}
    break;

  case 464:
#line 5120 "Gmsh.y"
    { (yyval.d) = GetMemoryUsage()/1024./1024.; ;}
    break;

  case 465:
#line 5121 "Gmsh.y"
    { (yyval.d) = TotalRam(); ;}
    break;

  case 466:
#line 5126 "Gmsh.y"
    { init_options(); ;}
    break;

  case 467:
#line 5128 "Gmsh.y"
    {
      std::vector<double> val(1, (yyvsp[(3) - (6)].d));
      Msg::ExchangeOnelabParameter("", val, floatOptions, charOptions);
      (yyval.d) = val[0];
    ;}
    break;

  case 468:
#line 5134 "Gmsh.y"
    {
      (yyval.d) = (yyvsp[(1) - (1)].d);
    ;}
    break;

  case 469:
#line 5138 "Gmsh.y"
    {
      (yyval.d) = Msg::GetOnelabNumber((yyvsp[(3) - (4)].c));
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 470:
#line 5143 "Gmsh.y"
    {
      (yyval.d) = Msg::GetOnelabNumber((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].d));
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 471:
#line 5148 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(1) - (1)].c2).char1, (yyvsp[(1) - (1)].c2).char2);
    ;}
    break;

  case 472:
#line 5152 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float(nullptr, (yyvsp[(1) - (4)].c), 2, (int)(yyvsp[(3) - (4)].d));
    ;}
    break;

  case 473:
#line 5156 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float(nullptr, (yyvsp[(1) - (4)].c), 2, (int)(yyvsp[(3) - (4)].d));
    ;}
    break;

  case 474:
#line 5160 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(3) - (4)].c2).char1, (yyvsp[(3) - (4)].c2).char2, 1, 0, 0., 1);
    ;}
    break;

  case 475:
#line 5164 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(3) - (6)].c2).char1, (yyvsp[(3) - (6)].c2).char2, (yyvsp[(5) - (6)].c), 0, 0., 1);
    ;}
    break;

  case 476:
#line 5168 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(3) - (5)].c2).char1, (yyvsp[(3) - (5)].c2).char2, 1, 0, (yyvsp[(4) - (5)].d), 2);
    ;}
    break;

  case 477:
#line 5172 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(3) - (7)].c2).char1, (yyvsp[(3) - (7)].c2).char2, (yyvsp[(5) - (7)].c), 0, (yyvsp[(6) - (7)].d), 2);
    ;}
    break;

  case 478:
#line 5176 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(3) - (8)].c2).char1, (yyvsp[(3) - (8)].c2).char2, 2, (int)(yyvsp[(5) - (8)].d), (yyvsp[(7) - (8)].d), 2);
    ;}
    break;

  case 479:
#line 5180 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(3) - (10)].c2).char1, (yyvsp[(3) - (10)].c2).char2, (yyvsp[(5) - (10)].c), (int)(yyvsp[(7) - (10)].d), (yyvsp[(9) - (10)].d), 2);
    ;}
    break;

  case 480:
#line 5184 "Gmsh.y"
    {
      std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(3) - (4)].c));
      (yyval.d) = !StatFile(tmp);
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 481:
#line 5190 "Gmsh.y"
    {
      if(gmsh_yysymbols.count((yyvsp[(2) - (4)].c))){
        gmsh_yysymbol &s(gmsh_yysymbols[(yyvsp[(2) - (4)].c)]);
	(yyval.d) = s.value.size();
      }
      else if(gmsh_yystringsymbols.count((yyvsp[(2) - (4)].c))){
	(yyval.d) = gmsh_yystringsymbols[(yyvsp[(2) - (4)].c)].size();
      }
      else{
        yymsg(0, "Unknown variable '%s'", (yyvsp[(2) - (4)].c));
	(yyval.d) = 0.;
      }
      Free((yyvsp[(2) - (4)].c));
    ;}
    break;

  case 482:
#line 5205 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float_getDim((yyvsp[(2) - (6)].c2).char1, (yyvsp[(2) - (6)].c2).char2, (yyvsp[(4) - (6)].c));
    ;}
    break;

  case 483:
#line 5209 "Gmsh.y"
    {
      std::string struct_namespace((yyvsp[(3) - (4)].c));
      (yyval.d) = (double)gmsh_yynamespaces[struct_namespace].size();
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 484:
#line 5215 "Gmsh.y"
    {
      std::string struct_namespace(std::string(""));
      (yyval.d) = (double)gmsh_yynamespaces[struct_namespace].size();
    ;}
    break;

  case 485:
#line 5220 "Gmsh.y"
    {
      if(!gmsh_yysymbols.count((yyvsp[(1) - (2)].c))){
	yymsg(0, "Unknown variable '%s'", (yyvsp[(1) - (2)].c));
	(yyval.d) = 0.;
      }
      else{
        gmsh_yysymbol &s(gmsh_yysymbols[(yyvsp[(1) - (2)].c)]);
        if(s.value.empty()){
          yymsg(0, "Uninitialized variable '%s'", (yyvsp[(1) - (2)].c));
          (yyval.d) = 0.;
        }
        else{
          (yyval.d) = s.value[0];
          s.value[0] += (yyvsp[(2) - (2)].i);
        }
      }
      Free((yyvsp[(1) - (2)].c));
    ;}
    break;

  case 486:
#line 5239 "Gmsh.y"
    {
      int index = (int)(yyvsp[(3) - (5)].d);
      if(!gmsh_yysymbols.count((yyvsp[(1) - (5)].c))){
	yymsg(0, "Unknown variable '%s'", (yyvsp[(1) - (5)].c));
	(yyval.d) = 0.;
      }
      else{
        gmsh_yysymbol &s(gmsh_yysymbols[(yyvsp[(1) - (5)].c)]);
        if((int)s.value.size() < index + 1){
          yymsg(0, "Uninitialized variable '%s[%d]'", (yyvsp[(1) - (5)].c), index);
          (yyval.d) = 0.;
        }
        else{
          (yyval.d) = s.value[index];
          s.value[index] += (yyvsp[(5) - (5)].i);
        }
      }
      Free((yyvsp[(1) - (5)].c));
    ;}
    break;

  case 487:
#line 5259 "Gmsh.y"
    {
      int index = (int)(yyvsp[(3) - (5)].d);
      if(!gmsh_yysymbols.count((yyvsp[(1) - (5)].c))){
	yymsg(0, "Unknown variable '%s'", (yyvsp[(1) - (5)].c));
	(yyval.d) = 0.;
      }
      else{
        gmsh_yysymbol &s(gmsh_yysymbols[(yyvsp[(1) - (5)].c)]);
        if((int)s.value.size() < index + 1){
          yymsg(0, "Uninitialized variable '%s[%d]'", (yyvsp[(1) - (5)].c), index);
          (yyval.d) = 0.;
        }
        else{
          (yyval.d) = s.value[index];
          s.value[index] += (yyvsp[(5) - (5)].i);
        }
      }
      Free((yyvsp[(1) - (5)].c));
    ;}
    break;

  case 488:
#line 5280 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float(nullptr, (yyvsp[(1) - (3)].c), (yyvsp[(3) - (3)].c));
    ;}
    break;

  case 489:
#line 5284 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c), (yyvsp[(5) - (5)].c));
    ;}
    break;

  case 490:
#line 5288 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float(nullptr, (yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].c), (int)(yyvsp[(5) - (6)].d));
    ;}
    break;

  case 491:
#line 5292 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(1) - (8)].c), (yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].c), (int)(yyvsp[(7) - (8)].d));
    ;}
    break;

  case 492:
#line 5296 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float(nullptr, (yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].c), (int)(yyvsp[(5) - (6)].d));
    ;}
    break;

  case 493:
#line 5300 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(1) - (8)].c), (yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].c), (int)(yyvsp[(7) - (8)].d));
    ;}
    break;

  case 494:
#line 5304 "Gmsh.y"
    {
      NumberOption(GMSH_GET, (yyvsp[(1) - (6)].c), (int)(yyvsp[(3) - (6)].d), (yyvsp[(6) - (6)].c), (yyval.d));
      Free((yyvsp[(1) - (6)].c)); Free((yyvsp[(6) - (6)].c));
    ;}
    break;

  case 495:
#line 5309 "Gmsh.y"
    {
      double d = 0.;
      if(NumberOption(GMSH_GET, (yyvsp[(1) - (4)].c), 0, (yyvsp[(3) - (4)].c), d)){
	d += (yyvsp[(4) - (4)].i);
	NumberOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (4)].c), 0, (yyvsp[(3) - (4)].c), d);
	(yyval.d) = d;
      }
      Free((yyvsp[(1) - (4)].c)); Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 496:
#line 5319 "Gmsh.y"
    {
      double d = 0.;
      if(NumberOption(GMSH_GET, (yyvsp[(1) - (7)].c), (int)(yyvsp[(3) - (7)].d), (yyvsp[(6) - (7)].c), d)){
	d += (yyvsp[(7) - (7)].i);
	NumberOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (7)].c), (int)(yyvsp[(3) - (7)].d), (yyvsp[(6) - (7)].c), d);
	(yyval.d) = d;
      }
      Free((yyvsp[(1) - (7)].c)); Free((yyvsp[(6) - (7)].c));
    ;}
    break;

  case 497:
#line 5329 "Gmsh.y"
    {
      (yyval.d) = Msg::GetValue((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].d));
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 498:
#line 5334 "Gmsh.y"
    {
      int matches = 0;
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (6)].l)); i++){
        double d;
        List_Read((yyvsp[(3) - (6)].l), i, &d);
        matches += List_Search((yyvsp[(5) - (6)].l), &d, fcmp_double);
      }
      (yyval.d) = matches;
      Free((yyvsp[(3) - (6)].l)); Free((yyvsp[(5) - (6)].l));
    ;}
    break;

  case 499:
#line 5345 "Gmsh.y"
    {
      std::string s((yyvsp[(3) - (6)].c)), substr((yyvsp[(5) - (6)].c));
      if(s.find(substr) != std::string::npos)
        (yyval.d) = 1.;
      else
        (yyval.d) = 0.;
      Free((yyvsp[(3) - (6)].c)); Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 500:
#line 5354 "Gmsh.y"
    {
      (yyval.d) = strlen((yyvsp[(3) - (4)].c));
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 501:
#line 5359 "Gmsh.y"
    {
      (yyval.d) = strcmp((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].c));
      Free((yyvsp[(3) - (6)].c)); Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 502:
#line 5364 "Gmsh.y"
    {
      int align = 0, font = 0, fontsize = CTX::instance()->glFontSize;
      if(List_Nbr((yyvsp[(3) - (4)].l)) % 2){
        yymsg(0, "Number of text attributes should be even");
      }
      else{
        for(int i = 0 ; i < List_Nbr((yyvsp[(3) - (4)].l)); i += 2){
          char *s1, *s2; List_Read((yyvsp[(3) - (4)].l), i, &s1); List_Read((yyvsp[(3) - (4)].l), i + 1, &s2);
          std::string key(s1), val(s2);
          Free(s1); Free(s2);
#if defined(HAVE_OPENGL)
          if(key == "Font")
            font = drawContext::global()->getFontIndex(val.c_str());
          else if(key == "FontSize")
            fontsize = atoi(val.c_str());
          else if(key == "Align")
            align = drawContext::global()->getFontAlign(val.c_str());
#endif
        }
      }
      List_Delete((yyvsp[(3) - (4)].l));
      (yyval.d) = (double)((align<<16)|(font<<8)|(fontsize));
    ;}
    break;

  case 503:
#line 5391 "Gmsh.y"
    { (yyval.d) = 0.; ;}
    break;

  case 504:
#line 5393 "Gmsh.y"
    { (yyval.d) = (yyvsp[(2) - (2)].d);;}
    break;

  case 505:
#line 5398 "Gmsh.y"
    { (yyval.c) = nullptr; ;}
    break;

  case 506:
#line 5400 "Gmsh.y"
    { (yyval.c) = (yyvsp[(2) - (2)].c);;}
    break;

  case 507:
#line 5405 "Gmsh.y"
    {
      std::string struct_namespace((yyvsp[(2) - (3)].c2).char1? (yyvsp[(2) - (3)].c2).char1 : std::string("")),
        struct_name((yyvsp[(2) - (3)].c2).char2);
      init_options
        (gmsh_yynamespaces.getMember_ValMax(struct_namespace, struct_name));
    ;}
    break;

  case 508:
#line 5412 "Gmsh.y"
    {
      std::string struct_namespace((yyvsp[(2) - (7)].c2).char1? (yyvsp[(2) - (7)].c2).char1 : std::string("")),
        struct_name((yyvsp[(2) - (7)].c2).char2);
      Free((yyvsp[(2) - (7)].c2).char1); Free((yyvsp[(2) - (7)].c2).char2);
      int tag_out;
      if(gmsh_yynamespaces.defStruct(struct_namespace, struct_name,
                                      floatOptions, charOptions,
                                      tag_out, member_ValMax, (yyvsp[(3) - (7)].i)))
        yymsg(0, "Redefinition of Struct '%s::%s'",
              struct_namespace.c_str(), struct_name.c_str());
      (yyval.d) = (double)tag_out;
    ;}
    break;

  case 509:
#line 5428 "Gmsh.y"
    { (yyval.c2).char1 = nullptr; (yyval.c2).char2 = (yyvsp[(1) - (1)].c); ;}
    break;

  case 510:
#line 5430 "Gmsh.y"
    { (yyval.c2).char1 = (yyvsp[(1) - (3)].c); (yyval.c2).char2 = (yyvsp[(3) - (3)].c); ;}
    break;

  case 511:
#line 5435 "Gmsh.y"
    { (yyval.i) = 99; ;}
    break;

  case 512:
#line 5437 "Gmsh.y"
    { (yyval.i) = (int)(yyvsp[(2) - (2)].d); ;}
    break;

  case 513:
#line 5442 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 514:
#line 5444 "Gmsh.y"
    { (yyval.i) = (yyvsp[(2) - (3)].i); ;}
    break;

  case 515:
#line 5449 "Gmsh.y"
    {
      memcpy((yyval.v), (yyvsp[(1) - (1)].v), 5 * sizeof(double));
    ;}
    break;

  case 516:
#line 5453 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = -(yyvsp[(2) - (2)].v)[i];
    ;}
    break;

  case 517:
#line 5457 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = (yyvsp[(2) - (2)].v)[i];
    ;}
    break;

  case 518:
#line 5461 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = (yyvsp[(1) - (3)].v)[i] - (yyvsp[(3) - (3)].v)[i];
    ;}
    break;

  case 519:
#line 5465 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = (yyvsp[(1) - (3)].v)[i] + (yyvsp[(3) - (3)].v)[i];
    ;}
    break;

  case 520:
#line 5472 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (11)].d);  (yyval.v)[1] = (yyvsp[(4) - (11)].d);  (yyval.v)[2] = (yyvsp[(6) - (11)].d);  (yyval.v)[3] = (yyvsp[(8) - (11)].d); (yyval.v)[4] = (yyvsp[(10) - (11)].d);
    ;}
    break;

  case 521:
#line 5476 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (9)].d);  (yyval.v)[1] = (yyvsp[(4) - (9)].d);  (yyval.v)[2] = (yyvsp[(6) - (9)].d);  (yyval.v)[3] = (yyvsp[(8) - (9)].d); (yyval.v)[4] = 1.0;
    ;}
    break;

  case 522:
#line 5480 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (7)].d);  (yyval.v)[1] = (yyvsp[(4) - (7)].d);  (yyval.v)[2] = (yyvsp[(6) - (7)].d);  (yyval.v)[3] = 0.0; (yyval.v)[4] = 1.0;
    ;}
    break;

  case 523:
#line 5484 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (7)].d);  (yyval.v)[1] = (yyvsp[(4) - (7)].d);  (yyval.v)[2] = (yyvsp[(6) - (7)].d);  (yyval.v)[3] = 0.0; (yyval.v)[4] = 1.0;
    ;}
    break;

  case 524:
#line 5491 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(List_T*));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].l)));
    ;}
    break;

  case 525:
#line 5496 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].l)));
    ;}
    break;

  case 526:
#line 5503 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].d)));
    ;}
    break;

  case 527:
#line 5508 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(1) - (1)].l);
    ;}
    break;

  case 528:
#line 5512 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
    ;}
    break;

  case 529:
#line 5516 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (3)].l);
    ;}
    break;

  case 530:
#line 5520 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) = - (*pd);
      }
    ;}
    break;

  case 531:
#line 5528 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(4) - (5)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) *= (yyvsp[(1) - (5)].d);
      }
    ;}
    break;

  case 532:
#line 5539 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
    ;}
    break;

  case 533:
#line 5543 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (3)].l);
    ;}
    break;

  case 534:
#line 5547 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) = - (*pd);
      }
    ;}
    break;

  case 535:
#line 5558 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(1) - (1)].l);
    ;}
    break;

  case 536:
#line 5562 "Gmsh.y"
    {
      (yyval.l) = 0;
    ;}
    break;

  case 537:
#line 5566 "Gmsh.y"
    {
      if(!strcmp((yyvsp[(1) - (1)].c), "*") || !strcmp((yyvsp[(1) - (1)].c), "all")){
        (yyval.l) = 0;
      }
      else{
        yyerror("Unknown special string for list replacement");
        (yyval.l) = List_Create(2, 1, sizeof(double));
      }
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 538:
#line 5580 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (2)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) = - (*pd);
      }
    ;}
    break;

  case 539:
#line 5588 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (3)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) *= (yyvsp[(1) - (3)].d);
      }
    ;}
    break;

  case 540:
#line 5596 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      for(double d = (yyvsp[(1) - (3)].d); ((yyvsp[(1) - (3)].d) < (yyvsp[(3) - (3)].d)) ? (d <= (yyvsp[(3) - (3)].d)) : (d >= (yyvsp[(3) - (3)].d));
          ((yyvsp[(1) - (3)].d) < (yyvsp[(3) - (3)].d)) ? (d += 1.) : (d -= 1.))
	List_Add((yyval.l), &d);
    ;}
    break;

  case 541:
#line 5603 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      if(!(yyvsp[(5) - (5)].d)){
        yymsg(0, "Wrong increment in '%g:%g:%g'", (yyvsp[(1) - (5)].d), (yyvsp[(3) - (5)].d), (yyvsp[(5) - (5)].d));
      }
      else
	for(double d = (yyvsp[(1) - (5)].d); ((yyvsp[(5) - (5)].d) > 0) ? (d <= (yyvsp[(3) - (5)].d)) : (d >= (yyvsp[(3) - (5)].d)); d += (yyvsp[(5) - (5)].d))
	  List_Add((yyval.l), &d);
   ;}
    break;

  case 542:
#line 5613 "Gmsh.y"
    {
      (yyval.l) = List_Create(3, 1, sizeof(double));
      int tag = (int)(yyvsp[(3) - (4)].d);
      double x = 0., y = 0., z = 0.;
      bool found = GModel::current()->getGEOInternals()->getVertex(tag, x, y, z);
      if(!found && GModel::current()->getOCCInternals())
        found = GModel::current()->getOCCInternals()->getVertex(tag, x, y, z);
      if(!found){
        GVertex *gv = GModel::current()->getVertexByTag(tag);
        if(gv){
          x = gv->x();
          y = gv->y();
          z = gv->z();
        }
        else{
          yymsg(0, "Unknown model point with tag %d", tag);
        }
      }
      List_Add((yyval.l), &x);
      List_Add((yyval.l), &y);
      List_Add((yyval.l), &z);
    ;}
    break;

  case 543:
#line 5636 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags(0, (yyval.l));
    ;}
    break;

  case 544:
#line 5641 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags(0, (yyval.l));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 545:
#line 5647 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags((yyvsp[(1) - (4)].i), (yyval.l));
    ;}
    break;

  case 546:
#line 5652 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags((yyvsp[(1) - (2)].i), (yyval.l));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 547:
#line 5658 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      if(!(yyvsp[(3) - (3)].l)){
        getAllPhysicalTags((yyvsp[(2) - (3)].i), (yyval.l));
      }
      else{
        getElementaryTagsForPhysicalGroups((yyvsp[(2) - (3)].i), (yyvsp[(3) - (3)].l), (yyval.l));
        List_Delete((yyvsp[(3) - (3)].l));
      }
    ;}
    break;

  case 548:
#line 5669 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getElementaryTagsForPhysicalNames((yyvsp[(2) - (5)].i), (yyvsp[(4) - (5)].l), (yyval.l));
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 549:
#line 5675 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getParentTags((yyvsp[(2) - (3)].i), (yyvsp[(3) - (3)].l), (yyval.l));
      List_Delete((yyvsp[(3) - (3)].l));
    ;}
    break;

  case 550:
#line 5681 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      if(List_Nbr((yyvsp[(4) - (4)].l)) < 6) {
        yymsg(0, "Bounding box should be {xmin, ymin, zmin, xmax, ymax, zmax}");
      }
      else {
        double bb[6];
        for(int i = 0; i < 6; i++) List_Read((yyvsp[(4) - (4)].l), i, &bb[i]);
        getElementaryTagsInBoundingBox
          ((yyvsp[(1) - (4)].i), bb[0], bb[1], bb[2], bb[3], bb[4], bb[5], (yyval.l));
      }
      List_Delete((yyvsp[(4) - (4)].l));
    ;}
    break;

  case 551:
#line 5695 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getBoundingBox((yyvsp[(2) - (5)].i), (yyvsp[(4) - (5)].l), (yyval.l));
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 552:
#line 5701 "Gmsh.y"
    {
      (yyval.l) = List_Create(1, 1, sizeof(double));
      double m = 0;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        GModel::current()->getOCCInternals()->getMass((yyvsp[(2) - (5)].i), (int)(yyvsp[(4) - (5)].d), m);
      }
      else{
        yymsg(0, "Mass only available with OpenCASCADE geometry kernel");
      }
      List_Add((yyval.l), &m);
    ;}
    break;

  case 553:
#line 5713 "Gmsh.y"
    {
      (yyval.l) = List_Create(3, 1, sizeof(double));
      double x = 0., y = 0., z = 0.;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        GModel::current()->getOCCInternals()->getCenterOfMass((yyvsp[(2) - (5)].i), (int)(yyvsp[(4) - (5)].d), x, y, z);
      }
      else{
        yymsg(0, "CenterOfMass only available with OpenCASCADE geometry kernel");
      }
      List_Add((yyval.l), &x);
      List_Add((yyval.l), &y);
      List_Add((yyval.l), &z);
    ;}
    break;

  case 554:
#line 5727 "Gmsh.y"
    {
      (yyval.l) = List_Create(9, 1, sizeof(double));
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        std::vector<double> mat;
        GModel::current()->getOCCInternals()->getMatrixOfInertia((yyvsp[(2) - (5)].i), (int)(yyvsp[(4) - (5)].d), mat);
        for(std::size_t i = 0; i < mat.size(); i++)
          List_Add((yyval.l), &mat[i]);
      }
      else{
        yymsg(0, "MatrixOfInertia only available with OpenCASCADE geometry kernel");
      }
    ;}
    break;

  case 555:
#line 5740 "Gmsh.y"
    {
      syncCAD();
      (yyval.l) = List_Create(9, 1, sizeof(double));
      GEntity *entity = GModel::current()->getEntityByTag((yyvsp[(3) - (6)].i), (int)(yyvsp[(5) - (6)].d));
      if(!entity) {
        yymsg(0, "%s %d does not exist", ((yyvsp[(3) - (6)].i) == 1) ? "Curve" : "Surface",
              (int)(yyvsp[(5) - (6)].d));
      }
      else {
        Range<double> u = entity->parBounds(0);
        double umin = u.low(), umax = u.high();
        if((yyvsp[(3) - (6)].i) == 1) {
          List_Add((yyval.l), &umin);
          List_Add((yyval.l), &umax);
        }
        else {
          Range<double> v = entity->parBounds(1);
          double vmin = v.low(), vmax = v.high();
          List_Add((yyval.l), &umin);
          List_Add((yyval.l), &vmin);
          List_Add((yyval.l), &umax);
          List_Add((yyval.l), &vmax);
        }
      }
    ;}
    break;

  case 556:
#line 5766 "Gmsh.y"
    {
      syncCAD();
      (yyval.l) = List_Create(9, 1, sizeof(double));
      int tag = (int)(yyvsp[(4) - (11)].d);
      GFace *gf = GModel::current()->getFaceByTag(tag);
      if(gf) {
        SPoint2 param((yyvsp[(8) - (11)].d), (yyvsp[(10) - (11)].d));
        SVector3 n = gf->normal(param);
        double x = n.x(), y = n.y(), z = n.z();
        List_Add((yyval.l), &x);
        List_Add((yyval.l), &y);
        List_Add((yyval.l), &z);
      }
      else {
        yymsg(0, "Surface %d does not exist", tag);
      }
    ;}
    break;

  case 557:
#line 5785 "Gmsh.y"
    {
      syncCAD();
      (yyval.l) = List_Create(9, 1, sizeof(double));
      int tag = (int)(yyvsp[(4) - (11)].d);
      GFace *gf = GModel::current()->getFaceByTag(tag);
      if(gf) {
        SPoint2 param((yyvsp[(8) - (11)].d), (yyvsp[(10) - (11)].d));
        double c = gf->curvatureMax(param);
        List_Add((yyval.l), &c);
      }
      else {
        yymsg(0, "Surface %d does not exist", tag);
      }
    ;}
    break;

  case 558:
#line 5801 "Gmsh.y"
    {
      syncCAD();
      (yyval.l) = List_Create(9, 1, sizeof(double));
      int tag = (int)(yyvsp[(4) - (9)].d);
      GEdge *ge = GModel::current()->getEdgeByTag(tag);
      if(ge) {
        double c = ge->curvature((yyvsp[(8) - (9)].d));
        List_Add((yyval.l), &c);
      }
      else {
        yymsg(0, "Curve %d does not exist", tag);
      }
    ;}
    break;

  case 559:
#line 5816 "Gmsh.y"
    {
      syncCAD();
      (yyval.l) = List_Create(9, 1, sizeof(double));
      GVertex *gv = GModel::current()->getVertexByTag((int)(yyvsp[(4) - (10)].d));
      GFace *gf = GModel::current()->getFaceByTag((int)(yyvsp[(9) - (10)].d));
      if(gv && gf) {
        SPoint2 p = gv->reparamOnFace(gf, 0);
        double u = p.x(), v = p.y();
        List_Add((yyval.l), &u);
        List_Add((yyval.l), &v);
      }
      else {
        yymsg(0, "Point %d or surface %d does not exist", (int)(yyvsp[(4) - (10)].d), (int)(yyvsp[(9) - (10)].d));
      }
    ;}
    break;

  case 560:
#line 5832 "Gmsh.y"
    {
      (yyval.l) = List_Create(3, 1, sizeof(double));
      double r = 0., g = 0., b = 0., a = 0.;
      GEntity *ge = GModel::current()->getEntityByTag((yyvsp[(2) - (5)].i), (int)(yyvsp[(4) - (5)].d));
      if(ge){
        unsigned int value = ge->getColor();
        r = CTX::instance()->unpackRed(value);
        g = CTX::instance()->unpackGreen(value);
        b = CTX::instance()->unpackBlue(value);
        a = CTX::instance()->unpackAlpha(value);
        List_Add((yyval.l), &r);
        List_Add((yyval.l), &g);
        List_Add((yyval.l), &b);
        List_Add((yyval.l), &a);
      }
    ;}
    break;

  case 561:
#line 5849 "Gmsh.y"
    {
      (yyval.l) = List_Create(List_Nbr((yyvsp[(1) - (1)].l)), 1, sizeof(double));
      for(int i = 0; i < List_Nbr((yyvsp[(1) - (1)].l)); i++){
	Shape *s = (Shape*) List_Pointer((yyvsp[(1) - (1)].l), i);
	double d = s->Num;
	List_Add((yyval.l), &d);
      }
      List_Delete((yyvsp[(1) - (1)].l));
    ;}
    break;

  case 562:
#line 5859 "Gmsh.y"
    {
      (yyval.l) = List_Create(List_Nbr((yyvsp[(1) - (1)].l)), 1, sizeof(double));
      for(int i = 0; i < List_Nbr((yyvsp[(1) - (1)].l)); i++){
	Shape *s = (Shape*) List_Pointer((yyvsp[(1) - (1)].l), i);
	double d = s->Num;
	List_Add((yyval.l), &d);
      }
      List_Delete((yyvsp[(1) - (1)].l));
    ;}
    break;

  case 563:
#line 5869 "Gmsh.y"
    {
      (yyval.l) = List_Create(List_Nbr((yyvsp[(1) - (1)].l)), 1, sizeof(double));
      for(int i = 0; i < List_Nbr((yyvsp[(1) - (1)].l)); i++){
	Shape *s = (Shape*) List_Pointer((yyvsp[(1) - (1)].l), i);
	double d = s->Num;
	List_Add((yyval.l), &d);
      }
      List_Delete((yyvsp[(1) - (1)].l));
    ;}
    break;

  case 564:
#line 5879 "Gmsh.y"
    {
      (yyval.l) = List_Create(20, 20, sizeof(double));
      if(!gmsh_yysymbols.count((yyvsp[(1) - (3)].c)))
	yymsg(0, "Unknown variable '%s'", (yyvsp[(1) - (3)].c));
      else{
        gmsh_yysymbol &s(gmsh_yysymbols[(yyvsp[(1) - (3)].c)]);
	for(std::size_t i = 0; i < s.value.size(); i++)
	  List_Add((yyval.l), &s.value[i]);
      }
      Free((yyvsp[(1) - (3)].c));
    ;}
    break;

  case 565:
#line 5891 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfFloat(nullptr, (yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c));
    ;}
    break;

  case 566:
#line 5895 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfFloat((yyvsp[(1) - (7)].c), (yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].c));
    ;}
    break;

  case 567:
#line 5900 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      if(!gmsh_yysymbols.count((yyvsp[(3) - (4)].c)))
	yymsg(0, "Unknown variable '%s'", (yyvsp[(3) - (4)].c));
      else{
        gmsh_yysymbol &s(gmsh_yysymbols[(yyvsp[(3) - (4)].c)]);
	for(std::size_t i = 0; i < s.value.size(); i++)
	  List_Add((yyval.l), &s.value[i]);
      }
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 568:
#line 5912 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
    ;}
    break;

  case 569:
#line 5916 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
    ;}
    break;

  case 570:
#line 5920 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(4) - (6)].l);
    ;}
    break;

  case 571:
#line 5924 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      if(!gmsh_yysymbols.count((yyvsp[(1) - (6)].c)))
	yymsg(0, "Unknown variable '%s'", (yyvsp[(1) - (6)].c));
      else{
        gmsh_yysymbol &s(gmsh_yysymbols[(yyvsp[(1) - (6)].c)]);
	for(int i = 0; i < List_Nbr((yyvsp[(4) - (6)].l)); i++){
	  int index = (int)(*(double*)List_Pointer_Fast((yyvsp[(4) - (6)].l), i));
	  if((int)s.value.size() < index + 1)
	    yymsg(0, "Uninitialized variable '%s[%d]'", (yyvsp[(1) - (6)].c), index);
	  else
	    List_Add((yyval.l), &s.value[index]);
	}
      }
      Free((yyvsp[(1) - (6)].c));
      List_Delete((yyvsp[(4) - (6)].l));
    ;}
    break;

  case 572:
#line 5942 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(double));
      for(int i = 0; i < (int)(yyvsp[(7) - (8)].d); i++) {
	double d = (yyvsp[(3) - (8)].d) + ((yyvsp[(5) - (8)].d)-(yyvsp[(3) - (8)].d))*(double)i/((yyvsp[(7) - (8)].d)-1);
	List_Add((yyval.l), &d);
      }
    ;}
    break;

  case 573:
#line 5950 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(double));
      for(int i = 0; i < (int)(yyvsp[(7) - (8)].d); i++) {
	double d = pow(10,(yyvsp[(3) - (8)].d) + ((yyvsp[(5) - (8)].d)-(yyvsp[(3) - (8)].d))*(double)i/((yyvsp[(7) - (8)].d)-1));
	List_Add((yyval.l), &d);
      }
    ;}
    break;

  case 574:
#line 5958 "Gmsh.y"
    {
      Msg::Barrier();
      FILE *File;
      (yyval.l) = List_Create(100, 100, sizeof(double));
      std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(3) - (4)].c));
      if(!(File = Fopen(tmp.c_str(), "r"))){
        yymsg(0, "Could not open file '%s'", (yyvsp[(3) - (4)].c));
      }
      else{
	double d;
	while(!feof(File)){
          int ret = fscanf(File, "%lf", &d);
	  if(ret == 1){
	    List_Add((yyval.l), &d);
          }
          else if(ret == EOF){
            break;
          }
          else{
            char dummy[65];
            if(fscanf(File, "%64s", dummy) == 1)
              yymsg(1, "Ignoring '%s' in file '%s'", dummy, (yyvsp[(3) - (4)].c));
          }
        }
	fclose(File);
      }
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 575:
#line 5987 "Gmsh.y"
    {
      double x0 = (yyvsp[(3) - (14)].d), x1 = (yyvsp[(5) - (14)].d), y0 = (yyvsp[(7) - (14)].d), y1 = (yyvsp[(9) - (14)].d), ys = (yyvsp[(11) - (14)].d);
      int N = (int)(yyvsp[(13) - (14)].d);
      std::vector<double> y(N);
      if(!catenary(x0, x1, y0, y1, ys, N, &y[0]))
        yymsg(1, "Catenary did not converge, using linear interpolation");
      (yyval.l) = List_Create(N,10,sizeof(double));
      for(int i = 0; i < N; i++) List_Add((yyval.l), &y[i]);
    ;}
    break;

  case 576:
#line 5997 "Gmsh.y"
    {
      std::vector<double> tmp;
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
        double d; List_Read((yyvsp[(3) - (4)].l), i, &d);
        tmp.push_back(d);
      }
      std::sort(tmp.begin(), tmp.end());
      auto last = std::unique(tmp.begin(), tmp.end());
      tmp.erase(last, tmp.end());
      (yyval.l) = (yyvsp[(3) - (4)].l);
      List_Reset((yyval.l));
      for(std::size_t i = 0; i < tmp.size(); i++){
        List_Add((yyval.l), &tmp[i]);
      }
    ;}
    break;

  case 577:
#line 6013 "Gmsh.y"
    {
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
        double *d = (double*)List_Pointer((yyvsp[(3) - (4)].l), i);
        *d = std::abs(*d);
      }
      (yyval.l) = (yyvsp[(3) - (4)].l);
    ;}
    break;

  case 578:
#line 6024 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].d)));
    ;}
    break;

  case 579:
#line 6029 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(1) - (1)].l);
    ;}
    break;

  case 580:
#line 6033 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].d)));
    ;}
    break;

  case 581:
#line 6037 "Gmsh.y"
    {
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (3)].l)); i++){
	double d;
	List_Read((yyvsp[(3) - (3)].l), i, &d);
	List_Add((yyval.l), &d);
      }
      List_Delete((yyvsp[(3) - (3)].l));
    ;}
    break;

  case 582:
#line 6049 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(char*));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].c)));
    ;}
    break;

  case 583:
#line 6054 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].c)));
    ;}
    break;

  case 584:
#line 6061 "Gmsh.y"
    {
      (yyval.u) = CTX::instance()->packColor((int)(yyvsp[(2) - (9)].d), (int)(yyvsp[(4) - (9)].d), (int)(yyvsp[(6) - (9)].d), (int)(yyvsp[(8) - (9)].d));
    ;}
    break;

  case 585:
#line 6065 "Gmsh.y"
    {
      (yyval.u) = CTX::instance()->packColor((int)(yyvsp[(2) - (7)].d), (int)(yyvsp[(4) - (7)].d), (int)(yyvsp[(6) - (7)].d), 255);
    ;}
    break;

  case 586:
#line 6077 "Gmsh.y"
    {
      int flag = 0;
      if(gmsh_yystringsymbols.count((yyvsp[(1) - (1)].c))){
        if(gmsh_yystringsymbols[(yyvsp[(1) - (1)].c)].size()){
          (yyval.u) = GetColorForString(-1, gmsh_yystringsymbols[(yyvsp[(1) - (1)].c)][0].c_str(), &flag);
        }
        else{
          yymsg(0, "Unknown color '%s'", (yyvsp[(1) - (1)].c));
          (yyval.u) = 0;
        }
      }
      else
        (yyval.u) = GetColorForString(-1, (yyvsp[(1) - (1)].c), &flag);
      if(flag) yymsg(0, "Unknown color '%s'", (yyvsp[(1) - (1)].c));
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 587:
#line 6094 "Gmsh.y"
    {
      unsigned int val = 0;
      ColorOption(GMSH_GET, (yyvsp[(1) - (5)].c), 0, (yyvsp[(5) - (5)].c), val);
      (yyval.u) = val;
      Free((yyvsp[(1) - (5)].c)); Free((yyvsp[(5) - (5)].c));
    ;}
    break;

  case 588:
#line 6104 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (3)].l);
    ;}
    break;

  case 589:
#line 6108 "Gmsh.y"
    {
      (yyval.l) = List_Create(256, 10, sizeof(unsigned int));
      GmshColorTable *ct = GetColorTable((int)(yyvsp[(3) - (6)].d));
      if(!ct)
	yymsg(0, "View[%d] does not exist", (int)(yyvsp[(3) - (6)].d));
      else{
	for(int i = 0; i < ct->size; i++)
	  List_Add((yyval.l), &ct->table[i]);
      }
      Free((yyvsp[(1) - (6)].c));
    ;}
    break;

  case 590:
#line 6123 "Gmsh.y"
    {
      (yyval.l) = List_Create(256, 10, sizeof(unsigned int));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].u)));
    ;}
    break;

  case 591:
#line 6128 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].u)));
    ;}
    break;

  case 592:
#line 6135 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(1) - (1)].c);
    ;}
    break;

  case 593:
#line 6139 "Gmsh.y"
    {
      // No need to extend to Struct_FullName (a Tag is not a String)
      (yyval.c) = treat_Struct_FullName_String(nullptr, (yyvsp[(1) - (1)].c));
    ;}
    break;

  case 594:
#line 6144 "Gmsh.y"
    {
      std::string val;
      int j = (int)(yyvsp[(3) - (4)].d);
      if(!gmsh_yystringsymbols.count((yyvsp[(1) - (4)].c)))
        yymsg(0, "Unknown string variable '%s'", (yyvsp[(1) - (4)].c));
      else if(j >= 0 && j < (int)gmsh_yystringsymbols[(yyvsp[(1) - (4)].c)].size())
        val = gmsh_yystringsymbols[(yyvsp[(1) - (4)].c)][j];
      else
        yymsg(0, "Index %d out of range", j);
      (yyval.c) = (char *)Malloc((val.size() + 1) * sizeof(char));
      strcpy((yyval.c), val.c_str());
      Free((yyvsp[(1) - (4)].c));
    ;}
    break;

  case 595:
#line 6158 "Gmsh.y"
    {
      std::string val;
      int j = (int)(yyvsp[(3) - (4)].d);
      if(!gmsh_yystringsymbols.count((yyvsp[(1) - (4)].c)))
        yymsg(0, "Unknown string variable '%s'", (yyvsp[(1) - (4)].c));
      else if(j >= 0 && j < (int)gmsh_yystringsymbols[(yyvsp[(1) - (4)].c)].size())
        val = gmsh_yystringsymbols[(yyvsp[(1) - (4)].c)][j];
      else
        yymsg(0, "Index %d out of range", j);
      (yyval.c) = (char *)Malloc((val.size() + 1) * sizeof(char));
      strcpy((yyval.c), val.c_str());
      Free((yyvsp[(1) - (4)].c));
    ;}
    break;

  case 596:
#line 6172 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String(nullptr, (yyvsp[(1) - (3)].c), (yyvsp[(3) - (3)].c));
    ;}
    break;

  case 597:
#line 6176 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String((yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c), (yyvsp[(5) - (5)].c));
    ;}
    break;

  case 598:
#line 6180 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String(nullptr, (yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].c), (int)(yyvsp[(5) - (6)].d));
    ;}
    break;

  case 599:
#line 6184 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String((yyvsp[(1) - (8)].c), (yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].c), (int)(yyvsp[(7) - (8)].d));
    ;}
    break;

  case 600:
#line 6188 "Gmsh.y"
    {
      std::string out;
      StringOption(GMSH_GET, (yyvsp[(1) - (6)].c), (int)(yyvsp[(3) - (6)].d), (yyvsp[(6) - (6)].c), out);
      (yyval.c) = (char*)Malloc((out.size() + 1) * sizeof(char));
      strcpy((yyval.c), out.c_str());
      Free((yyvsp[(1) - (6)].c)); Free((yyvsp[(6) - (6)].c));
    ;}
    break;

  case 601:
#line 6196 "Gmsh.y"
    {
      std::string name = GModel::current()->getElementaryName((yyvsp[(1) - (4)].i), (int)(yyvsp[(3) - (4)].d));
      (yyval.c) = (char*)Malloc((name.size() + 1) * sizeof(char));
      strcpy((yyval.c), name.c_str());
    ;}
    break;

  case 602:
#line 6202 "Gmsh.y"
    {
      std::string name = GModel::current()->getPhysicalName((yyvsp[(2) - (5)].i), (int)(yyvsp[(4) - (5)].d));
      (yyval.c) = (char*)Malloc((name.size() + 1) * sizeof(char));
      strcpy((yyval.c), name.c_str());
    ;}
    break;

  case 603:
#line 6211 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(1) - (1)].c);
    ;}
    break;

  case 604:
#line 6215 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 605:
#line 6219 "Gmsh.y"
    {
      (yyval.c) = (char *)Malloc(32 * sizeof(char));
      time_t now;
      time(&now);
      strcpy((yyval.c), ctime(&now));
      (yyval.c)[strlen((yyval.c)) - 1] = '\0';
    ;}
    break;

  case 606:
#line 6227 "Gmsh.y"
    {
      std::string exe = Msg::GetExecutableName();
      (yyval.c) = (char *)Malloc(exe.size() + 1);
      strcpy((yyval.c), exe.c_str());
    ;}
    break;

  case 607:
#line 6233 "Gmsh.y"
    {
      std::string action = Msg::GetOnelabAction();
      (yyval.c) = (char *)Malloc(action.size() + 1);
      strcpy((yyval.c), action.c_str());
    ;}
    break;

  case 608:
#line 6239 "Gmsh.y"
    {
      (yyval.c) = strsave((char*)"Gmsh");
    ;}
    break;

  case 609:
#line 6243 "Gmsh.y"
    {
      std::string env = GetEnvironmentVar((yyvsp[(3) - (4)].c));
      (yyval.c) = (char *)Malloc((env.size() + 1) * sizeof(char));
      strcpy((yyval.c), env.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 610:
#line 6250 "Gmsh.y"
    {
      std::string s = Msg::GetString((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].c));
      (yyval.c) = (char *)Malloc((s.size() + 1) * sizeof(char));
      strcpy((yyval.c), s.c_str());
      Free((yyvsp[(3) - (6)].c));
      Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 611:
#line 6258 "Gmsh.y"
    {
      std::string s = Msg::GetOnelabString((yyvsp[(3) - (4)].c));
      (yyval.c) = (char *)Malloc((s.size() + 1) * sizeof(char));
      strcpy((yyval.c), s.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 612:
#line 6265 "Gmsh.y"
    {
      std::string s = Msg::GetOnelabString((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].c));
      (yyval.c) = (char *)Malloc((s.size() + 1) * sizeof(char));
      strcpy((yyval.c), s.c_str());
      Free((yyvsp[(3) - (6)].c));
      Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 613:
#line 6274 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_String(nullptr, (yyvsp[(3) - (5)].c2).char2, 1, 0, (yyvsp[(4) - (5)].c), 2);
    ;}
    break;

  case 614:
#line 6278 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String((yyvsp[(3) - (7)].c2).char1, (yyvsp[(3) - (7)].c2).char2, (yyvsp[(5) - (7)].c), 0, (yyvsp[(6) - (7)].c), 2);
    ;}
    break;

  case 615:
#line 6282 "Gmsh.y"
    {
      int size = 1;
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++)
        size += strlen(*(char**)List_Pointer((yyvsp[(3) - (4)].l), i)) + 1;
      (yyval.c) = (char*)Malloc(size * sizeof(char));
      (yyval.c)[0] = '\0';
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
        char *s;
        List_Read((yyvsp[(3) - (4)].l), i, &s);
        strcat((yyval.c), s);
        Free(s);
      }
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 616:
#line 6297 "Gmsh.y"
    {
      (yyval.c) = (char *)Malloc((strlen((yyvsp[(3) - (4)].c)) + 1) * sizeof(char));
      int i;
      for(i = strlen((yyvsp[(3) - (4)].c)) - 1; i >= 0; i--){
	if((yyvsp[(3) - (4)].c)[i] == '.'){
	  strncpy((yyval.c), (yyvsp[(3) - (4)].c), i);
	  (yyval.c)[i]='\0';
	  break;
	}
      }
      if(i <= 0) strcpy((yyval.c), (yyvsp[(3) - (4)].c));
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 617:
#line 6311 "Gmsh.y"
    {
      (yyval.c) = (char *)Malloc((strlen((yyvsp[(3) - (4)].c)) + 1) * sizeof(char));
      int i;
      for(i = strlen((yyvsp[(3) - (4)].c)) - 1; i >= 0; i--){
	if((yyvsp[(3) - (4)].c)[i] == '/' || (yyvsp[(3) - (4)].c)[i] == '\\')
	  break;
      }
      if(i <= 0)
	strcpy((yyval.c), (yyvsp[(3) - (4)].c));
      else
	strcpy((yyval.c), &(yyvsp[(3) - (4)].c)[i + 1]);
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 618:
#line 6325 "Gmsh.y"
    {
      std::string input = (yyvsp[(3) - (8)].c);
      std::string substr_old = (yyvsp[(5) - (8)].c);
      std::string substr_new = (yyvsp[(7) - (8)].c);
      std::string ret = ReplaceSubString(substr_old, substr_new, input);
      (yyval.c) = (char *)Malloc((ret.size() + 1) * sizeof(char));
      strcpy((yyval.c), ret.c_str());
      Free((yyvsp[(3) - (8)].c));
      Free((yyvsp[(5) - (8)].c));
      Free((yyvsp[(7) - (8)].c));
    ;}
    break;

  case 619:
#line 6337 "Gmsh.y"
    {
      int size = 1;
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++)
        size += strlen(*(char**)List_Pointer((yyvsp[(3) - (4)].l), i)) + 1;
      (yyval.c) = (char*)Malloc(size * sizeof(char));
      (yyval.c)[0] = '\0';
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
        char *s;
        List_Read((yyvsp[(3) - (4)].l), i, &s);
        strcat((yyval.c), s);
        Free(s);
        if(i != List_Nbr((yyvsp[(3) - (4)].l)) - 1) strcat((yyval.c), "\n");
      }
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 620:
#line 6353 "Gmsh.y"
    {
      int i = 0;
      while ((yyvsp[(3) - (4)].c)[i]) {
        (yyvsp[(3) - (4)].c)[i] = toupper((yyvsp[(3) - (4)].c)[i]);
        i++;
      }
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 621:
#line 6362 "Gmsh.y"
    {
      int i = 0;
      while ((yyvsp[(3) - (4)].c)[i]) {
        (yyvsp[(3) - (4)].c)[i] = tolower((yyvsp[(3) - (4)].c)[i]);
        i++;
      }
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 622:
#line 6371 "Gmsh.y"
    {
      int i = 0;
      while ((yyvsp[(3) - (4)].c)[i]) {
        if(i > 0 && (yyvsp[(3) - (4)].c)[i-1] != '_')
          (yyvsp[(3) - (4)].c)[i] = tolower((yyvsp[(3) - (4)].c)[i]);
        i++;
      }
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 623:
#line 6381 "Gmsh.y"
    {
      if((yyvsp[(3) - (8)].d)){
        (yyval.c) = (yyvsp[(5) - (8)].c);
        Free((yyvsp[(7) - (8)].c));
      }
      else{
        (yyval.c) = (yyvsp[(7) - (8)].c);
        Free((yyvsp[(5) - (8)].c));
      }
    ;}
    break;

  case 624:
#line 6392 "Gmsh.y"
    {
      std::string in = (yyvsp[(3) - (8)].c);
      std::string out = in.substr((int)(yyvsp[(5) - (8)].d), (int)(yyvsp[(7) - (8)].d));
      (yyval.c) = (char *)Malloc((out.size() + 1) * sizeof(char));
      strcpy((yyval.c), out.c_str());
      Free((yyvsp[(3) - (8)].c));
    ;}
    break;

  case 625:
#line 6400 "Gmsh.y"
    {
      std::string in = (yyvsp[(3) - (6)].c);
      std::string out = in.substr((int)(yyvsp[(5) - (6)].d), std::string::npos);
      (yyval.c) = (char *)Malloc((out.size() + 1) * sizeof(char));
      strcpy((yyval.c), out.c_str());
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 626:
#line 6408 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 627:
#line 6412 "Gmsh.y"
    {
      std::string tmpstring;
      int i = printListOfDouble((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].l), tmpstring);
      if(i < 0){
	yymsg(0, "Too few arguments in Sprintf");
	(yyval.c) = (yyvsp[(3) - (6)].c);
      }
      else if(i > 0){
	yymsg(0, "%d extra argument%s in Sprintf", i, (i > 1) ? "s" : "");
	(yyval.c) = (yyvsp[(3) - (6)].c);
      }
      else{
	(yyval.c) = strsave((char*)tmpstring.c_str());
	Free((yyvsp[(3) - (6)].c));
      }
      List_Delete((yyvsp[(5) - (6)].l));
    ;}
    break;

  case 628:
#line 6430 "Gmsh.y"
    {
      std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(3) - (4)].c));
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 629:
#line 6437 "Gmsh.y"
    {
      std::string tmp = SplitFileName(GetAbsolutePath(gmsh_yyname))[0];
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
    ;}
    break;

  case 630:
#line 6443 "Gmsh.y"
    {
      std::string tmp = GetFileNameWithoutPath(gmsh_yyname);
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
    ;}
    break;

  case 631:
#line 6449 "Gmsh.y"
    {
      std::string tmp = SplitFileName((yyvsp[(3) - (4)].c))[0];
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 632:
#line 6456 "Gmsh.y"
    {
      std::string tmp = GetAbsolutePath((yyvsp[(3) - (4)].c));
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 633:
#line 6463 "Gmsh.y"
    { init_options(); ;}
    break;

  case 634:
#line 6465 "Gmsh.y"
    {
      std::string val((yyvsp[(3) - (6)].c));
      Msg::ExchangeOnelabParameter("", val, floatOptions, charOptions);
      (yyval.c) = (char*)Malloc((val.size() + 1) * sizeof(char));
      strcpy((yyval.c), val.c_str());
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 635:
#line 6473 "Gmsh.y"
    {
      std::string out;
      const std::string * key_struct = nullptr;
      switch (gmsh_yynamespaces.get_key_struct_from_tag(struct_namespace,
                                                        (int)(yyvsp[(3) - (4)].d), key_struct)) {
      case 0:
        out = *key_struct;
        break;
      case 1:
        yymsg(1, "Unknown NameSpace '%s' of Struct", struct_namespace.c_str());
        break;
      case 2:
        yymsg(1, "Unknown Struct of index %d", (int)(yyvsp[(3) - (4)].d));
        break;
      default:
        break;
      }
      (yyval.c) = (char*)Malloc((out.size() + 1) * sizeof(char));
      strcpy((yyval.c), out.c_str());
    ;}
    break;

  case 636:
#line 6497 "Gmsh.y"
    { struct_namespace = std::string(""); (yyval.d) = (yyvsp[(2) - (2)].d); ;}
    break;

  case 637:
#line 6499 "Gmsh.y"
    { struct_namespace = (yyvsp[(1) - (4)].c); Free((yyvsp[(1) - (4)].c)); (yyval.d) = (yyvsp[(4) - (4)].d); ;}
    break;

  case 638:
#line 6505 "Gmsh.y"
    { (yyval.l) = (yyvsp[(3) - (4)].l); ;}
    break;

  case 639:
#line 6510 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 640:
#line 6512 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 641:
#line 6517 "Gmsh.y"
    { (yyval.l) = (yyvsp[(2) - (3)].l); ;}
    break;

  case 642:
#line 6522 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(char*));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].c)));
    ;}
    break;

  case 643:
#line 6527 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 644:
#line 6529 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].c)));
    ;}
    break;

  case 645:
#line 6533 "Gmsh.y"
    {
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (3)].l)); i++){
	char* c;
	List_Read((yyvsp[(3) - (3)].l), i, &c);
	List_Add((yyval.l), &c);
      }
      List_Delete((yyvsp[(3) - (3)].l));
    ;}
    break;

  case 646:
#line 6545 "Gmsh.y"
    {
      (yyval.l) = List_Create(20, 20, sizeof(char *));
      if(!gmsh_yystringsymbols.count((yyvsp[(1) - (3)].c)))
	yymsg(0, "Unknown string variable '%s'", (yyvsp[(1) - (3)].c));
      else{
        std::vector<std::string> &s(gmsh_yystringsymbols[(yyvsp[(1) - (3)].c)]);
	for(std::size_t i = 0; i < s.size(); i++) {
          char * val_ = strsave((char*)s.at(i).c_str());
	  List_Add((yyval.l), &val_);
        }
      }
      Free((yyvsp[(1) - (3)].c));
    ;}
    break;

  case 647:
#line 6559 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfString(nullptr, (yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c));
    ;}
    break;

  case 648:
#line 6563 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfString((yyvsp[(1) - (7)].c), (yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].c));
    ;}
    break;

  case 649:
#line 6570 "Gmsh.y"
    {
      char tmpstr[256];
      sprintf(tmpstr, "_%d", (int)(yyvsp[(4) - (5)].d));
      (yyval.c) = (char *)Malloc((strlen((yyvsp[(1) - (5)].c))+strlen(tmpstr) + 1) * sizeof(char));
      strcpy((yyval.c), (yyvsp[(1) - (5)].c)); strcat((yyval.c), tmpstr);
      Free((yyvsp[(1) - (5)].c));
    ;}
    break;

  case 650:
#line 6578 "Gmsh.y"
    {
      char tmpstr[256];
      sprintf(tmpstr, "_%d", (int)(yyvsp[(4) - (5)].d));
      (yyval.c) = (char *)Malloc((strlen((yyvsp[(1) - (5)].c))+strlen(tmpstr) + 1) * sizeof(char)) ;
      strcpy((yyval.c), (yyvsp[(1) - (5)].c)) ; strcat((yyval.c), tmpstr) ;
      Free((yyvsp[(1) - (5)].c));
    ;}
    break;

  case 651:
#line 6586 "Gmsh.y"
    {
      char tmpstr[256];
      sprintf(tmpstr, "_%d", (int)(yyvsp[(7) - (8)].d));
      (yyval.c) = (char *)Malloc((strlen((yyvsp[(3) - (8)].c))+strlen(tmpstr) + 1) * sizeof(char));
      strcpy((yyval.c), (yyvsp[(3) - (8)].c)); strcat((yyval.c), tmpstr);
      Free((yyvsp[(3) - (8)].c));
    ;}
    break;

  case 652:
#line 6597 "Gmsh.y"
    { (yyval.c) = (yyvsp[(1) - (1)].c); ;}
    break;

  case 653:
#line 6599 "Gmsh.y"
    { (yyval.c) = (yyvsp[(1) - (1)].c); ;}
    break;

  case 654:
#line 6602 "Gmsh.y"
    { (yyval.c) = (yyvsp[(3) - (4)].c); ;}
    break;


/* Line 1267 of yacc.c.  */
#line 14911 "Gmsh.tab.cpp"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;


  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
    }



  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse look-ahead token after an
	 error, discard it.  */

      if (yychar <= YYEOF)
	{
	  /* Return failure if at end of input.  */
	  if (yychar == YYEOF)
	    YYABORT;
	}
      else
	{
	  yydestruct ("Error: discarding",
		      yytoken, &yylval);
	  yychar = YYEMPTY;
	}
    }

  /* Else will try to reuse look-ahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  /* Do not reclaim the symbols of the rule which action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
	    {
	      yyn = yytable[yyn];
	      if (0 < yyn)
		break;
	    }
	}

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
	YYABORT;


      yydestruct ("Error: popping",
		  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  *++yyvsp = yylval;


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#ifndef yyoverflow
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEOF && yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}


#line 6605 "Gmsh.y"


void assignVariable(const std::string &name, int index, int assignType,
                    double value)
{
  if(!gmsh_yysymbols.count(name)){
    if(!assignType){
      gmsh_yysymbol &s(gmsh_yysymbols[name]);
      s.list = true;
      s.value.resize(index + 1, 0.);
      s.value[index] = value;
    }
    else
      yymsg(0, "Unknown variable '%s'", name.c_str());
  }
  else{
    gmsh_yysymbol &s(gmsh_yysymbols[name]);
    if(s.list){
      if((int)s.value.size() < index + 1) s.value.resize(index + 1, 0.);
      switch(assignType){
      case 0 : s.value[index] = value; break;
      case 1 : s.value[index] += value; break;
      case 2 : s.value[index] -= value; break;
      case 3 : s.value[index] *= value; break;
      case 4 :
        if(value) s.value[index] /= value;
        else yymsg(0, "Division by zero in '%s[%d] /= %g'",
                   name.c_str(), index, value);
        break;
      }
    }
    else
      yymsg(0, "Variable '%s' is not a list", name.c_str());
  }
}

void assignVariables(const std::string &name, List_T *indices, int assignType,
                     List_T *values)
{
  if(List_Nbr(indices) != List_Nbr(values)){
    yymsg(0, "Incompatible array dimensions in affectation");
  }
  else{
    if(!gmsh_yysymbols.count(name)){
      if(!assignType){
        gmsh_yysymbol &s(gmsh_yysymbols[name]);
        s.list = true;
        for(int i = 0; i < List_Nbr(indices); i++){
          int index = (int)(*(double*)List_Pointer(indices, i));
          s.value.resize(index + 1, 0.);
          s.value[index] = *(double*)List_Pointer(values, i);
        }
      }
      else
        yymsg(0, "Unknown variable '%s'", name.c_str());
    }
    else{
      gmsh_yysymbol &s(gmsh_yysymbols[name]);
      if(s.list){
        for(int i = 0; i < List_Nbr(indices); i++){
          int index = (int)(*(double*)List_Pointer(indices, i));
          double d = *(double*)List_Pointer(values, i);
          if((int)s.value.size() < index + 1) s.value.resize(index + 1, 0.);
          switch(assignType){
          case 0 : s.value[index] = d; break;
          case 1 : s.value[index] += d; break;
          case 2 : s.value[index] -= d; break;
          case 3 : s.value[index] *= d; break;
          case 4 :
            if(d) s.value[index] /= d;
            else yymsg(0, "Division by zero in '%s[%d] /= %g'", name.c_str(), index, d);
            break;
          }
        }
      }
      else
        yymsg(0, "Variable '%s' is not a list", name.c_str());
    }
  }
}

void incrementVariable(const std::string &name, int index, double value)
{
  if(!gmsh_yysymbols.count(name))
    yymsg(0, "Unknown variable '%s'", name.c_str());
  else{
    gmsh_yysymbol &s(gmsh_yysymbols[name]);
    if(s.list){
      if((int)s.value.size() < index + 1) s.value.resize(index + 1, 0.);
      s.value[index] += value;
    }
    else
      yymsg(0, "Variable '%s' is not a list", name.c_str());
  }
}

int printListOfDouble(const char *format, List_T *list, std::string &buffer)
{
  buffer = format;

  int numFormats = 0;
  for(std::size_t i = 0; i < strlen(format); i++) {
    if(format[i] == '%') numFormats++;
  }

  // if format does not contain formatting characters, dump the list (useful for
  // quick debugging of lists)
  if(!numFormats){
    for(int i = 0; i < List_Nbr(list); i++){
      double d;
      List_Read(list, i, &d);
      char tmp[256];
      sprintf(tmp, " [%d]%g", i, d);
      buffer += tmp;
    }
    return 0;
  }

  char tmp1[256], tmp2[256];
  int j = 0, k = 0;

  while(j < (int)strlen(format) && format[j] != '%') j++;
  buffer.resize(j);

  for(int i = 0; i < List_Nbr(list); i++){
    k = j;
    j++;
    if(j < (int)strlen(format)){
      if(format[j] == '%'){
	buffer += "%";
	j++;
      }
      while(j < (int)strlen(format) && format[j] != '%') j++;
      if(k != j){
	strncpy(tmp1, &(format[k]), j-k);
	tmp1[j-k] = '\0';
	sprintf(tmp2, tmp1, *(double*)List_Pointer(list, i));
	buffer += tmp2;
      }
    }
    else
      return List_Nbr(list) - i;
  }
  if(j != (int)strlen(format))
    return -1;
  return 0;
}

void PrintParserSymbols(bool help, std::vector<std::string> &vec)
{
  if(help){
    vec.push_back("//");
    vec.push_back("// Numbers");
    vec.push_back("//");
  }
  for(auto it = gmsh_yysymbols.begin(); it != gmsh_yysymbols.end(); it++){
    gmsh_yysymbol s(it->second);
    std::ostringstream sstream;
    sstream.precision(12);
    sstream << it->first;
    if(s.list){
      sstream << "[] = {";
      for(std::size_t i = 0; i < s.value.size(); i++){
        if(i) sstream << ", ";
        sstream << s.value[i];
      }
      sstream << "}";
    }
    else
      sstream << " = " << s.value[0];
    sstream << ";";
    vec.push_back(sstream.str());
  }
  if(help){
    vec.push_back("//");
    vec.push_back("// Strings");
    vec.push_back("//");
  }
  for(auto it = gmsh_yystringsymbols.begin(); it != gmsh_yystringsymbols.end();
      it++){
    if(it->second.size() == 1)
      vec.push_back(it->first + " = \"" + it->second[0] + "\";");
    else{
      std::string s = it->first + "[] = Str({";
      for(std::size_t i = 0; i < it->second.size(); i++){
        if(i) s += ", ";
        s += std::string("\"") + it->second[i] + "\"";
      }
      s += "});";
      vec.push_back(s);
    }
  }
  if(gmsh_yynamespaces.size()){
    if(help){
      vec.push_back("//");
      vec.push_back("// Structures");
      vec.push_back("//");
    }
    std::vector<std::string> strs;
    gmsh_yynamespaces.sprint(strs);
    vec.insert(vec.end(), strs.begin(), strs.end());
  }
}

fullMatrix<double> ListOfListOfDouble2Matrix(List_T *list)
{
  // Warning: this returns a fullMatrix copy, and deletes the input list
  int M = List_Nbr(list);
  int N = 0;
  for(int i = 0; i < M; i++){
    List_T *line = *(List_T**)List_Pointer_Fast(list, i);
    N = std::max(N, List_Nbr(line));
  }
  fullMatrix<double> mat(M, N);
  for(int i = 0; i < M; i++){
    List_T *line = *(List_T**)List_Pointer_Fast(list, i);
    for(int j = 0; j < List_Nbr(line); j++){
      double val;
      List_Read(line, j, &val);
      mat(i, j) = val;
    }
  }
  for(int i = 0; i < List_Nbr(list); i++)
    List_Delete(*(List_T**)List_Pointer(list, i));
  List_Delete(list);
  return mat;
}

void ListOfDouble2Vector(List_T *list, std::vector<int> &v)
{
  v.clear();
  if(!list) return;
  v.reserve(List_Nbr(list));
  for(int i = 0; i < List_Nbr(list); i++){
    double d;
    List_Read(list, i, &d);
    v.push_back((int)d);
  }
}

void ListOfDouble2Vector(List_T *list, std::vector<double> &v)
{
  v.clear();
  if(!list) return;
  v.reserve(List_Nbr(list));
  for(int i = 0; i < List_Nbr(list); i++){
    double d;
    List_Read(list, i, &d);
    v.push_back(d);
  }
}

void ListOfShapes2VectorOfPairs(List_T *list, std::vector<std::pair<int, int> > &v)
{
  for(int i = 0; i < List_Nbr(list); i++){
    Shape s;
    List_Read(list, i, &s);
    int dim = s.Type / 100 - 1;
    if(dim >= 0 && dim <= 3) v.push_back(std::make_pair(dim, s.Num));
  }
}

void VectorOfPairs2ListOfShapes(const std::vector<std::pair<int, int> > &v, List_T *list)
{
  for(std::size_t i = 0; i < v.size(); i++){
    int dim = v[i].first;
    int tag = v[i].second;
    Shape s;
    s.Type = (dim == 3) ? MSH_VOLUME : (dim == 2) ? MSH_SURF_PLAN :
      (dim == 1) ? MSH_SEGM_LINE : MSH_POINT;
    s.Num = tag;
    List_Add(list, &s);
  }
}

// the triangulations of a mesh file imported in the discrete CAD modeler, and
// their topology (surfaces split where the normals turn by more than angle,
// curves where they turn by more than curveAngle, analytic surfaces
// recognized within tolerance)
void DiscreteShapeFromFile(const char *fileName, double angle,
                           double curveAngle, double tolerance,
                           List_T *shapes)
{
#if defined(HAVE_DISCRETECAD)
  if(DiscreteCAD_Internals *d = discreteFactory()){
    std::vector<std::pair<int, int> > out;
    std::string tmp = FixRelativePath(gmsh_yyname, fileName);
    if(!d->importShapes
       (tmp, angle, curveAngle, tolerance, out))
      yymsg(0, "Could not import shape");
    VectorOfPairs2ListOfShapes(out, shapes);
    return;
  }
#endif
  yymsg(0, "ShapeFromFile with angles only available with Discrete geometry "
        "kernel");
}

void yyerror(const char *s)
{
  if(gmsh_yyname.empty())
    Msg::Error("%s (%s)", s, gmsh_yytext);
  else
    Msg::Error("'%s', line %d: %s (%s)", gmsh_yyname.c_str(), gmsh_yylineno - 1,
               s, gmsh_yytext);
  gmsh_yyerrorstate++;
}

void yymsg(int level, const char *fmt, ...)
{
  va_list args;
  char tmp[1024];

  va_start(args, fmt);
  vsprintf(tmp, fmt, args);
  va_end(args);

  if(level == 0){
    if(gmsh_yyname.empty())
      Msg::Error("%s", tmp);
    else
      Msg::Error("'%s', line %d: %s", gmsh_yyname.c_str(), gmsh_yylineno - 1, tmp);
    gmsh_yyerrorstate++;
  }
  else if(level == 1){
    if(gmsh_yyname.empty())
      Msg::Warning("%s", tmp);
    else
      Msg::Warning("'%s', line %d: %s", gmsh_yyname.c_str(), gmsh_yylineno - 1, tmp);
  }
  else{
    if(gmsh_yyname.empty())
      Msg::Info("%s", tmp);
    else
      Msg::Info("'%s', line %d: %s", gmsh_yyname.c_str(), gmsh_yylineno - 1, tmp);
  }
}

void addPeriodicFace(int iTarget, int iSource,
                     const std::vector<double>& affineTransform)
{
  syncCAD();

  GFace *target = GModel::current()->getFaceByTag(std::abs(iTarget));
  GFace *source = GModel::current()->getFaceByTag(std::abs(iSource));
  if(!target || !source) {
    Msg::Error("Could not find surface %d or %d for periodic copy",
               iTarget, iSource);
    return;
  }
  target->setMeshMaster(source, affineTransform);
}

void addPeriodicFace(int iTarget, int iSource,
                     const std::map<int,int>& edgeCounterparts)
{
  syncCAD();

  Msg::Info("Encoding periodic connection between %d and %d", iTarget, iSource);
  for(auto sIter = edgeCounterparts.begin(); sIter != edgeCounterparts.end();
      ++sIter) {
    Msg::Info("%d - %d", sIter->first, sIter->second);
  }

  GFace *target = GModel::current()->getFaceByTag(std::abs(iTarget));
  GFace *source = GModel::current()->getFaceByTag(std::abs(iSource));
  if(!target || !source) {
    Msg::Error("Could not find surface %d or %d for periodic copy",
               iTarget,iSource);
    return;
  }
  target->setMeshMaster(source, edgeCounterparts);
}

void addPeriodicEdge(int iTarget,int iSource,
                     const std::vector<double>& affineTransform)
{
  syncCAD();

  GEdge *target = GModel::current()->getEdgeByTag(std::abs(iTarget));
  GEdge *source = GModel::current()->getEdgeByTag(std::abs(iSource));
  if(!target || !source) {
    Msg::Error("Could not find curve %d or %d for periodic copy",
               iTarget,iSource);
    return;
  }
  if(affineTransform.size() >= 12) {
    target->setMeshMaster(source, affineTransform);
  }
  else {
    target->setMeshMaster(source, iSource * iTarget < 0 ? -1 : 1);
  }
}

void computeAffineTransformation(SPoint3& origin, SPoint3& axis,
                                 double angle, SPoint3& translation,
                                 std::vector<double>& tfo)
{
  tfo.resize(16,0.0);

  double ca = cos(angle);
  double sa = sin(angle);

  double ux = axis.x();
  double uy = axis.y();
  double uz = axis.z();

  tfo.resize(16);

  tfo[0 * 4 + 0] = ca + ux * ux * (1. - ca);
  tfo[0 * 4 + 1] = ux * uy * (1. - ca) - uz * sa;
  tfo[0 * 4 + 2] = ux * uz * (1. - ca) + uy * sa;

  tfo[1 * 4 + 0] = ux * uy * (1. - ca) + uz * sa;
  tfo[1 * 4 + 1] = ca + uy * uy * (1. - ca);
  tfo[1 * 4 + 2] = uy * uz * (1. - ca) - ux * sa;

  tfo[2 * 4 + 0] = ux * uz * (1. - ca) - uy * sa;
  tfo[2 * 4 + 1] = uy * uz * (1. - ca) + ux * sa;
  tfo[2 * 4 + 2] = ca + uz * uz * (1. - ca);

  int idx = 0;
  for(size_t i = 0; i < 3; i++,idx++) {
    int tIdx = i * 4 + 3;
    tfo[tIdx] = origin[i] + translation[i];
    for(int j = 0; j < 3; j++,idx++) tfo[tIdx] -= tfo[idx] * origin[j];
  }

  for(int i = 0; i < 4; i++) tfo[12 + i] = 0;
  tfo[15] = 1;
}

void addEmbedded(int dim, std::vector<int> tags, int dim2, int tag2)
{
  syncCAD();

  if(dim2 == 2){
    GFace *gf = GModel::current()->getFaceByTag(tag2);
    if(!gf){
      yymsg(0, "Unknown model surface with tag %d", tag2);
      return;
    }
    for(std::size_t i = 0; i < tags.size(); i++){
      if(dim == 0){
        GVertex *gv = GModel::current()->getVertexByTag(tags[i]);
        if(gv)
          gf->addEmbeddedVertex(gv);
        else
          yymsg(0, "Unknown model point %d", tags[i]);
      }
      else if(dim == 1){
        GEdge *ge = GModel::current()->getEdgeByTag(tags[i]);
        if(ge)
          gf->addEmbeddedEdge(ge);
        else
          yymsg(0, "Unknown model curve %d", tags[i]);
      }
    }
  }
  else if(dim2 == 3){
    GRegion *gr = GModel::current()->getRegionByTag(tag2);
    if(!gr){
      yymsg(0, "Unknown model volume with tag %d", tag2);
      return;
    }
    for(std::size_t i = 0; i < tags.size(); i++){
      if(dim == 0){
        GVertex *gv = GModel::current()->getVertexByTag(tags[i]);
        if(gv)
          gr->addEmbeddedVertex(gv);
        else
          yymsg(0, "Unknown model point with tag %d", tags[i]);
      }
      else if(dim == 1){
        GEdge *ge = GModel::current()->getEdgeByTag(tags[i]);
        if(ge)
          gr->addEmbeddedEdge(ge);
        else
          yymsg(0, "Unknown model curve with tag %d", tags[i]);
      }
      else if(dim == 2){
        GFace *gf = GModel::current()->getFaceByTag(tags[i]);
        if(gf)
          gr->addEmbeddedFace(gf);
        else
          yymsg(0, "Unknown model surface with tag %d", tags[i]);
      }
    }
  }
}

void removeEmbedded(const std::vector<std::pair<int, int> > &dimTags,
                    int rdim)
{
  syncCAD();

  for(std::size_t i = 0; i < dimTags.size(); i++){
    int dim = dimTags[i].first, tag = dimTags[i].second;
    if(dim == 2){
      GFace *gf = GModel::current()->getFaceByTag(tag);
      if(gf) {
        if(rdim < 0 || rdim == 1) gf->embeddedEdges().clear();
        if(rdim < 0 || rdim == 0) gf->embeddedVertices().clear();
      }
      else
        yymsg(0, "Unknown model surface with tag %d", tag);
    }
    else if(dimTags[i].first == 3){
      GRegion *gr = GModel::current()->getRegionByTag(tag);
      if(gr) {
        if(rdim < 0 || rdim == 2) gr->embeddedFaces().clear();
        if(rdim < 0 || rdim == 1) gr->embeddedEdges().clear();
        if(rdim < 0 || rdim == 0) gr->embeddedVertices().clear();
      }
      else
        yymsg(0, "Unknown model volume with tag %d", tag);
    }
  }
}

void getAllElementaryTags(int dim, List_T *out)
{
  syncCAD();

  std::vector<GEntity*> entities;
  GModel::current()->getEntities(entities, dim);
  for(std::size_t i = 0; i < entities.size(); i++){
    double tag = entities[i]->tag();
    List_Add(out, &tag);
  }
}

void getAllPhysicalTags(int dim, List_T *out)
{
  syncCAD();

  std::map<int, std::vector<GEntity*> > groups;
  GModel::current()->getPhysicalGroups(dim, groups);
  for(auto it = groups.begin(); it != groups.end(); it++){
    double d = it->first;
    List_Add(out, &d);
  }
}

void getElementaryTagsForPhysicalGroups(int dim, List_T *in, List_T *out)
{
  syncCAD();

  std::map<int, std::vector<GEntity*> > groups;
  GModel::current()->getPhysicalGroups(dim, groups);
  for(int i = 0; i < List_Nbr(in); i++){
    double num;
    List_Read(in, i, &num);
    auto it = groups.find(num);
    if(it != groups.end()){
      for(unsigned j = 0; j < it->second.size(); j++){
        double d = it->second[j]->tag();
        List_Add(out, &d);
      }
    }
  }
}

void getElementaryTagsForPhysicalNames(int dim, List_T *in, List_T *out)
{
  syncCAD();

  List_T *tags = List_Create(10, 10, sizeof(double));
  for(int i = 0; i < List_Nbr(in); i++){
    char *name;
    List_Read(in, i, &name);
    double num = GModel::current()->getPhysicalNumber(dim, name);
    if(num < 0)
      yymsg(0, "Unknown physical group '%s' of dimension %d", name, dim);
    else
      List_Add(tags, &num);
    Free(name);
  }
  getElementaryTagsForPhysicalGroups(dim, tags, out);
  List_Delete(tags);
}

void getElementaryTagsInBoundingBox(int dim, double x1, double y1, double z1,
                                    double x2, double y2, double z2, List_T *out)
{
  syncCAD();

  SBoundingBox3d box(x1, y1, z1, x2, y2, z2);
  std::vector<GEntity*> entities;
  GModel::current()->getEntitiesInBox(entities, box, dim);
  for(std::size_t i = 0; i < entities.size(); i++){
    double d = entities[i]->tag();
    List_Add(out, &d);
  }
}

void getParentTags(int dim, List_T *in, List_T *out)
{
  syncCAD();

  for(int i = 0; i < List_Nbr(in); i++){
    double num;
    List_Read(in, i, &num);
    GEntity *ge = GModel::current()->getEntityByTag(dim, (int)num);
    if(ge){
      GEntity *parent = ge->getParentEntity();
      if(parent){
        double tag = parent->tag();
        List_Add(out, &tag);
      }
    }
  }
}

void getBoundingBox(int dim, List_T *in, List_T *out)
{
  syncCAD();

  SBoundingBox3d box;
  for(int i = 0; i < List_Nbr(in); i++){
    double num;
    List_Read(in, i, &num);
    GEntity *ge = GModel::current()->getEntityByTag(dim, (int)num);
    if(ge) box += ge->bounds();
  }
  if(!box.empty()){
    double b[6] = {box.min().x(), box.min().y(), box.min().z(),
                   box.max().x(), box.max().y(), box.max().z()};
    for(int i = 0; i < 6; i++)
      List_Add(out, &b[i]);
  }
}

void setVisibility(int dim, int visible, bool recursive)
{
  syncCAD();

  std::vector<GEntity*> entities;
  GModel::current()->getEntities(entities, dim);
  for(std::size_t i = 0; i < entities.size(); i++){
    entities[i]->setVisibility(visible);
  }
}

void setVisibility(const std::vector<std::pair<int, int> > &dimTags,
                   int visible, bool recursive)
{
  syncCAD();

  for(std::size_t i = 0; i < dimTags.size(); i++){
    GEntity *ge = GModel::current()->getEntityByTag
      (dimTags[i].first, std::abs(dimTags[i].second));
    if(ge) ge->setVisibility(visible, recursive);
  }
}

void setColor(const std::vector<std::pair<int, int> > &dimTags,
              unsigned int val, bool recursive)
{
  syncCAD();

  for(std::size_t i = 0; i < dimTags.size(); i++){
    GEntity *ge = GModel::current()->getEntityByTag
      (dimTags[i].first, std::abs(dimTags[i].second));
    if(ge) ge->setColor(val, recursive);
  }
}

double treat_Struct_FullName_Float
(char* c1, char* c2, int type_var, int index, double val_default, int type_treat)
{
  double out;
  if(!c1 && gmsh_yysymbols.count(c2)){
    if(type_treat == 1) out = 1.; // Exists (type_treat == 1)
    else { // Get (0) or GetForced (2)
      if(type_var == 1) {
        gmsh_yysymbol &s(gmsh_yysymbols[c2]);
        if(s.value.empty()){
          out = val_default;
          if(type_treat == 0) yymsg(0, "Uninitialized variable '%s'", c2);
        }
        else
          out = s.value[0];
      }
      else if(type_var == 2) {
        gmsh_yysymbol &s(gmsh_yysymbols[c2]);
        if(index < 0 || (int)s.value.size() < index + 1){
          out = val_default;
          if(type_treat == 0) yymsg(0, "Uninitialized variable '%s[%d]'", c2, index);
        }
        else{
          out = s.value[index];
        }
      }
      else {
        out = val_default;
      }
    }
  }
  else if(!c1 && type_treat == 1 && gmsh_yystringsymbols.count(c2)) {
    out = 1.;
  }
  else{
    if(type_var == 1) {
      std::string struct_namespace(c1? c1 : std::string("")), struct_name(c2);
      if(gmsh_yynamespaces.getTag(struct_namespace, struct_name, out)) {
        out = val_default;
        if(type_treat == 0) yymsg(0, "Unknown variable '%s'", struct_name.c_str());
      }
    }
    else {
      out = val_default;
      if(type_treat == 0) yymsg(0, "Unknown variable '%s(.)'", c2);
    }
  }
  Free(c1); Free(c2);
  return out;
}

double treat_Struct_FullName_dot_tSTRING_Float
(char* c1, char* c2, char* c3, int index, double val_default, int type_treat)
{
  double out;
  std::string struct_namespace(c1? c1 : std::string("")), struct_name(c2);
  std::string key_member(c3);
  switch (gmsh_yynamespaces.getMember
          (struct_namespace, struct_name, key_member, out, index)) {
  case 0:
    if(type_treat == 1) out = 1.; // Exists (type_treat == 1)
    break;
  case 1:
    if(!NumberOption(GMSH_GET, c2, 0, c3, out, type_treat==0))
      out = val_default;
    break;
  case 2:
    if(type_treat != 0) {
      const std::string * out_dummy = nullptr;
      out = (gmsh_yynamespaces.getMember
             (struct_namespace, struct_name, key_member, out_dummy))?
        val_default : 1.;
    }
    else {
      out = val_default;
      if(type_treat == 0)
        yymsg(0, "Unknown member '%s' of Struct %s", c3, struct_name.c_str());
    }
    break;
  case 3:
    out = val_default;
    if(type_treat == 0)
      yymsg(0, "Index %d out of range", index);
    break;
  }
  Free(c1); Free(c2);
  Free(c3);
  return out;
}

List_T * treat_Struct_FullName_dot_tSTRING_ListOfFloat
(char* c1, char* c2, char* c3)
{
  List_T * out, * val_default = nullptr;
  const std::vector<double> * out_vector; double val_;
  std::string struct_namespace(c1? c1 : std::string("")), struct_name(c2);
  std::string key_member(c3);
  switch (gmsh_yynamespaces.getMember_Vector
          (struct_namespace, struct_name, key_member, out_vector)) {
  case 0:
    out = List_Create(out_vector->size(), 1, sizeof(double));
    for(std::size_t i = 0; i < out_vector->size(); i++) {
      val_ = out_vector->at(i);
      List_Add(out, &val_);
    }
    break;
  case 1:
    yymsg(0, "Unknown Struct: %s", struct_name.c_str());
    out = val_default;
    break;
  case 2:
    out = val_default;
    yymsg(0, "Unknown member '%s' of Struct %s", c3, struct_name.c_str());
    break;
  }
  Free(c1); Free(c2);
  Free(c3);
  return out;
}

int treat_Struct_FullName_dot_tSTRING_Float_getDim
(char* c1, char* c2, char* c3)
{
  int out;
  std::string struct_namespace(c1? c1 : std::string("")), struct_name(c2);
  std::string key_member(c3);
  switch (gmsh_yynamespaces.getMember_Dim
          (struct_namespace, struct_name, key_member, out)) {
  case 0:
    break;
  case 1:
    out = 0;
    break;
  case 2:
    out = 0;
    yymsg(0, "Unknown member '%s' of Struct %s", c3, struct_name.c_str());
    break;
  }
  Free(c1); Free(c2);
  Free(c3);
  return out;
}

char * treat_Struct_FullName_String
(char* c1, char* c2, int type_var, int index, char * val_default, int type_treat)
{
  std::string string_default(val_default? val_default : std::string(""));
  const std::string * out = nullptr;
  std::string out_tmp;
  if(!c1 && gmsh_yystringsymbols.count(c2)){
    // Get (0) or GetForced (2)
    if(gmsh_yystringsymbols[c2].size() != 1){
      out = &string_default;
      if(type_treat == 0)
        yymsg(0, "Expected single valued string variable '%s'", c2);
    }
    else {
      out_tmp = gmsh_yystringsymbols[c2][0];
      out = &out_tmp;
    }
  }
  else{
    out = &string_default;
    if(type_treat == 0) yymsg(0, "Unknown string variable '%s'", c2);
  }
  char* out_c = (char*)Malloc((out->size() + 1) * sizeof(char));
  strcpy(out_c, out->c_str());
  Free(c1); Free(c2);
  return out_c;
}

char* treat_Struct_FullName_dot_tSTRING_String
(char* c1, char* c2, char* c3, int index, char * val_default, int type_treat)
{
  std::string string_default(val_default? val_default : std::string(""));
  const std::string * out = nullptr;
  std::string out_tmp; // we should avoid that -> StringOption() to be changed
  std::string struct_namespace(c1? c1 : std::string("")), struct_name(c2);
  std::string key_member(c3);
  switch (gmsh_yynamespaces.getMember
          (struct_namespace, struct_name, key_member, out, index)) {
  case 0:
    break;
  case 1:
    if(StringOption(GMSH_GET, c2, 0, c3, out_tmp, type_treat==0))
      out = &out_tmp;
    else
      out = &string_default;
    break;
  case 2:
    out = &string_default;
    if(type_treat == 0)
      yymsg(0, "Unknown member '%s' of Struct %s", c3, struct_name.c_str());
    break;
  case 3:
    out = &string_default;
    if(type_treat == 0)
      yymsg(0, "Index %d out of range", index);
    break;
  }
  char* out_c = (char*)Malloc((out->size() + 1) * sizeof(char));
  strcpy(out_c, out->c_str());
  Free(c1); Free(c2);
  Free(c3);
  return out_c;
}

List_T * treat_Struct_FullName_dot_tSTRING_ListOfString
(char* c1, char* c2, char* c3)
{
  List_T * out, * val_default = nullptr;
  const std::vector<std::string> * out_vector; char * val_;
  std::string struct_namespace(c1? c1 : std::string("")), struct_name(c2);
  std::string key_member(c3);
  switch (gmsh_yynamespaces.getMember_Vector
          (struct_namespace, struct_name, key_member, out_vector)) {
  case 0:
    out = List_Create(out_vector->size(), 1, sizeof(char *));
    for(std::size_t i = 0; i < out_vector->size(); i++) {
      val_ = strsave((char*)out_vector->at(i).c_str());
      List_Add(out, &val_);
    }
    break;
  case 1:
    yymsg(0, "Unknown Struct: %s", struct_name.c_str());
    out = val_default;
    break;
  case 2:
    out = val_default;
    yymsg(0, "Unknown member '%s' of Struct %s", c3, struct_name.c_str());
    break;
  }
  Free(c1); Free(c2);
  Free(c3);
  return out;
}

