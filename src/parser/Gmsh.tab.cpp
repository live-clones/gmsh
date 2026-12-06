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
     tRecognizeShapes = 428,
     tFilterShapes = 429,
     tIntersect = 430,
     tMeshAlgorithm = 431,
     tReverseMesh = 432,
     tMeshSize = 433,
     tMeshSizeFromBoundary = 434,
     tLayers = 435,
     tScaleLast = 436,
     tHole = 437,
     tAlias = 438,
     tAliasWithOptions = 439,
     tCopyOptions = 440,
     tQuadTriAddVerts = 441,
     tQuadTriNoNewVerts = 442,
     tRecombLaterals = 443,
     tTransfQuadTri = 444,
     tText2D = 445,
     tText3D = 446,
     tInterpolationScheme = 447,
     tTime = 448,
     tCombine = 449,
     tBSpline = 450,
     tBezier = 451,
     tNurbs = 452,
     tNurbsOrder = 453,
     tNurbsKnots = 454,
     tColor = 455,
     tColorTable = 456,
     tFor = 457,
     tIn = 458,
     tEndFor = 459,
     tIf = 460,
     tElseIf = 461,
     tElse = 462,
     tEndIf = 463,
     tExit = 464,
     tAbort = 465,
     tField = 466,
     tReturn = 467,
     tCall = 468,
     tSlide = 469,
     tMacro = 470,
     tShow = 471,
     tHide = 472,
     tGetValue = 473,
     tGetStringValue = 474,
     tGetEnv = 475,
     tGetString = 476,
     tGetNumber = 477,
     tUnique = 478,
     tSetMaxTag = 479,
     tHomology = 480,
     tCohomology = 481,
     tBetti = 482,
     tExists = 483,
     tFileExists = 484,
     tGetForced = 485,
     tGetForcedStr = 486,
     tGMSH_MAJOR_VERSION = 487,
     tGMSH_MINOR_VERSION = 488,
     tGMSH_PATCH_VERSION = 489,
     tGmshExecutableName = 490,
     tSetPartition = 491,
     tNameToString = 492,
     tStringToName = 493,
     tUnsplitWindow = 494,
     tAFFECTDIVIDE = 495,
     tAFFECTTIMES = 496,
     tAFFECTMINUS = 497,
     tAFFECTPLUS = 498,
     tOR = 499,
     tAND = 500,
     tNOTEQUAL = 501,
     tEQUAL = 502,
     tGREATERGREATER = 503,
     tLESSLESS = 504,
     tGREATEROREQUAL = 505,
     tLESSOREQUAL = 506,
     UNARYPREC = 507,
     tMINUSMINUS = 508,
     tPLUSPLUS = 509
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
#define tRecognizeShapes 428
#define tFilterShapes 429
#define tIntersect 430
#define tMeshAlgorithm 431
#define tReverseMesh 432
#define tMeshSize 433
#define tMeshSizeFromBoundary 434
#define tLayers 435
#define tScaleLast 436
#define tHole 437
#define tAlias 438
#define tAliasWithOptions 439
#define tCopyOptions 440
#define tQuadTriAddVerts 441
#define tQuadTriNoNewVerts 442
#define tRecombLaterals 443
#define tTransfQuadTri 444
#define tText2D 445
#define tText3D 446
#define tInterpolationScheme 447
#define tTime 448
#define tCombine 449
#define tBSpline 450
#define tBezier 451
#define tNurbs 452
#define tNurbsOrder 453
#define tNurbsKnots 454
#define tColor 455
#define tColorTable 456
#define tFor 457
#define tIn 458
#define tEndFor 459
#define tIf 460
#define tElseIf 461
#define tElse 462
#define tEndIf 463
#define tExit 464
#define tAbort 465
#define tField 466
#define tReturn 467
#define tCall 468
#define tSlide 469
#define tMacro 470
#define tShow 471
#define tHide 472
#define tGetValue 473
#define tGetStringValue 474
#define tGetEnv 475
#define tGetString 476
#define tGetNumber 477
#define tUnique 478
#define tSetMaxTag 479
#define tHomology 480
#define tCohomology 481
#define tBetti 482
#define tExists 483
#define tFileExists 484
#define tGetForced 485
#define tGetForcedStr 486
#define tGMSH_MAJOR_VERSION 487
#define tGMSH_MINOR_VERSION 488
#define tGMSH_PATCH_VERSION 489
#define tGmshExecutableName 490
#define tSetPartition 491
#define tNameToString 492
#define tStringToName 493
#define tUnsplitWindow 494
#define tAFFECTDIVIDE 495
#define tAFFECTTIMES 496
#define tAFFECTMINUS 497
#define tAFFECTPLUS 498
#define tOR 499
#define tAND 500
#define tNOTEQUAL 501
#define tEQUAL 502
#define tGREATERGREATER 503
#define tLESSLESS 504
#define tGREATEROREQUAL 505
#define tLESSOREQUAL 506
#define UNARYPREC 507
#define tMINUSMINUS 508
#define tPLUSPLUS 509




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

#if defined(HAVE_FLTK)
#include "FlGui.h"
#endif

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
void DiscreteClassify(List_T *list, double angle, double curveAngle,
                      List_T *shapes);
void DiscreteRecognize(List_T *list, double tolerance);
void DiscreteFilter(List_T *list, const char *name, List_T *parameters);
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
#line 180 "Gmsh.y"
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
#line 802 "Gmsh.tab.cpp"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif



/* Copy the second part of user declarations.  */


/* Line 216 of yacc.c.  */
#line 815 "Gmsh.tab.cpp"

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
#define YYLAST   18442

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  277
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  115
/* YYNRULES -- Number of rules.  */
#define YYNRULES  663
/* YYNRULES -- Number of states.  */
#define YYNSTATES  2305

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   509

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint16 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,   262,     2,   274,     2,   259,   261,     2,
     267,   268,   257,   255,   276,   256,   273,   258,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     249,     2,   250,   244,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,   269,     2,   270,   266,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,   271,   260,   272,   275,     2,     2,     2,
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
     235,   236,   237,   238,   239,   240,   241,   242,   243,   245,
     246,   247,   248,   251,   252,   253,   254,   263,   264,   265
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     5,     8,     9,    12,    14,    16,    18,
      24,    26,    28,    31,    33,    36,    38,    40,    42,    45,
      47,    50,    52,    55,    57,    59,    61,    63,    65,    67,
      69,    71,    73,    79,    85,    91,    99,   107,   115,   123,
     133,   140,   147,   154,   163,   164,   167,   170,   173,   176,
     179,   182,   184,   188,   190,   194,   195,   196,   207,   209,
     213,   214,   228,   230,   234,   235,   251,   260,   275,   276,
     283,   285,   287,   289,   291,   293,   295,   297,   299,   301,
     303,   305,   307,   309,   311,   313,   315,   317,   323,   329,
     332,   340,   348,   353,   357,   364,   374,   382,   389,   397,
     404,   409,   418,   428,   438,   445,   455,   462,   472,   478,
     487,   496,   508,   515,   525,   531,   539,   549,   559,   569,
     577,   587,   597,   598,   600,   601,   605,   611,   612,   622,
     623,   635,   641,   642,   652,   653,   657,   661,   667,   673,
     674,   677,   678,   680,   682,   686,   689,   692,   695,   698,
     700,   705,   708,   711,   712,   715,   717,   721,   724,   727,
     730,   733,   736,   738,   740,   744,   745,   751,   757,   763,
     764,   767,   768,   771,   779,   787,   795,   806,   817,   826,
     835,   843,   851,   863,   871,   880,   889,   898,   908,   917,
     926,   930,   935,   946,   954,   962,   970,   978,   986,   994,
    1002,  1010,  1018,  1026,  1036,  1044,  1052,  1061,  1070,  1083,
    1084,  1094,  1096,  1098,  1100,  1102,  1107,  1109,  1111,  1113,
    1118,  1120,  1122,  1127,  1129,  1131,  1133,  1138,  1144,  1156,
    1162,  1172,  1182,  1190,  1198,  1203,  1213,  1224,  1234,  1236,
    1238,  1239,  1242,  1249,  1257,  1265,  1273,  1280,  1288,  1293,
    1299,  1305,  1312,  1319,  1323,  1328,  1332,  1338,  1345,  1351,
    1356,  1360,  1365,  1369,  1374,  1380,  1385,  1391,  1395,  1401,
    1409,  1417,  1421,  1424,  1432,  1436,  1439,  1443,  1446,  1449,
    1452,  1455,  1471,  1474,  1477,  1485,  1488,  1498,  1510,  1513,
    1518,  1521,  1524,  1527,  1530,  1533,  1536,  1542,  1551,  1563,
    1570,  1579,  1588,  1599,  1601,  1604,  1607,  1609,  1613,  1617,
    1622,  1627,  1629,  1631,  1637,  1649,  1663,  1664,  1672,  1673,
    1687,  1688,  1704,  1705,  1712,  1722,  1725,  1729,  1740,  1754,
    1756,  1759,  1765,  1773,  1776,  1779,  1783,  1786,  1790,  1793,
    1797,  1807,  1814,  1816,  1818,  1820,  1822,  1824,  1825,  1828,
    1832,  1836,  1841,  1851,  1856,  1864,  1874,  1881,  1890,  1901,
    1916,  1917,  1921,  1922,  1924,  1925,  1928,  1929,  1932,  1933,
    1936,  1942,  1949,  1957,  1964,  1970,  1974,  1983,  1990,  1999,
    2008,  2014,  2019,  2026,  2038,  2050,  2069,  2088,  2101,  2114,
    2127,  2138,  2143,  2148,  2153,  2158,  2163,  2170,  2173,  2177,
    2184,  2193,  2199,  2205,  2214,  2223,  2234,  2237,  2239,  2241,
    2243,  2246,  2252,  2260,  2271,  2273,  2277,  2280,  2283,  2286,
    2290,  2294,  2298,  2302,  2306,  2310,  2314,  2318,  2322,  2326,
    2330,  2334,  2338,  2342,  2346,  2350,  2354,  2358,  2364,  2369,
    2374,  2379,  2384,  2389,  2394,  2399,  2404,  2409,  2414,  2419,
    2426,  2431,  2436,  2441,  2446,  2451,  2456,  2461,  2466,  2473,
    2480,  2487,  2492,  2499,  2506,  2508,  2510,  2512,  2514,  2516,
    2518,  2520,  2522,  2524,  2526,  2528,  2529,  2536,  2538,  2543,
    2550,  2552,  2557,  2562,  2567,  2574,  2580,  2588,  2597,  2608,
    2613,  2618,  2625,  2630,  2634,  2637,  2643,  2649,  2653,  2659,
    2666,  2675,  2682,  2691,  2698,  2703,  2711,  2718,  2725,  2732,
    2737,  2744,  2749,  2750,  2753,  2754,  2757,  2758,  2766,  2768,
    2772,  2774,  2777,  2778,  2782,  2784,  2787,  2790,  2794,  2798,
    2810,  2820,  2828,  2836,  2838,  2842,  2844,  2846,  2849,  2853,
    2858,  2864,  2867,  2871,  2876,  2878,  2882,  2884,  2887,  2891,
    2895,  2901,  2906,  2911,  2914,  2919,  2922,  2926,  2932,  2936,
    2941,  2947,  2953,  2959,  2965,  2972,  2984,  2996,  3006,  3017,
    3023,  3025,  3027,  3029,  3033,  3039,  3047,  3052,  3057,  3062,
    3069,  3076,  3085,  3094,  3099,  3114,  3119,  3124,  3126,  3128,
    3132,  3136,  3138,  3142,  3152,  3160,  3162,  3168,  3172,  3179,
    3181,  3185,  3187,  3189,  3194,  3199,  3203,  3209,  3216,  3225,
    3232,  3237,  3243,  3245,  3250,  3252,  3254,  3256,  3258,  3263,
    3270,  3275,  3282,  3288,  3296,  3301,  3306,  3311,  3320,  3325,
    3330,  3335,  3340,  3349,  3358,  3365,  3370,  3377,  3382,  3384,
    3386,  3391,  3396,  3397,  3404,  3409,  3412,  3417,  3422,  3424,
    3426,  3430,  3432,  3434,  3438,  3442,  3446,  3452,  3460,  3466,
    3472,  3481,  3483,  3485
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int16 yyrhs[] =
{
     278,     0,    -1,   279,    -1,     1,     6,    -1,    -1,   279,
     280,    -1,   282,    -1,   283,    -1,   304,    -1,   137,   267,
     381,   268,     6,    -1,   323,    -1,   329,    -1,   329,     6,
      -1,   332,    -1,   332,     6,    -1,   333,    -1,   334,    -1,
     335,    -1,   335,     6,    -1,   339,    -1,   339,     6,    -1,
     348,    -1,   348,     6,    -1,   349,    -1,   355,    -1,   356,
      -1,   338,    -1,   337,    -1,   336,    -1,   358,    -1,   250,
      -1,   251,    -1,    47,   267,   381,   268,     6,    -1,    49,
     267,   381,   268,     6,    -1,    48,   267,   381,   268,     6,
      -1,    47,   267,   381,   268,   281,   381,     6,    -1,    47,
     267,   381,   276,   376,   268,     6,    -1,    49,   267,   381,
     276,   376,   268,     6,    -1,    48,   267,   381,   276,   376,
     268,     6,    -1,    47,   267,   381,   276,   376,   268,   281,
     381,     6,    -1,   391,   381,   271,   284,   272,     6,    -1,
     183,     4,   269,   359,   270,     6,    -1,   184,     4,   269,
     359,   270,     6,    -1,   185,     4,   269,   359,   276,   359,
     270,     6,    -1,    -1,   284,   287,    -1,   284,   291,    -1,
     284,   294,    -1,   284,   296,    -1,   284,   297,    -1,   284,
     338,    -1,   359,    -1,   285,   276,   359,    -1,   359,    -1,
     286,   276,   359,    -1,    -1,    -1,     4,   288,   267,   285,
     268,   289,   271,   286,   272,     6,    -1,   381,    -1,   290,
     276,   381,    -1,    -1,   190,   267,   359,   276,   359,   276,
     359,   268,   292,   271,   290,   272,     6,    -1,   381,    -1,
     293,   276,   381,    -1,    -1,   191,   267,   359,   276,   359,
     276,   359,   276,   359,   268,   295,   271,   293,   272,     6,
      -1,   192,   271,   371,   272,   271,   371,   272,     6,    -1,
     192,   271,   371,   272,   271,   371,   272,   271,   371,   272,
     271,   371,   272,     6,    -1,    -1,   193,   298,   271,   286,
     272,     6,    -1,     7,    -1,   243,    -1,   242,    -1,   241,
      -1,   240,    -1,   265,    -1,   264,    -1,   267,    -1,   269,
      -1,   268,    -1,   270,    -1,     4,    -1,    37,    -1,    38,
      -1,    26,    -1,   114,    -1,   115,    -1,    94,   269,   306,
     270,     6,    -1,    95,   269,   310,   270,     6,    -1,   364,
       6,    -1,   102,   301,   382,   276,   359,   302,     6,    -1,
     104,   301,   382,   276,   382,   302,     6,    -1,   391,   299,
     372,     6,    -1,   391,   300,     6,    -1,   391,   301,   302,
     299,   372,     6,    -1,   391,   301,   271,   376,   272,   302,
     299,   372,     6,    -1,   391,   269,   359,   270,   299,   359,
       6,    -1,   391,   269,   359,   270,   300,     6,    -1,   391,
     267,   359,   268,   299,   359,     6,    -1,   391,   267,   359,
     268,   300,     6,    -1,   391,     7,   382,     6,    -1,   391,
     301,   302,     7,    50,   301,   302,     6,    -1,   391,   301,
     302,     7,    50,   301,   386,   302,     6,    -1,   391,   301,
     302,   243,    50,   301,   386,   302,     6,    -1,   391,   273,
     303,     7,   382,     6,    -1,   391,   269,   359,   270,   273,
     303,     7,   382,     6,    -1,   391,   273,   303,   299,   359,
       6,    -1,   391,   269,   359,   270,   273,   303,   299,   359,
       6,    -1,   391,   273,   303,   300,     6,    -1,   391,   269,
     359,   270,   273,   303,   300,     6,    -1,   391,   273,   200,
     273,   303,     7,   378,     6,    -1,   391,   269,   359,   270,
     273,   200,   273,   303,     7,   378,     6,    -1,   391,   273,
     201,     7,   379,     6,    -1,   391,   269,   359,   270,   273,
     201,     7,   379,     6,    -1,   391,   211,     7,   372,     6,
      -1,   211,   269,   359,   270,     7,   303,     6,    -1,   211,
     269,   359,   270,   273,   303,     7,   359,     6,    -1,   211,
     269,   359,   270,   273,   303,     7,   382,     6,    -1,   211,
     269,   359,   270,   273,   303,     7,   373,     6,    -1,   211,
     269,   359,   270,   273,   303,     6,    -1,   150,   267,     4,
     268,   273,   303,     7,   359,     6,    -1,   150,   267,     4,
     268,   273,   303,     7,   382,     6,    -1,    -1,   276,    -1,
      -1,   306,   305,   391,    -1,   306,   305,   391,     7,   359,
      -1,    -1,   306,   305,   391,     7,   271,   372,   307,   312,
     272,    -1,    -1,   306,   305,   391,   301,   302,     7,   271,
     372,   308,   312,   272,    -1,   306,   305,   391,     7,   382,
      -1,    -1,   306,   305,   391,     7,   271,   382,   309,   316,
     272,    -1,    -1,   310,   305,   381,    -1,   359,     7,   382,
      -1,   311,   276,   359,     7,   382,    -1,   375,     7,   391,
     267,   268,    -1,    -1,   276,   314,    -1,    -1,   314,    -1,
     315,    -1,   314,   276,   315,    -1,     4,   372,    -1,    37,
     359,    -1,    38,   359,    -1,    26,   359,    -1,     4,    -1,
       4,   271,   311,   272,    -1,     4,   382,    -1,     4,   385,
      -1,    -1,   276,   317,    -1,   318,    -1,   317,   276,   318,
      -1,     4,   359,    -1,     4,   382,    -1,   215,   382,    -1,
       4,   387,    -1,     4,   385,    -1,   359,    -1,   382,    -1,
     382,   276,   359,    -1,    -1,   203,   109,   271,   359,   272,
      -1,   149,   105,   271,   376,   272,    -1,   149,   124,   271,
     376,   272,    -1,    -1,   142,   369,    -1,    -1,   149,   153,
      -1,   105,   267,   359,   268,     7,   369,     6,    -1,   108,
     267,   359,   268,     7,   372,     6,    -1,   112,   267,   359,
     268,     7,   372,     6,    -1,   146,   112,   267,   359,   268,
       7,   372,   149,   359,     6,    -1,   146,   195,   267,   359,
     268,     7,   372,   149,   359,     6,    -1,   106,   267,   359,
     268,     7,   372,   321,     6,    -1,   107,   267,   359,   268,
       7,   372,   321,     6,    -1,   195,   267,   359,   268,     7,
     372,     6,    -1,   196,   267,   359,   268,     7,   372,     6,
      -1,   197,   267,   359,   268,     7,   372,   199,   372,   198,
     359,     6,    -1,   123,   267,   359,   268,     7,   372,     6,
      -1,   108,     4,   267,   359,   268,     7,   372,     6,    -1,
     142,   111,   267,   359,   268,     7,   372,     6,    -1,   111,
     267,   359,   268,     7,   372,   320,     6,    -1,   143,   111,
     267,   359,   268,     7,   372,   320,     6,    -1,   195,   111,
     267,   359,   268,     7,   372,     6,    -1,   196,   111,   267,
     359,   268,     7,   372,     6,    -1,    13,    14,     6,    -1,
      14,   111,   359,     6,    -1,   129,   111,   267,   359,   268,
       7,     5,     5,     5,     6,    -1,   109,   267,   359,   268,
       7,   372,     6,    -1,   110,   267,   359,   268,     7,   372,
       6,    -1,   114,   267,   359,   268,     7,   372,     6,    -1,
     117,   267,   359,   268,     7,   372,     6,    -1,   121,   267,
     359,   268,     7,   372,     6,    -1,   122,   267,   359,   268,
       7,   372,     6,    -1,   115,   267,   359,   268,     7,   372,
       6,    -1,   116,   267,   359,   268,     7,   372,     6,    -1,
     139,   267,   359,   268,     7,   372,     6,    -1,   166,   267,
     359,   268,     7,   372,     6,    -1,   111,     4,   267,   359,
     268,     7,   372,   322,     6,    -1,   113,   267,   359,   268,
       7,   372,     6,    -1,   138,   267,   359,   268,     7,   372,
       6,    -1,   143,   138,   267,   359,   268,     7,   372,     6,
      -1,   146,   326,   267,   359,   268,     7,   372,     6,    -1,
     146,   326,   267,   359,   268,     7,   372,     4,   271,   371,
     272,     6,    -1,    -1,   145,   325,   324,   267,   319,   268,
     299,   372,     6,    -1,   105,    -1,   108,    -1,   111,    -1,
     113,    -1,   124,   271,   359,   272,    -1,   108,    -1,   111,
      -1,   113,    -1,   124,   271,   359,   272,    -1,   108,    -1,
     111,    -1,   124,   271,   359,   272,    -1,   105,    -1,   108,
      -1,   111,    -1,   124,   271,   359,   272,    -1,   155,   369,
     271,   330,   272,    -1,   154,   271,   369,   276,   369,   276,
     359,   272,   271,   330,   272,    -1,   156,   369,   271,   330,
     272,    -1,   157,   271,   369,   276,   359,   272,   271,   330,
     272,    -1,   157,   271,   369,   276,   369,   272,   271,   330,
     272,    -1,   159,   271,   376,   272,   271,   330,   272,    -1,
     160,   271,   376,   272,   271,   330,   272,    -1,     4,   271,
     330,   272,    -1,   175,   108,   271,   376,   272,   111,   271,
     359,   272,    -1,   169,   108,   271,   359,   272,   105,   271,
     376,   272,     6,    -1,   169,   108,   267,   359,   268,   271,
     376,   272,     6,    -1,   331,    -1,   329,    -1,    -1,   331,
     323,    -1,   331,   325,   271,   376,   272,     6,    -1,   331,
     145,   325,   271,   376,   272,     6,    -1,   331,   145,   325,
     271,   377,   272,     6,    -1,   331,   148,   325,   271,   376,
     272,     6,    -1,   331,   325,   271,     8,   272,     6,    -1,
     331,   145,   325,   271,     8,   272,     6,    -1,   170,   271,
     331,   272,    -1,   152,   170,   271,   331,   272,    -1,   170,
       4,   271,   331,   272,    -1,   170,   211,   269,   359,   270,
       6,    -1,   170,     4,   269,   359,   270,     6,    -1,   170,
     391,     6,    -1,   170,     4,     4,     6,    -1,   170,    97,
       6,    -1,   200,   378,   271,   331,   272,    -1,   152,   200,
     378,   271,   331,   272,    -1,   236,   359,   271,   331,   272,
      -1,   216,   271,     8,   272,    -1,   216,     5,     6,    -1,
     217,   271,     8,   272,    -1,   217,     5,     6,    -1,   216,
     271,   331,   272,    -1,   152,   216,   271,   331,   272,    -1,
     217,   271,   331,   272,    -1,   152,   217,   271,   331,   272,
      -1,   391,   382,     6,    -1,    81,   267,   388,   268,     6,
      -1,   391,   391,   269,   359,   270,   381,     6,    -1,   391,
     391,   391,   269,   359,   270,     6,    -1,   391,   359,     6,
      -1,   239,     6,    -1,   150,   267,     4,   268,   273,     4,
       6,    -1,   194,     4,     6,    -1,   209,     6,    -1,   209,
     359,     6,    -1,   210,     6,    -1,    75,     6,    -1,    76,
       6,    -1,    68,     6,    -1,    68,   271,   359,   276,   359,
     276,   359,   276,   359,   276,   359,   276,   359,   272,     6,
      -1,    69,     6,    -1,    70,     6,    -1,    86,   271,   359,
     276,   359,   272,     6,    -1,    86,     6,    -1,    88,   271,
     359,   276,   359,   276,   359,   272,     6,    -1,    88,   271,
     359,   276,   359,   276,   359,   276,   359,   272,     6,    -1,
      87,     6,    -1,    87,   271,   331,   272,    -1,    89,     6,
      -1,    90,     6,    -1,    91,     6,    -1,    92,     6,    -1,
     131,     6,    -1,   132,     6,    -1,   134,   271,   376,   272,
       6,    -1,   134,   271,   376,   272,   271,   330,   272,     6,
      -1,   214,   267,   271,   376,   272,   276,   382,   276,   382,
     268,     6,    -1,   202,   267,   359,     8,   359,   268,    -1,
     202,   267,   359,     8,   359,     8,   359,   268,    -1,   202,
       4,   203,   271,   359,     8,   359,   272,    -1,   202,     4,
     203,   271,   359,     8,   359,     8,   359,   272,    -1,   204,
      -1,   215,     4,    -1,   215,   382,    -1,   212,    -1,   213,
     391,     6,    -1,   213,   382,     6,    -1,   205,   267,   359,
     268,    -1,   206,   267,   359,   268,    -1,   207,    -1,   208,
      -1,   158,   369,   271,   331,   272,    -1,   158,   271,   369,
     276,   369,   276,   359,   272,   271,   331,   272,    -1,   158,
     271,   369,   276,   369,   276,   369,   276,   359,   272,   271,
     331,   272,    -1,    -1,   158,   369,   271,   331,   340,   344,
     272,    -1,    -1,   158,   271,   369,   276,   369,   276,   359,
     272,   271,   331,   341,   344,   272,    -1,    -1,   158,   271,
     369,   276,   369,   276,   369,   276,   359,   272,   271,   331,
     342,   344,   272,    -1,    -1,   158,   271,   331,   343,   344,
     272,    -1,   158,   271,   331,   272,   149,   123,   271,   359,
     272,    -1,   138,   372,    -1,   143,   138,   372,    -1,   140,
     271,   376,   272,   271,   376,   272,   271,   376,   272,    -1,
     141,   271,   376,   272,   271,   376,   272,   271,   376,   272,
     271,   376,   272,    -1,   345,    -1,   344,   345,    -1,   180,
     271,   359,   272,     6,    -1,   180,   271,   372,   276,   372,
     272,     6,    -1,   181,     6,    -1,   167,     6,    -1,   167,
     359,     6,    -1,   186,     6,    -1,   186,   188,     6,    -1,
     187,     6,    -1,   187,   188,     6,    -1,   182,   267,   359,
     268,     7,   372,   149,   359,     6,    -1,   149,     4,   269,
     359,   270,     6,    -1,   161,    -1,   162,    -1,   163,    -1,
     164,    -1,   165,    -1,    -1,   170,     6,    -1,   152,   170,
       6,    -1,   170,   359,     6,    -1,   152,   170,   359,     6,
      -1,   346,   271,   331,   347,   272,   271,   331,   347,   272,
      -1,   120,   267,   381,   268,    -1,    88,   271,   331,   272,
     271,   359,   272,    -1,    88,   271,   331,   272,   271,   359,
     276,   359,   272,    -1,   120,   267,   381,   276,   359,   268,
      -1,   120,   267,   381,   276,   359,   276,   359,   268,    -1,
     120,   267,   381,   276,   359,   276,   359,   276,   359,   268,
      -1,   346,   267,   359,   268,     7,   271,   331,   347,   272,
     271,   331,   347,   272,     6,    -1,    -1,   149,     4,   359,
      -1,    -1,     4,    -1,    -1,     7,   372,    -1,    -1,     7,
     359,    -1,    -1,   159,   372,    -1,   178,   374,     7,   359,
       6,    -1,   127,   128,   374,     7,   359,     6,    -1,   144,
     108,   374,     7,   359,   350,     6,    -1,   144,   111,   374,
     352,   351,     6,    -1,   144,   113,   374,   352,     6,    -1,
     189,   374,     6,    -1,   103,   325,   267,   359,   276,   359,
     268,     6,    -1,   224,   325,   267,   359,   268,     6,    -1,
     176,   111,   271,   376,   272,     7,   359,     6,    -1,   179,
     111,   271,   376,   272,     7,   359,     6,    -1,   167,   111,
     374,   353,     6,    -1,   167,   113,   374,     6,    -1,   168,
     111,   374,     7,   359,     6,    -1,   147,   108,   271,   376,
     272,     7,   271,   376,   272,   354,     6,    -1,   147,   111,
     271,   376,   272,     7,   271,   376,   272,   354,     6,    -1,
     147,   108,   271,   376,   272,     7,   271,   376,   272,   154,
     271,   369,   276,   369,   276,   359,   272,     6,    -1,   147,
     111,   271,   376,   272,     7,   271,   376,   272,   154,   271,
     369,   276,   369,   276,   359,   272,     6,    -1,   147,   108,
     271,   376,   272,     7,   271,   376,   272,   155,   369,     6,
      -1,   147,   111,   271,   376,   272,     7,   271,   376,   272,
     155,   369,     6,    -1,   147,   111,   359,   271,   376,   272,
       7,   359,   271,   376,   272,     6,    -1,   325,   271,   376,
     272,   203,   325,   271,   359,   272,     6,    -1,   177,   327,
     374,     6,    -1,   135,   328,   374,     6,    -1,   136,   113,
     372,     6,    -1,   151,   108,   372,     6,    -1,   146,   326,
     372,     6,    -1,   146,   326,   372,   176,   359,     6,    -1,
     171,     6,    -1,   171,     4,     6,    -1,   171,   105,   271,
     376,   272,     6,    -1,   172,   271,   331,   272,   271,   359,
     272,     6,    -1,   172,   271,   331,   272,     6,    -1,   173,
     271,   331,   272,     6,    -1,   173,   271,   331,   272,   271,
     359,   272,     6,    -1,   174,   271,   331,   272,   271,   381,
     272,     6,    -1,   174,   271,   331,   272,   271,   381,   276,
     376,   272,     6,    -1,   172,     6,    -1,   225,    -1,   226,
      -1,   227,    -1,   357,     6,    -1,   357,   271,   372,   272,
       6,    -1,   357,   271,   372,   276,   372,   272,     6,    -1,
     357,   267,   372,   268,   271,   372,   276,   372,   272,     6,
      -1,   360,    -1,   267,   359,   268,    -1,   256,   359,    -1,
     255,   359,    -1,   262,   359,    -1,   359,   256,   359,    -1,
     359,   255,   359,    -1,   359,   257,   359,    -1,   359,   258,
     359,    -1,   359,   260,   359,    -1,   359,   261,   359,    -1,
     359,   259,   359,    -1,   359,   266,   359,    -1,   359,   249,
     359,    -1,   359,   250,   359,    -1,   359,   254,   359,    -1,
     359,   253,   359,    -1,   359,   248,   359,    -1,   359,   247,
     359,    -1,   359,   246,   359,    -1,   359,   245,   359,    -1,
     359,   251,   359,    -1,   359,   252,   359,    -1,   359,   244,
     359,     8,   359,    -1,    26,   301,   359,   302,    -1,    16,
     301,   359,   302,    -1,    17,   301,   359,   302,    -1,    18,
     301,   359,   302,    -1,    19,   301,   359,   302,    -1,    20,
     301,   359,   302,    -1,    21,   301,   359,   302,    -1,    22,
     301,   359,   302,    -1,    23,   301,   359,   302,    -1,    24,
     301,   359,   302,    -1,    27,   301,   359,   302,    -1,    28,
     301,   359,   276,   359,   302,    -1,    29,   301,   359,   302,
      -1,    30,   301,   359,   302,    -1,    31,   301,   359,   302,
      -1,    32,   301,   359,   302,    -1,    33,   301,   359,   302,
      -1,    34,   301,   359,   302,    -1,    35,   301,   359,   302,
      -1,    36,   301,   359,   302,    -1,    39,   301,   359,   276,
     359,   302,    -1,    40,   301,   359,   276,   359,   302,    -1,
      41,   301,   359,   276,   359,   302,    -1,    25,   301,   359,
     302,    -1,    38,   301,   359,   276,   359,   302,    -1,    37,
     301,   359,   276,   359,   302,    -1,     3,    -1,    10,    -1,
      15,    -1,    11,    -1,    12,    -1,   232,    -1,   233,    -1,
     234,    -1,    83,    -1,    84,    -1,    85,    -1,    -1,    96,
     301,   359,   361,   312,   302,    -1,   364,    -1,   222,   301,
     381,   302,    -1,   222,   301,   381,   276,   359,   302,    -1,
     366,    -1,   391,   269,   359,   270,    -1,   391,   267,   359,
     268,    -1,   228,   267,   366,   268,    -1,   228,   267,   366,
     273,   303,   268,    -1,   230,   267,   366,   362,   268,    -1,
     230,   267,   366,   273,   303,   362,   268,    -1,   230,   267,
     366,   301,   359,   302,   362,   268,    -1,   230,   267,   366,
     273,   303,   301,   359,   302,   362,   268,    -1,   229,   267,
     382,   268,    -1,   274,   391,   301,   302,    -1,   274,   366,
     273,   303,   301,   302,    -1,    99,   301,   391,   302,    -1,
      99,   301,   302,    -1,   391,   300,    -1,   391,   269,   359,
     270,   300,    -1,   391,   267,   359,   268,   300,    -1,   391,
     273,   303,    -1,   391,     9,   391,   273,   303,    -1,   391,
     273,   303,   267,   359,   268,    -1,   391,     9,   391,   273,
     303,   267,   359,   268,    -1,   391,   273,   303,   269,   359,
     270,    -1,   391,     9,   391,   273,   303,   269,   359,   270,
      -1,   391,   269,   359,   270,   273,   303,    -1,   391,   273,
     303,   300,    -1,   391,   269,   359,   270,   273,   303,   300,
      -1,   218,   267,   381,   276,   359,   268,    -1,    60,   267,
     372,   276,   372,   268,    -1,    61,   301,   381,   276,   381,
     302,    -1,    59,   301,   381,   302,    -1,    62,   301,   381,
     276,   381,   302,    -1,    67,   267,   388,   268,    -1,    -1,
     276,   359,    -1,    -1,   276,   381,    -1,    -1,    97,   366,
     368,   365,   269,   313,   270,    -1,   391,    -1,   391,     9,
     391,    -1,   100,    -1,   100,   359,    -1,    -1,   267,   367,
     268,    -1,   370,    -1,   256,   369,    -1,   255,   369,    -1,
     369,   256,   369,    -1,   369,   255,   369,    -1,   271,   359,
     276,   359,   276,   359,   276,   359,   276,   359,   272,    -1,
     271,   359,   276,   359,   276,   359,   276,   359,   272,    -1,
     271,   359,   276,   359,   276,   359,   272,    -1,   267,   359,
     276,   359,   276,   359,   268,    -1,   372,    -1,   371,   276,
     372,    -1,   359,    -1,   375,    -1,   271,   272,    -1,   271,
     376,   272,    -1,   256,   271,   376,   272,    -1,   359,   257,
     271,   376,   272,    -1,   271,   272,    -1,   271,   376,   272,
      -1,   256,   271,   376,   272,    -1,   372,    -1,   271,     8,
     272,    -1,     5,    -1,   256,   375,    -1,   359,   257,   375,
      -1,   359,     8,   359,    -1,   359,     8,   359,     8,   359,
      -1,   105,   271,   359,   272,    -1,   105,   271,     8,   272,
      -1,   105,     5,    -1,   326,   271,     8,   272,    -1,   326,
       5,    -1,   145,   325,   374,    -1,   145,   325,   271,   377,
     272,    -1,   148,   325,   372,    -1,   325,   203,    68,   372,
      -1,    68,   325,   271,   376,   272,    -1,    77,   326,   271,
     359,   272,    -1,    78,   326,   271,   359,   272,    -1,    79,
     326,   271,   359,   272,    -1,   129,    68,   327,   271,   359,
     272,    -1,   125,   111,   271,   359,   272,   129,   271,   359,
     276,   359,   272,    -1,   126,   111,   271,   359,   272,   129,
     271,   359,   276,   359,   272,    -1,   126,   108,   271,   359,
     272,   129,   271,   359,   272,    -1,   129,   105,   271,   359,
     272,   203,   111,   271,   359,   272,    -1,   200,   326,   271,
     359,   272,    -1,   329,    -1,   339,    -1,   348,    -1,   391,
     301,   302,    -1,   391,   273,   303,   301,   302,    -1,   391,
       9,   391,   273,   303,   301,   302,    -1,    42,   269,   391,
     270,    -1,    42,   269,   375,   270,    -1,    42,   267,   375,
     268,    -1,    42,   301,   271,   376,   272,   302,    -1,   391,
     301,   271,   376,   272,   302,    -1,    43,   301,   359,   276,
     359,   276,   359,   302,    -1,    44,   301,   359,   276,   359,
     276,   359,   302,    -1,    45,   301,   381,   302,    -1,    46,
     301,   359,   276,   359,   276,   359,   276,   359,   276,   359,
     276,   359,   302,    -1,   223,   301,   375,   302,    -1,    33,
     301,   375,   302,    -1,   359,    -1,   375,    -1,   376,   276,
     359,    -1,   376,   276,   375,    -1,   382,    -1,   377,   276,
     382,    -1,   271,   359,   276,   359,   276,   359,   276,   359,
     272,    -1,   271,   359,   276,   359,   276,   359,   272,    -1,
     391,    -1,     4,   273,   200,   273,     4,    -1,   271,   380,
     272,    -1,   391,   269,   359,   270,   273,   201,    -1,   378,
      -1,   380,   276,   378,    -1,   382,    -1,   391,    -1,   391,
     269,   359,   270,    -1,   391,   267,   359,   268,    -1,   391,
     273,   303,    -1,   391,     9,   391,   273,   303,    -1,   391,
     273,   303,   267,   359,   268,    -1,   391,     9,   391,   273,
     303,   267,   359,   268,    -1,   391,   269,   359,   270,   273,
       4,    -1,   325,   271,   359,   272,    -1,   145,   325,   271,
     359,   272,    -1,     5,    -1,   237,   269,   391,   270,    -1,
      71,    -1,   235,    -1,    80,    -1,    82,    -1,   220,   267,
     381,   268,    -1,   219,   267,   381,   276,   381,   268,    -1,
     221,   301,   381,   302,    -1,   221,   301,   381,   276,   381,
     302,    -1,   231,   267,   366,   363,   268,    -1,   231,   267,
     366,   273,   303,   363,   268,    -1,    52,   301,   388,   302,
      -1,    53,   267,   381,   268,    -1,    54,   267,   381,   268,
      -1,    55,   267,   381,   276,   381,   276,   381,   268,    -1,
      50,   301,   388,   302,    -1,    64,   301,   381,   302,    -1,
      65,   301,   381,   302,    -1,    66,   301,   381,   302,    -1,
      63,   301,   359,   276,   381,   276,   381,   302,    -1,    58,
     301,   381,   276,   359,   276,   359,   302,    -1,    58,   301,
     381,   276,   359,   302,    -1,    51,   301,   381,   302,    -1,
      51,   301,   381,   276,   376,   302,    -1,    72,   301,   381,
     302,    -1,    73,    -1,    74,    -1,    57,   301,   381,   302,
      -1,    56,   301,   381,   302,    -1,    -1,   101,   301,   382,
     383,   316,   302,    -1,    98,   301,   384,   302,    -1,   274,
     359,    -1,   391,     9,   274,   359,    -1,    50,   301,   387,
     302,    -1,   388,    -1,   387,    -1,   271,   388,   272,    -1,
     381,    -1,   389,    -1,   388,   276,   381,    -1,   388,   276,
     389,    -1,   391,   267,   268,    -1,   391,   273,   303,   267,
     268,    -1,   391,     9,   391,   273,   303,   267,   268,    -1,
       4,   275,   271,   359,   272,    -1,   390,   275,   271,   359,
     272,    -1,   238,   269,   381,   270,   275,   271,   359,   272,
      -1,     4,    -1,   390,    -1,   238,   269,   381,   270,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   287,   287,   288,   293,   295,   299,   300,   301,   302,
     336,   340,   341,   342,   343,   344,   345,   347,   348,   349,
     350,   351,   352,   353,   354,   355,   356,   357,   358,   359,
     363,   367,   374,   379,   384,   389,   403,   416,   429,   442,
     470,   484,   497,   510,   529,   534,   535,   536,   537,   538,
     539,   543,   545,   550,   552,   558,   577,   557,   590,   595,
     604,   603,   616,   621,   630,   629,   642,   659,   682,   681,
     699,   700,   701,   702,   703,   707,   708,   714,   714,   716,
     716,   721,   722,   723,   724,   725,   726,   732,   733,   734,
     735,   740,   746,   807,   822,   850,   860,   865,   873,   878,
     886,   895,   900,   912,   929,   935,   944,   962,   980,   989,
    1001,  1006,  1014,  1034,  1057,  1077,  1085,  1102,  1120,  1158,
    1179,  1191,  1205,  1205,  1207,  1209,  1218,  1228,  1227,  1248,
    1247,  1265,  1275,  1274,  1288,  1290,  1298,  1304,  1309,  1336,
    1338,  1341,  1343,  1347,  1348,  1352,  1364,  1368,  1372,  1376,
    1389,  1403,  1411,  1424,  1426,  1430,  1431,  1436,  1444,  1453,
    1461,  1475,  1493,  1497,  1508,  1517,  1520,  1526,  1530,  1542,
    1545,  1552,  1555,  1561,  1584,  1600,  1616,  1633,  1650,  1687,
    1731,  1747,  1763,  1795,  1811,  1828,  1844,  1894,  1912,  1933,
    1954,  1960,  1966,  1973,  2014,  2029,  2061,  2095,  2128,  2163,
    2198,  2233,  2257,  2283,  2300,  2316,  2334,  2352,  2364,  2378,
    2377,  2407,  2409,  2411,  2413,  2415,  2423,  2425,  2427,  2429,
    2437,  2439,  2441,  2449,  2451,  2453,  2455,  2465,  2487,  2510,
    2533,  2556,  2579,  2606,  2632,  2682,  2703,  2724,  2750,  2751,
    2756,  2759,  2763,  2780,  2800,  2820,  2840,  2859,  2886,  2919,
    2952,  2964,  2970,  2985,  3016,  3028,  3037,  3044,  3056,  3076,
    3080,  3085,  3089,  3094,  3101,  3108,  3115,  3127,  3203,  3221,
    3246,  3261,  3312,  3318,  3330,  3362,  3366,  3370,  3375,  3383,
    3388,  3399,  3404,  3410,  3418,  3429,  3437,  3441,  3445,  3449,
    3456,  3460,  3464,  3468,  3472,  3485,  3495,  3515,  3541,  3557,
    3574,  3591,  3613,  3635,  3670,  3678,  3686,  3692,  3699,  3706,
    3726,  3752,  3764,  3775,  3793,  3811,  3830,  3829,  3854,  3853,
    3880,  3879,  3904,  3903,  3926,  3942,  3959,  3976,  4013,  4041,
    4044,  4050,  4062,  4082,  4086,  4090,  4094,  4098,  4102,  4106,
    4110,  4119,  4132,  4133,  4134,  4135,  4136,  4140,  4141,  4142,
    4143,  4144,  4147,  4190,  4217,  4223,  4229,  4235,  4241,  4250,
    4291,  4294,  4322,  4325,  4342,  4345,  4351,  4354,  4361,  4364,
    4371,  4394,  4413,  4455,  4501,  4542,  4568,  4575,  4586,  4604,
    4622,  4653,  4680,  4707,  4739,  4767,  4793,  4819,  4845,  4871,
    4893,  4905,  4954,  5009,  5025,  5037,  5043,  5055,  5062,  5077,
    5086,  5108,  5140,  5145,  5150,  5156,  5164,  5193,  5194,  5195,
    5199,  5205,  5217,  5235,  5263,  5264,  5265,  5266,  5267,  5268,
    5269,  5270,  5271,  5278,  5279,  5280,  5281,  5282,  5283,  5284,
    5285,  5286,  5287,  5288,  5289,  5290,  5291,  5292,  5293,  5294,
    5295,  5296,  5297,  5298,  5299,  5300,  5301,  5302,  5303,  5304,
    5305,  5306,  5307,  5308,  5309,  5310,  5311,  5312,  5313,  5314,
    5315,  5316,  5317,  5318,  5327,  5328,  5329,  5330,  5331,  5332,
    5333,  5334,  5335,  5336,  5337,  5342,  5341,  5349,  5353,  5358,
    5363,  5367,  5372,  5377,  5381,  5385,  5389,  5393,  5397,  5401,
    5407,  5422,  5426,  5432,  5437,  5456,  5476,  5497,  5501,  5505,
    5509,  5513,  5517,  5521,  5526,  5536,  5546,  5551,  5562,  5571,
    5576,  5581,  5609,  5610,  5616,  5617,  5623,  5622,  5645,  5647,
    5652,  5654,  5660,  5661,  5666,  5670,  5674,  5678,  5682,  5689,
    5693,  5697,  5701,  5708,  5713,  5720,  5725,  5729,  5733,  5737,
    5745,  5756,  5760,  5764,  5775,  5779,  5783,  5797,  5805,  5813,
    5820,  5830,  5853,  5858,  5864,  5869,  5875,  5886,  5892,  5898,
    5912,  5918,  5930,  5944,  5957,  5988,  6012,  6033,  6053,  6074,
    6091,  6101,  6111,  6121,  6133,  6137,  6142,  6154,  6158,  6162,
    6166,  6184,  6192,  6200,  6229,  6239,  6255,  6266,  6271,  6275,
    6279,  6291,  6296,  6303,  6307,  6319,  6336,  6346,  6350,  6365,
    6370,  6377,  6381,  6386,  6400,  6414,  6418,  6422,  6426,  6430,
    6438,  6444,  6453,  6457,  6461,  6469,  6475,  6481,  6485,  6492,
    6500,  6507,  6516,  6520,  6524,  6539,  6553,  6567,  6579,  6595,
    6604,  6613,  6623,  6634,  6642,  6650,  6654,  6672,  6679,  6685,
    6691,  6698,  6706,  6705,  6715,  6739,  6741,  6747,  6752,  6754,
    6759,  6764,  6769,  6771,  6775,  6787,  6801,  6805,  6812,  6820,
    6828,  6839,  6841,  6844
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
  "tRecognizeShapes", "tFilterShapes", "tIntersect", "tMeshAlgorithm",
  "tReverseMesh", "tMeshSize", "tMeshSizeFromBoundary", "tLayers",
  "tScaleLast", "tHole", "tAlias", "tAliasWithOptions", "tCopyOptions",
  "tQuadTriAddVerts", "tQuadTriNoNewVerts", "tRecombLaterals",
  "tTransfQuadTri", "tText2D", "tText3D", "tInterpolationScheme", "tTime",
  "tCombine", "tBSpline", "tBezier", "tNurbs", "tNurbsOrder",
  "tNurbsKnots", "tColor", "tColorTable", "tFor", "tIn", "tEndFor", "tIf",
  "tElseIf", "tElse", "tEndIf", "tExit", "tAbort", "tField", "tReturn",
  "tCall", "tSlide", "tMacro", "tShow", "tHide", "tGetValue",
  "tGetStringValue", "tGetEnv", "tGetString", "tGetNumber", "tUnique",
  "tSetMaxTag", "tHomology", "tCohomology", "tBetti", "tExists",
  "tFileExists", "tGetForced", "tGetForcedStr", "tGMSH_MAJOR_VERSION",
  "tGMSH_MINOR_VERSION", "tGMSH_PATCH_VERSION", "tGmshExecutableName",
  "tSetPartition", "tNameToString", "tStringToName", "tUnsplitWindow",
  "tAFFECTDIVIDE", "tAFFECTTIMES", "tAFFECTMINUS", "tAFFECTPLUS", "'?'",
  "tOR", "tAND", "tNOTEQUAL", "tEQUAL", "'<'", "'>'", "tGREATERGREATER",
  "tLESSLESS", "tGREATEROREQUAL", "tLESSOREQUAL", "'+'", "'-'", "'*'",
  "'/'", "'%'", "'|'", "'&'", "'!'", "UNARYPREC", "tMINUSMINUS",
  "tPLUSPLUS", "'^'", "'('", "')'", "'['", "']'", "'{'", "'}'", "'.'",
  "'#'", "'~'", "','", "$accept", "All", "GeoFormatItems", "GeoFormatItem",
  "SendToFile", "Printf", "View", "Views", "ElementCoords",
  "ElementValues", "Element", "@1", "@2", "Text2DValues", "Text2D", "@3",
  "Text3DValues", "Text3D", "@4", "InterpolationMatrix", "Time", "@5",
  "NumericAffectation", "NumericIncrement", "LP", "RP", "tSTRING_Reserved",
  "Affectation", "Comma", "DefineConstants", "@6", "@7", "@8",
  "UndefineConstants", "Enumeration", "FloatParameterOptionsOrNone",
  "FloatParameterOptionsOrNone_NoComma", "FloatParameterOptions",
  "FloatParameterOption", "CharParameterOptionsOrNone",
  "CharParameterOptions", "CharParameterOption",
  "PhysicalId_per_dim_entity", "SurfaceConstraints", "CircleOptions",
  "LoopOptions", "Shape", "@9", "GeoEntity", "GeoEntity123", "GeoEntity12",
  "GeoEntity012", "Transform", "MultipleShape", "ListOfShapes", "Delete",
  "Colorify", "SetPartition", "Visibility", "Command", "Slide", "Loop",
  "Extrude", "@10", "@11", "@12", "@13", "ExtrudeParameters",
  "ExtrudeParameter", "BooleanOperator", "BooleanOption", "Boolean",
  "BooleanShape", "TransfiniteType", "TransfiniteArrangement",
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
     495,   496,   497,   498,    63,   499,   500,   501,   502,    60,
      62,   503,   504,   505,   506,    43,    45,    42,    47,    37,
     124,    38,    33,   507,   508,   509,    94,    40,    41,    91,
      93,   123,   125,    46,    35,   126,    44
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint16 yyr1[] =
{
       0,   277,   278,   278,   279,   279,   280,   280,   280,   280,
     280,   280,   280,   280,   280,   280,   280,   280,   280,   280,
     280,   280,   280,   280,   280,   280,   280,   280,   280,   280,
     281,   281,   282,   282,   282,   282,   282,   282,   282,   282,
     283,   283,   283,   283,   284,   284,   284,   284,   284,   284,
     284,   285,   285,   286,   286,   288,   289,   287,   290,   290,
     292,   291,   293,   293,   295,   294,   296,   296,   298,   297,
     299,   299,   299,   299,   299,   300,   300,   301,   301,   302,
     302,   303,   303,   303,   303,   303,   303,   304,   304,   304,
     304,   304,   304,   304,   304,   304,   304,   304,   304,   304,
     304,   304,   304,   304,   304,   304,   304,   304,   304,   304,
     304,   304,   304,   304,   304,   304,   304,   304,   304,   304,
     304,   304,   305,   305,   306,   306,   306,   307,   306,   308,
     306,   306,   309,   306,   310,   310,   311,   311,   311,   312,
     312,   313,   313,   314,   314,   315,   315,   315,   315,   315,
     315,   315,   315,   316,   316,   317,   317,   318,   318,   318,
     318,   318,   319,   319,   319,   320,   320,   320,   320,   321,
     321,   322,   322,   323,   323,   323,   323,   323,   323,   323,
     323,   323,   323,   323,   323,   323,   323,   323,   323,   323,
     323,   323,   323,   323,   323,   323,   323,   323,   323,   323,
     323,   323,   323,   323,   323,   323,   323,   323,   323,   324,
     323,   325,   325,   325,   325,   325,   326,   326,   326,   326,
     327,   327,   327,   328,   328,   328,   328,   329,   329,   329,
     329,   329,   329,   329,   329,   329,   329,   329,   330,   330,
     331,   331,   331,   331,   331,   331,   331,   331,   332,   332,
     332,   332,   332,   332,   332,   332,   333,   333,   334,   335,
     335,   335,   335,   335,   335,   335,   335,   336,   336,   336,
     336,   336,   336,   336,   336,   336,   336,   336,   336,   336,
     336,   336,   336,   336,   336,   336,   336,   336,   336,   336,
     336,   336,   336,   336,   336,   336,   336,   336,   337,   338,
     338,   338,   338,   338,   338,   338,   338,   338,   338,   338,
     338,   338,   338,   339,   339,   339,   340,   339,   341,   339,
     342,   339,   343,   339,   339,   339,   339,   339,   339,   344,
     344,   345,   345,   345,   345,   345,   345,   345,   345,   345,
     345,   345,   346,   346,   346,   346,   346,   347,   347,   347,
     347,   347,   348,   348,   348,   348,   348,   348,   348,   349,
     350,   350,   351,   351,   352,   352,   353,   353,   354,   354,
     355,   355,   355,   355,   355,   355,   355,   355,   355,   355,
     355,   355,   355,   355,   355,   355,   355,   355,   355,   355,
     355,   355,   355,   355,   355,   355,   355,   356,   356,   356,
     356,   356,   356,   356,   356,   356,   356,   357,   357,   357,
     358,   358,   358,   358,   359,   359,   359,   359,   359,   359,
     359,   359,   359,   359,   359,   359,   359,   359,   359,   359,
     359,   359,   359,   359,   359,   359,   359,   359,   359,   359,
     359,   359,   359,   359,   359,   359,   359,   359,   359,   359,
     359,   359,   359,   359,   359,   359,   359,   359,   359,   359,
     359,   359,   359,   359,   360,   360,   360,   360,   360,   360,
     360,   360,   360,   360,   360,   361,   360,   360,   360,   360,
     360,   360,   360,   360,   360,   360,   360,   360,   360,   360,
     360,   360,   360,   360,   360,   360,   360,   360,   360,   360,
     360,   360,   360,   360,   360,   360,   360,   360,   360,   360,
     360,   360,   362,   362,   363,   363,   365,   364,   366,   366,
     367,   367,   368,   368,   369,   369,   369,   369,   369,   370,
     370,   370,   370,   371,   371,   372,   372,   372,   372,   372,
     372,   373,   373,   373,   374,   374,   374,   375,   375,   375,
     375,   375,   375,   375,   375,   375,   375,   375,   375,   375,
     375,   375,   375,   375,   375,   375,   375,   375,   375,   375,
     375,   375,   375,   375,   375,   375,   375,   375,   375,   375,
     375,   375,   375,   375,   375,   375,   375,   376,   376,   376,
     376,   377,   377,   378,   378,   378,   378,   379,   379,   380,
     380,   381,   381,   381,   381,   381,   381,   381,   381,   381,
     381,   381,   382,   382,   382,   382,   382,   382,   382,   382,
     382,   382,   382,   382,   382,   382,   382,   382,   382,   382,
     382,   382,   382,   382,   382,   382,   382,   382,   382,   382,
     382,   382,   383,   382,   382,   384,   384,   385,   386,   386,
     387,   388,   388,   388,   388,   389,   389,   389,   390,   390,
     390,   391,   391,   391
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     1,     2,     0,     2,     1,     1,     1,     5,
       1,     1,     2,     1,     2,     1,     1,     1,     2,     1,
       2,     1,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     5,     5,     5,     7,     7,     7,     7,     9,
       6,     6,     6,     8,     0,     2,     2,     2,     2,     2,
       2,     1,     3,     1,     3,     0,     0,    10,     1,     3,
       0,    13,     1,     3,     0,    15,     8,    14,     0,     6,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     5,     5,     2,
       7,     7,     4,     3,     6,     9,     7,     6,     7,     6,
       4,     8,     9,     9,     6,     9,     6,     9,     5,     8,
       8,    11,     6,     9,     5,     7,     9,     9,     9,     7,
       9,     9,     0,     1,     0,     3,     5,     0,     9,     0,
      11,     5,     0,     9,     0,     3,     3,     5,     5,     0,
       2,     0,     1,     1,     3,     2,     2,     2,     2,     1,
       4,     2,     2,     0,     2,     1,     3,     2,     2,     2,
       2,     2,     1,     1,     3,     0,     5,     5,     5,     0,
       2,     0,     2,     7,     7,     7,    10,    10,     8,     8,
       7,     7,    11,     7,     8,     8,     8,     9,     8,     8,
       3,     4,    10,     7,     7,     7,     7,     7,     7,     7,
       7,     7,     7,     9,     7,     7,     8,     8,    12,     0,
       9,     1,     1,     1,     1,     4,     1,     1,     1,     4,
       1,     1,     4,     1,     1,     1,     4,     5,    11,     5,
       9,     9,     7,     7,     4,     9,    10,     9,     1,     1,
       0,     2,     6,     7,     7,     7,     6,     7,     4,     5,
       5,     6,     6,     3,     4,     3,     5,     6,     5,     4,
       3,     4,     3,     4,     5,     4,     5,     3,     5,     7,
       7,     3,     2,     7,     3,     2,     3,     2,     2,     2,
       2,    15,     2,     2,     7,     2,     9,    11,     2,     4,
       2,     2,     2,     2,     2,     2,     5,     8,    11,     6,
       8,     8,    10,     1,     2,     2,     1,     3,     3,     4,
       4,     1,     1,     5,    11,    13,     0,     7,     0,    13,
       0,    15,     0,     6,     9,     2,     3,    10,    13,     1,
       2,     5,     7,     2,     2,     3,     2,     3,     2,     3,
       9,     6,     1,     1,     1,     1,     1,     0,     2,     3,
       3,     4,     9,     4,     7,     9,     6,     8,    10,    14,
       0,     3,     0,     1,     0,     2,     0,     2,     0,     2,
       5,     6,     7,     6,     5,     3,     8,     6,     8,     8,
       5,     4,     6,    11,    11,    18,    18,    12,    12,    12,
      10,     4,     4,     4,     4,     4,     6,     2,     3,     6,
       8,     5,     5,     8,     8,    10,     2,     1,     1,     1,
       2,     5,     7,    10,     1,     3,     2,     2,     2,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     5,     4,     4,
       4,     4,     4,     4,     4,     4,     4,     4,     4,     6,
       4,     4,     4,     4,     4,     4,     4,     4,     6,     6,
       6,     4,     6,     6,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     0,     6,     1,     4,     6,
       1,     4,     4,     4,     6,     5,     7,     8,    10,     4,
       4,     6,     4,     3,     2,     5,     5,     3,     5,     6,
       8,     6,     8,     6,     4,     7,     6,     6,     6,     4,
       6,     4,     0,     2,     0,     2,     0,     7,     1,     3,
       1,     2,     0,     3,     1,     2,     2,     3,     3,    11,
       9,     7,     7,     1,     3,     1,     1,     2,     3,     4,
       5,     2,     3,     4,     1,     3,     1,     2,     3,     3,
       5,     4,     4,     2,     4,     2,     3,     5,     3,     4,
       5,     5,     5,     5,     6,    11,    11,     9,    10,     5,
       1,     1,     1,     3,     5,     7,     4,     4,     4,     6,
       6,     8,     8,     4,    14,     4,     4,     1,     1,     3,
       3,     1,     3,     9,     7,     1,     5,     3,     6,     1,
       3,     1,     1,     4,     4,     3,     5,     6,     8,     6,
       4,     5,     1,     4,     1,     1,     1,     1,     4,     6,
       4,     6,     5,     7,     4,     4,     4,     8,     4,     4,
       4,     4,     8,     8,     6,     4,     6,     4,     1,     1,
       4,     4,     0,     6,     4,     2,     4,     4,     1,     1,
       3,     1,     1,     3,     3,     3,     5,     7,     5,     5,
       8,     1,     1,     4
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       0,     0,     0,     2,     3,     1,   661,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   211,     0,     0,   212,     0,     0,   213,     0,   214,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   342,   343,   344,
     345,   346,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   303,     0,     0,   311,
     312,     0,     0,     0,   306,     0,     0,     0,     0,     0,
       0,   407,   408,   409,     0,     0,     0,     5,     6,     7,
       8,    10,     0,    11,    13,    15,    16,    17,    28,    27,
      26,    19,     0,    21,    23,    24,    25,     0,    29,     0,
     662,     0,   240,     0,     0,     0,     0,     0,     0,   280,
       0,   282,   283,   278,   279,     0,   285,     0,   288,   240,
     240,   290,   291,   292,   293,   124,   134,   661,   522,   518,
      77,    78,     0,   211,   212,   213,   214,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,   295,     0,   223,   224,   225,     0,     0,     0,
       0,   464,   465,   467,   468,   466,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   472,   473,   474,     0,
       0,     0,   211,   216,   217,   218,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   469,   470,   471,     0,     0,     0,     0,     0,     0,
       0,     0,   570,   571,     0,   572,   535,   414,   477,   480,
     325,   536,   518,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   209,   216,   217,     0,   218,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   524,     0,     0,   240,     0,     0,
       0,     0,     0,     0,     0,     0,   661,     0,     0,   240,
       0,     0,   397,     0,   406,   240,   240,   240,     0,     0,
     220,   221,     0,     0,   546,     0,     0,   544,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     661,     0,     0,   595,     0,     0,     0,     0,   275,     0,
       0,     0,   518,   277,     0,   612,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   614,
       0,   638,   639,   616,   617,     0,     0,     0,     0,     0,
       0,   615,     0,     0,     0,     0,   304,   305,     0,   240,
       0,   240,     0,     0,     0,   272,     0,    12,    14,    18,
      20,     0,   240,    22,   410,     0,     0,    89,     0,    70,
       0,     0,    74,    73,    72,    71,    76,    75,    77,    78,
       0,     0,     0,     0,     0,     0,     0,   601,   518,     0,
     239,     0,   238,     0,   190,     0,     0,   601,   602,     0,
       0,     0,   651,     0,   652,   602,     0,     0,     0,     0,
     122,   122,     0,   516,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   587,   588,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    77,    78,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     240,     0,     0,   553,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   417,     0,   416,   547,   418,     0,   537,     0,     0,
     518,     0,   555,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    77,    78,     0,   494,     0,
       0,     0,     0,     0,     0,     0,   326,     0,   364,   364,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   240,     0,   240,   240,     0,   526,   525,     0,     0,
       0,     0,   240,   240,     0,     0,     0,     0,   322,     0,
     240,     0,     0,     0,   366,     0,     0,     0,     0,     0,
       0,   240,   255,     0,     0,   253,   398,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   375,   274,     0,     0,     0,     0,     0,     0,
       0,   240,     0,     0,     0,     0,     0,   416,   276,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   308,   307,     0,   260,
       0,     0,   262,     0,     0,     0,   240,     0,     0,     0,
     347,     0,     0,     0,     0,     0,     0,     0,     0,    81,
      84,    82,    83,    85,    86,     0,     0,     0,     0,    93,
      79,    80,     0,     0,     0,   271,    44,   267,     0,     0,
       0,     0,     0,   234,     0,     0,     0,     0,     0,   241,
       0,     0,   191,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     289,     0,     0,     0,   123,     0,     0,     0,   520,     0,
       0,   519,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     353,     0,     0,     0,     0,   215,     0,     0,     0,     0,
       0,     0,   392,   393,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   518,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     475,   493,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   556,   558,     0,     0,     0,     0,     0,     0,
     512,     0,   415,   538,     0,     0,     0,     0,   549,     0,
     434,   433,   432,   431,   427,   428,   435,   436,   430,   429,
     420,   419,     0,   421,   548,   422,   425,   423,   424,   426,
     519,     0,     0,   497,     0,   573,     0,     0,     0,     0,
       0,     0,     0,     0,   362,     0,     0,     0,     0,     0,
       0,   395,     0,     0,     0,     0,     0,   394,     0,   240,
       0,     0,     0,     0,     0,   528,   527,     0,     0,     0,
       0,     0,     0,     0,   316,     0,     0,     0,     0,     0,
     381,     0,     0,     0,   254,     0,     0,     0,   248,     0,
       0,     0,     0,     0,     0,     0,   391,   415,   545,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   309,   310,     0,   421,   519,   497,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   642,     0,
       0,     0,   514,     0,     0,   259,   263,   261,   265,     0,
       0,   663,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   100,     0,     0,   415,     0,     0,     0,    70,     0,
       0,    92,     0,    70,    71,     0,     0,     0,   519,     0,
       0,   497,     0,     0,     0,   209,     0,     0,     0,   658,
      32,    30,    31,     0,     0,     0,     0,     0,   605,    34,
       0,    33,     0,     0,   268,   653,   654,     0,   655,   605,
       0,     0,     0,    87,   125,    88,   135,   521,   523,   141,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   296,   240,   589,   590,   226,     9,
     439,   440,   441,   442,   443,   444,   445,   446,   447,   461,
     438,   448,     0,   450,   451,   452,   453,   454,   586,   455,
     456,   457,     0,     0,     0,     0,     0,   578,   577,   576,
       0,     0,     0,   583,     0,   509,     0,     0,     0,   511,
       0,     0,     0,     0,   139,   492,   552,   551,   219,     0,
       0,     0,     0,     0,     0,   591,     0,     0,     0,   478,
     585,   483,     0,   489,     0,     0,     0,     0,   539,     0,
       0,   490,   559,   554,     0,     0,     0,     0,   482,   481,
      77,    78,   504,     0,     0,     0,     0,     0,     0,     0,
     415,   360,   365,   363,     0,   374,     0,   162,   163,     0,
     219,     0,   415,     0,     0,     0,     0,     0,   249,     0,
     264,   266,     0,     0,     0,   227,   229,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   329,     0,
     313,     0,   240,   240,     0,   367,   380,     0,     0,     0,
       0,   250,     0,     0,   401,     0,   402,     0,     0,     0,
       0,   222,   370,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   256,     0,     0,     0,     0,     0,
       0,     0,   628,     0,   635,   624,   625,   626,     0,   641,
     640,     0,     0,   629,   630,   631,   637,   645,   644,     0,
     153,     0,   618,     0,   620,     0,     0,     0,   613,     0,
       0,   258,     0,     0,     0,     0,   348,     0,     0,     0,
     411,     0,   659,     0,   114,    70,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   108,     0,     0,
       0,     0,   610,    55,     0,     0,     0,    68,     0,    45,
      46,    47,    48,    49,    50,     0,   482,   481,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     604,   603,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   149,     0,     0,     0,     0,   142,   143,
       0,     0,     0,     0,   169,   169,     0,     0,     0,     0,
       0,   165,     0,     0,     0,     0,     0,     0,   356,     0,
       0,     0,     0,   371,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   560,
     561,   562,   563,     0,     0,     0,     0,     0,     0,     0,
     557,     0,   569,     0,     0,     0,   512,   513,     0,   485,
       0,     0,   550,   437,   540,   498,   496,     0,   495,     0,
       0,   574,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   373,     0,     0,     0,     0,     0,   396,     0,     0,
       0,    81,     0,   257,     0,     0,     0,     0,     0,     0,
       0,   334,     0,     0,   333,     0,   336,     0,   338,     0,
     323,   330,     0,     0,     0,     0,     0,   382,     0,     0,
     252,   251,   399,     0,     0,     0,     0,     0,     0,    41,
      42,     0,     0,     0,     0,     0,     0,   596,     0,     0,
       0,   299,   498,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   514,   515,   622,     0,   377,     0,
       0,   240,   349,     0,   350,   240,     0,     0,   611,     0,
      99,     0,     0,     0,     0,    97,     0,   599,     0,   112,
       0,   104,   106,     0,     0,     0,    94,     0,     0,     0,
       0,     0,    40,   498,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    35,    36,     0,
     606,     0,     0,    38,    37,     0,   606,   656,   284,   354,
       0,     0,     0,   126,   131,     0,     0,     0,   145,   151,
     152,   148,   146,   147,   517,     0,    90,     0,    91,   173,
       0,     0,     0,     0,   174,   193,   194,   171,     0,     0,
       0,   175,   204,   195,   199,   200,   196,     0,   197,   198,
     183,     0,     0,   449,   463,   462,   458,   459,   460,   579,
       0,     0,     0,   507,   508,   510,   140,   476,     0,     0,
       0,   564,     0,   592,   506,   479,   484,     0,     0,   512,
     205,   491,    77,    78,     0,   503,   499,   501,   580,   201,
       0,     0,     0,   165,     0,     0,   372,     0,   164,     0,
       0,     0,     0,     0,     0,   273,     0,     0,     0,     0,
     240,   240,     0,     0,   335,   535,     0,     0,   337,   339,
       0,     0,   317,   232,   233,   202,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   180,     0,   181,
       0,     0,     0,     0,     0,     0,   115,   119,     0,   636,
       0,     0,   634,     0,   646,     0,     0,   154,   155,   643,
     619,   621,     0,     0,     0,     0,   347,   351,   347,     0,
     412,    98,     0,     0,    70,     0,     0,    96,     0,   597,
       0,     0,     0,     0,     0,     0,   649,   648,     0,     0,
       0,     0,     0,   533,     0,     0,    81,   269,   499,   270,
       0,     0,     0,     0,     0,     0,   246,   242,     0,     0,
     609,   607,     0,     0,     0,     0,     0,   127,   132,     0,
       0,     0,   587,   588,   144,   376,   170,   178,   179,   184,
       0,     0,     0,     0,     0,   186,   357,     0,     0,   297,
       0,     0,     0,     0,     0,     0,     0,     0,   486,     0,
       0,     0,   575,   505,     0,     0,   185,     0,   206,   361,
       0,     0,     0,     0,   207,     0,     0,     0,     0,     0,
       0,   532,   531,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   400,   403,   404,     0,     0,
     378,   379,    43,   188,   189,     0,   594,     0,     0,   301,
     300,     0,     0,     0,     0,     0,     0,     0,     0,   157,
     158,   161,   160,   159,     0,   623,     0,   660,     0,     0,
       0,     0,     0,     0,     0,     0,   109,   110,   600,     0,
       0,     0,   101,     0,     0,     0,    51,     0,     0,     0,
       0,     0,    53,     0,   247,   243,   244,   245,    39,     0,
       0,   657,   355,   286,     0,   139,   153,     0,     0,   150,
       0,     0,     0,   172,   203,     0,     0,     0,     0,     0,
     581,   582,     0,     0,     0,     0,     0,   512,   487,   500,
     502,     0,     0,   187,   210,     0,     0,     0,   368,   368,
       0,   120,   121,   240,     0,   230,   231,   324,     0,   331,
       0,     0,   240,     0,   237,     0,     0,   235,     0,     0,
       0,     0,   541,     0,   116,   118,   117,   627,   633,   632,
     156,     0,     0,     0,   352,     0,     0,   113,   105,   107,
       0,    95,   650,   102,   103,    56,     0,     0,     0,     0,
     534,     0,     0,   500,   608,     0,     0,     0,     0,   129,
     647,     0,   136,     0,     0,     0,     0,   358,   192,     0,
       0,   567,     0,     0,     0,   327,     0,   176,   177,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   530,
       0,   341,     0,     0,   318,     0,   236,   405,     0,   593,
     302,     0,   542,     0,   390,   240,   413,     0,   598,     0,
      52,     0,     0,     0,    69,    54,     0,   287,   128,   133,
     139,     0,     0,   167,   168,   166,     0,     0,     0,   568,
     488,     0,     0,     0,     0,   369,   383,     0,     0,   384,
       0,   228,     0,   332,     0,   314,     0,   240,   182,   543,
     298,   347,   111,     0,     0,     0,     0,     0,     0,   137,
     138,     0,   565,   566,     0,   208,     0,   387,     0,   388,
     389,   529,     0,     0,   320,     0,     0,    60,     0,    66,
       0,     0,   130,     0,   328,     0,     0,   340,   319,   315,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   359,    57,     0,    64,     0,   281,   584,     0,     0,
     321,     0,    58,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    61,    59,     0,    62,     0,   385,   386,
       0,     0,    67,    65,    63
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     2,     3,   127,  1133,   128,   129,  1117,  2015,  2021,
    1429,  1657,  2179,  2281,  1430,  2263,  2295,  1431,  2283,  1432,
    1433,  1661,   471,   638,   639,  1207,  1765,   130,   835,   500,
    2035,  2190,  2036,   501,  1901,  1514,  1467,  1468,  1469,  1621,
    1837,  1838,  1286,  1720,  1711,  1911,   809,   650,   300,   301,
     373,   218,   302,   481,   482,   134,   135,   136,   137,   138,
     139,   140,   303,  1321,  2216,  2260,  1012,  1317,  1318,   304,
    1096,   305,   144,  1550,  1284,   984,  1019,  2153,   145,   146,
     147,   148,   306,   307,  1234,  1257,  1387,   308,   840,   309,
     839,   503,   666,   344,  1872,   377,  1984,   378,   311,   608,
    1244,   392,  1413,  1648,   492,   487,  1380,  1076,  1700,  1865,
    1866,  1061,   494,   150,   402
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -2026
static const yytype_int16 yypact[] =
{
   13721,   139,   103, 13936, -2026, -2026,   244,   114,    96,  -110,
     -27,   -16,    13,   296,   302,   322,   338,     9,    38,    39,
     -93,   347,   362,   375,   387,   138,   197,    31,  -165,   443,
    -165,   193,   230,   235,    71,   261,   280,    75,   288,   291,
     314,   319,   334,   339,   342,   345,   353,   360,   254,   468,
     526,   651,   675,   378,   524,   574,   434,  7591,   445,   458,
     470,   646,   -56,   145,   443,   -13,   -23,   491,   655,  -103,
     495,  -193,  -193,   512,  -138,   520,   536, -2026, -2026, -2026,
   -2026, -2026,   497,   258,   704,   716,    26,    46,    42,   558,
     566,   779,   727,   -40,  5245,   728,   804,   856,   884,  5245,
     885,   -78,   -71,   632,    19,    76, -2026,   634,   642, -2026,
   -2026,  2552,   891,   649, -2026,  2179,   653,  4000,    16,    17,
     443, -2026, -2026, -2026, 12285,   656,   906, -2026, -2026, -2026,
   -2026, -2026,   661,   931,   932, -2026, -2026,   933, -2026, -2026,
   -2026,   941,   -36,   942, -2026, -2026, -2026,    33, -2026,   957,
     689,  6794,   459,   715,   969, 12285, 14130, 14130, 14130, -2026,
   12285, -2026, -2026, -2026, -2026, 14130, -2026, 12285, -2026, -2026,
   12285, -2026, -2026, -2026, -2026, -2026, -2026,   725,   743,  1002,
   -2026, -2026, 14194, -2026, -2026, -2026, -2026,   751, 14194, 12285,
   12285, 12285,   776, 12285, 12285, 12285,   781, 12285, 12285, 12285,
   12285, 12285, 12285, 12285, 14130, 12285, 12285, 12285, 12285,  5245,
     806, -2026, -2026,  9971, -2026, -2026, -2026,   759,  5245,  7856,
   14130, -2026, -2026, -2026, -2026, -2026,  -165,  -165,  -165,  -165,
    -165,  -165,  -165,  -165,  -165,  -165,  -165,  -165,  -165,  -165,
    -165,  -165,  -165,  -165,  -165,  -165,  -165,  -165,  -165,  -165,
    -165,  -165,   133,  -165,  -165,  -165,  -165,  -165,   807,  -165,
    -165,   809,   443,   467,   467,   467, -2026, -2026, -2026,   792,
    -165,  -165,    20,   843,   868,   874,   829,   986,   163,   -15,
    7856,   970,   443,   443,   467,   842,  -165,  -165,   844,   846,
     847, -2026, -2026, -2026, 12285,  8121, 12285, 12285,  8386,    31,
     912,    23, -2026, -2026,   845, -2026,  5386, -2026, -2026, -2026,
   -2026, -2026,   132, 12285,  9971,  9971,   850,   851,  8651,  5245,
    5245,  5245, -2026, -2026, -2026,   852, -2026,   849,   854,  8916,
     853, 10694,  1118,  7856,   862,    19,   863,   864,  -193,  -193,
    -193, 12285, 12285,   294, -2026,   327,  -193, 10959,   329,  9971,
    9971, 12285,  5245,  5245,  5245,   198,    14,  1117,   857, -2026,
    1121,  1131, -2026,   867, -2026, -2026, -2026, -2026,   869,   873,
   -2026, -2026,   875,  5245, -2026, 12285,  7061, -2026,  1132,   876,
     879,   880,   882,  1139,  1146,   886, 12285,   887, 12285, 12285,
     363, 12285,   888, -2026,   952, 12285, 12285, 12285, -2026,  -165,
   12285,  1358,   181, -2026, 12285, -2026,  -165,  -165,  -165,   890,
     893,   896,  -165,  -165,  -165,  -165,  -165,  -165,  -165, -2026,
    -165, -2026, -2026, -2026, -2026,  -165,  -165,   900,   908,  -165,
     913, -2026,   889,  1173,  1175,   911, -2026, -2026,  1180,  1177,
    1181,  1182,   921, 16187, 14130, -2026,  9971, -2026, -2026, -2026,
   -2026, 12285, -2026, -2026, -2026,  7856,  7856, -2026,   922, 14194,
     443,  1185, -2026, -2026, -2026, -2026, -2026, -2026, 12285, 12285,
     496,  7856,  1188,   -47,   926,  1689,   927,  1193,    60,   929,
   -2026,   934, 14328, 12285, -2026,  1906,  -161, -2026,    67,  -134,
    -107,  9378, -2026,  -100, -2026,    72,  9638,  1852,  5417,  9903,
      89,   128,  1103, -2026,    31,   928, 12285,   935, 16676, 16701,
   16726, 12285, 16751, 16776, 16801, 12285, 16826, 16851, 16876, 16901,
   16926, 16951, 16976,   135, 17001, 17026, 17051, 14911,  1200, 12285,
    9971,  5424, -2026,   268, 12285,  1202,  1203,   944, 12285, 12285,
   12285, 12285, 12285, 12285, 12285, 12285, 12285, 12285, 12285, 12285,
   12285, 12285, 12285, 12285, 12285,  9971, 12285, 12285, 12285, 12285,
   12285, 12285, 12285, 12285,  9971,  9971,   939, 12285, 12285, 14130,
   12285, 14130,  7856, 14130, 14130, 14130,   943,   945,   947,   948,
   -2026, 12285,    37, -2026, 11049, 12285,   949,   950,   951,   -40,
     955,  7856,  7326,  7856,   956, 14130, 14130,  9971,    31, 14194,
      31,   962,  9971,   962, -2026,   962, 17076, -2026,   350,   940,
      97,  1147, -2026,  1230, 12285, 12285, 12285, 12285, 12285, 12285,
   12285, 12285, 12285, 12285, 12285, 12285, 12285, 12285,  9181, 12285,
   12285, 12285, 12285, 12285,    31, 12285, 12285,    83, -2026,   432,
   17101,   380,   383, 12285, 12285, 12285, -2026,  1232,  1233,  1233,
     974, 12285, 12285, 12285, 12285,    32,  9971,  9971, 16215,   978,
    1242, -2026,   983, -2026, -2026,  -183, -2026, -2026, 10262, 10626,
    -193,  -193,   459,   459,  -120, 10959, 10959, 12285, 11014,  -116,
   -2026,   484,   500, 17126,  1248,  1243,  1250, 12285, 12285,  1252,
   12285, -2026, -2026, 12285, 11446, -2026, -2026,  9971, 12325, 12461,
   12523,  9971,  9971, 12285,  1254, 17151,   990, 12285,  9971, 12285,
   12285, 12285, -2026, -2026, 12285, 17176, 12285, 17201, 17226,  1063,
   10990, -2026,   993,  5740, 17251, 17276, 12285,   962, -2026, 12285,
      31, 12285, 12285,    83, 16271, 14130, 14130, 14130, 14130, 14130,
   14130, 14130, 14130, 14130, 12285, 14130, 14130, 14130, 14130,    12,
   14194, 14130, 14130, 14130,    31,    31, -2026, -2026,  9971, -2026,
     994, 12635, -2026,   997, 12697, 12285, -2026,   995,   505, 17301,
   14192,  1003,   510, 12285,  1264,  1004,  7856, 17326, 16298, -2026,
   -2026, -2026, -2026, -2026, -2026,  1005,  1269,   231,  1273, -2026,
   -2026, -2026,  9971,    25, 12285, -2026, -2026, -2026,    31, 12285,
   12285,    83,  1012, -2026,  1015,   -52,   443,   -13,   443, -2026,
    1014, 14940, -2026,   186,  9971,    31, 12285, 12285,    83,  1277,
    9971,  1280,  9971, 12285,  1282, 14130,    31, 11309,    83, 12285,
   -2026,  1018, 12285,  1285, -2026,    31,  1287, 14130, 12285,  1026,
    1027, -2026, 12285, 11264, 14194,  1288,  1290,  1291, 17351,  1294,
    1295,  1297, 17376,  1298,  1300,  1301,  1302,  1303,  1304,  1306,
   -2026, 12285,  1307,  1308,  1309, -2026, 12285, 17401,  9971,    43,
    9971, 14969, -2026, -2026,  1311,  6675,  6675,  6675,  6675,  6675,
    6675,  6675,  6675,  6675,  6675,  6675,  6675, 11621,  6675,  6675,
    6675,  6675,   596,   425,  6675,  6675,  6675, 11882, 12143, 12446,
   12620, 12794,  5424,  1051,  1050,   122,  9971, 12968, 13142,   425,
   13316,   425,  1046,  1047,  1049,   241,  9971, 12285, 12285, 12285,
   18176, -2026,   425,  1054, 14998, 15027, 12285, 12285, 12285,  1056,
   12285,  5701, -2026, -2026, 12285,  1055,   -95,   425,  -121,  1062,
     -90,   528,  1325, -2026,    83,   425,  7856,  1061,  5932,  6196,
    1510,   833,   801,   801,   738,   738,   738,   738,   738,   738,
     465,   465,  9971,   493, -2026,   493,   493,   962,   962,   962,
    1065, 17426, 16325,   523,  9971, -2026,  1327,  1070,  1071, 17451,
   17476, 17501, 12285,  7856,  1339,  1338, 10595, 17526, 15056, 17551,
   17576, -2026, 12285,   530,   537,  9971,  1073, -2026, 12809, -2026,
   12871, 12983,  -193, 12285, 12285, -2026, -2026,  1078,  1080, 10959,
    7259,  1204,   598,  -193, 13045,  1084,  1085,  1350, 12285,  1352,
   -2026, 12285, 17601, 15085, -2026, 16352, 13157, 16379, -2026,   538,
      50,    51,  1088,   549,   554, 15114, -2026, -2026, -2026,  2080,
     559, 16406, 16433, 13495, 17626,  1354, 17651,  1355,  1356,  1093,
   12285, 13219, 12285, 12285, -2026, -2026,  6675,   493,  1094,   532,
      30,   -24,   191,   -24,  1100,  1102,  1095,   425,   425,  1096,
   13720,   425,   425,   425,   425, 12285,   425,  1364, -2026,  1098,
    1107,   194,  -146,  1106,   618, -2026, -2026, -2026, -2026, 17676,
   13331,  1104,  1174,  1374,  1212, 11406,  1112,  1114,  1380,  7856,
   15143, -2026, 12285,  1381,   399,   115,    83,    22, 14194, 12285,
    1382, -2026,   624,  1340,  1341,  7856, 15172,   170,  1116, 17701,
   16460,   406, 12285, 12285,  1125,  1122,  1127,  1124,  9446, -2026,
   -2026, -2026, -2026, 14130,   245,  1128, 17726, 16487,  1130, -2026,
     250, -2026,   270, 14125, -2026, -2026, -2026,  1129, -2026,  1136,
   15201, 12285, 14251, -2026,    85, -2026, -2026, 18176, -2026,   106,
    6675, 12285,   425,  -193,  7856,  7856,  1397,  7856,  7856,  7856,
    1399,  7856,  7856,  7856,  7856,  7856,  7856,  7856,  7524,  7856,
    7856,  7856,  2135,  1400, -2026,   459,  5424, -2026, -2026, -2026,
   -2026, -2026, -2026, -2026, -2026, -2026, -2026, -2026, -2026, -2026,
   -2026, -2026, 12285, -2026, -2026, -2026, -2026, -2026, -2026, -2026,
   -2026, -2026, 12285, 12285, 12285, 12285, 12285, -2026, -2026, -2026,
     630, 12285, 12285, -2026, 12285, -2026,  7856, 14130, 14130, -2026,
     635, 15230, 15259, 15288,  1137, -2026, -2026, -2026,  1205, 15317,
   15346, 15375, 12285, 15404,   638, -2026, 15433, 12285, 12285, -2026,
   -2026, -2026,    83, -2026,    83, 12285, 12285,  1144, -2026,  7856,
    -165, -2026, -2026, -2026, 12285, 12285,   643,    83,   309,   -60,
   12285, 12285, -2026,   425,   645,  7856,  9971,  9971,  1408,  1412,
    1413,  5633, -2026, -2026,  1415, -2026,  1154, 18176,  1148,  1416,
   -2026,  1418,  1419,  2657,  1420,  1421,   668,   112, -2026, 13393,
   -2026, -2026,   -89, 14284, 14317, -2026, -2026, 15462,  -195,  1310,
    1426, 11666,  1160,  1429,  1165,    40,    41,   349, -2026,   -85,
   -2026,   598,   459,   459,  7856, 18176, -2026,  2709,  1166,  1331,
    1432, -2026,  1434,  1436, -2026, 12285, -2026, 12285, 14130,  1335,
    1440, -2026, -2026,  1441,  1443,  1445, 12285,  1446,  7856,  1447,
    7856,  7856,  1451, 14350, -2026,  6461,   625,    83, 12285, 12285,
      83,    83, -2026,  9971, -2026, -2026, -2026, -2026, 14130, -2026,
   -2026, 12285, 14130, -2026, -2026, -2026, -2026, 18176, -2026,  1183,
    1186, 14130, -2026, 14130, -2026,    83, 14130,  1190, -2026,  1187,
    1450, -2026,  1194,   443,  1195, 11763, -2026,  2787,  1197,  7856,
   -2026,  1189, -2026, 15491, -2026, -2026, 12285,  1453,   790, 12285,
    1458,  1462,    19,  1464,  1206,  1465,  3076, -2026,   425,  -165,
    -165,  1466, -2026, -2026,  1207,  1209,  1208, -2026,  1472, -2026,
   -2026, -2026, -2026, -2026, -2026,    83,   359,  1179, 12285, 16514,
   17751, 12285,  5999, 12285,  9971,  1213,   674,  1474,   189,    83,
   -2026,  1211, 12285,  1475,  1480, 12285,    83, 11927,  1481,  7788,
   12285,  2447,   425,  6264, 12285, 12285, 12285,  1218,  1215, -2026,
    1483, 17776,  1486,   153,  1351,  1351,  7856,  1490,  1491,  1492,
    7856,   -98,  1493,  1494,  1495,  1496,  1497,  1498, -2026, 12285,
    1499,  1501,  1502, -2026,  1505,  1240,  6675,  6675,  6675,  6675,
    6675,  6675,   425, 14383, 14416, 14449,  1245,   425,   425, -2026,
   -2026, -2026, -2026,   106,   425,  1386,  1387,  1388, 15520,  1315,
   -2026, 14194, -2026, 17801,  6675,  1251,   -67, 18176,  6675, -2026,
    1514,   425, 18176, 18176, -2026,   407, -2026,    83, -2026, 17826,
   16541, -2026,   425,  1515,   677,   682,  7856,  7856,  7856,  1519,
    1518, -2026,   215, 12285,  7856,  7856,  7856, -2026,  1257,  1258,
    1523,  1526,  1527, -2026, 12285, 12285, 12285,  1262,  1265,  1266,
    1256, -2026,  3145,  7856, -2026, 12285, -2026,  1529, -2026,  1532,
   -2026, -2026, 10959,   502,  1267,  1268,  1535, -2026,  9971,  1271,
   -2026, -2026, -2026, 15549, 15578,   694,  1275, 12285, 12285, -2026,
   -2026, 16568,  7856,  1541,  7856,  1542,  1362, -2026, 12285, 12285,
   12285, -2026,   461,  1543,   659,   238,  1274,  6994,  1279, 12285,
      27,   425,  1289,   425,  1286, -2026, -2026, 14194, -2026, 12285,
    1292, -2026, -2026,  3174, -2026, -2026,  1296,  1558, -2026,  3240,
   -2026,  1293,  1560,   403,  3379, -2026,    19, -2026,   697, -2026,
   12285, -2026, -2026,   215,  3607,  6896, -2026,  1312, 12285, 12285,
    7856,  1305, -2026,   180,   654,  1559, 17851,  1562,  1325, 17876,
    1299,   700,   705, 17901,   706,  1567,  1568, -2026, -2026, 14130,
    1316,  1571, 17926, -2026, -2026, 14482,  1317, -2026, -2026, -2026,
   12285,  8053,  6529, 18176, -2026,  1570,  -165,  8386, -2026, -2026,
   -2026, 18176, 18176, 18176, -2026,   106, -2026,  1572, -2026, -2026,
    -193,  1576,  1580,  1581, -2026, -2026, -2026,  1439,   -35,  1482,
    1583, -2026, -2026, -2026, -2026, -2026, -2026,  8319, -2026, -2026,
   -2026,  1585,  1586, -2026, -2026, -2026, -2026, -2026, -2026, -2026,
   12285, 12285, 12285, -2026, -2026, -2026,  1215, -2026,  1322,  1323,
    1324, -2026,  1485, -2026, -2026, -2026, -2026, 12285,  1329,  1344,
   -2026, -2026, 12285, 12285,   425,   309, -2026, -2026, -2026, -2026,
    1359,  1360,  1592,   -98,  1594, 12285, -2026,  7856, 18176,  1473,
    1476,   855,  9971,  9971, 12285, -2026, 10595, 15607, 17951,  8583,
     459,   459, 12285, 12285, -2026,   172,  1345, 17976, -2026, -2026,
   15636,   -62, -2026, -2026, -2026, -2026,   711,  9971,  1617,  1620,
    1621,  9971, 12285,  4023,  4200,  1623,  1626, -2026,  1627, -2026,
    7856,  8848,   233, 18001, 12285, 12285, -2026, -2026, 10231, -2026,
   14130, 12285, -2026, 14130, 18176, 10330, 14194,  1361, -2026, -2026,
   -2026, -2026,  1366,  1363, 15665, 12285, 14192, -2026, 14192,  7856,
   -2026, -2026,    83,    22, 14194, 12285,  1629, -2026,  1630, -2026,
      19, 16595,  7856, 14130,  1632,   425, -2026,  1365,   425, 12285,
   14515, 14548,   713, -2026, 12285, 12285,  1369, -2026,  1373, -2026,
    1413,  1639,  1640,  1642,  1419,  1643, -2026, -2026,  1644, 12285,
   -2026, -2026, 12285, 12024, 15694,  1647, 12285, -2026, -2026,  1383,
    6896,   730,  5341,  1648, -2026, -2026,   462, -2026, -2026, -2026,
    1503,  1652,  1389,  1390,  1391, -2026, -2026, 12285,  1654, -2026,
    6675,  6675, 14581, 12285, 12285, 12285,  1393,  6675, -2026,  1398,
   18026, 16622, -2026, -2026,  9971,  9971, -2026,  1659, -2026, 18176,
    1661, 12285, 12285,  1401, -2026,   731,   733, 16243,  4397,  1662,
    1402, -2026, -2026, 12285,  1405,  1406, 15723, 16649,  1663,  7856,
    1664,  1403, 12285,  1674,   736, -2026, -2026, -2026,   741, 15752,
   -2026, -2026, -2026, -2026, -2026,  1484, -2026, 12285, 12285, -2026,
   -2026, 12188,  9706,  4530,  1675,  1680,  1422,  6675,   425, 18176,
   -2026, -2026, -2026, -2026,    27, -2026, 14194, -2026, 15781,  1424,
    1425,  1427,  1681,  1685,  1687,  4629, -2026, -2026, -2026,  1414,
    1692,   744, -2026,  1694,  1695,   277, 18176, 12285, 12285,  1431,
    7856,   747, 18176, 18051, -2026, -2026, -2026, -2026, -2026, 18076,
   14614, -2026, -2026, -2026, 15810,  1137,  1186,  7856,   425, -2026,
   12285, 14194,    31, -2026, -2026,  9971,  9971, 12285, 18101,  1698,
   -2026, -2026, 12285, 14647, 15839, 14680, 12285,  1344, -2026, -2026,
   -2026,   752,   753, -2026, -2026,  4765,  4885,  7856,   531,   616,
    9971, -2026, -2026,   459,  9113, -2026, -2026, -2026,  1699, -2026,
    1435,  7856, -2026, 15868, -2026,  1700,  1702, -2026, 12285, 15897,
   15926,  9971, -2026,   755, -2026, -2026, -2026, -2026, -2026, -2026,
   -2026,  1442,  1703,  1444, -2026,  1705,    19, -2026, -2026, -2026,
    1469, -2026, -2026, -2026, -2026, -2026, 12285, 14713, 14746,  7856,
   -2026,  1706, 12285,  1448, -2026, 12285,  1707,  1463,  1467, -2026,
   -2026,  4324, -2026,  1449,   760,   761, 15955, -2026, -2026, 14779,
   12285, -2026, 12285, 15984,  1477, -2026,  1470, -2026, -2026,   763,
    1471,  -193,  7856,  1708,  1479,  -193,  1711,   766,  1506, -2026,
   12285, -2026,  1712,  1595, 13505,  1504, -2026, -2026,  4908, -2026,
   -2026,   768, -2026,  1728, -2026, -2026, -2026,  1737, -2026,  1511,
   18176, 12285, 12285,   769, -2026, 18176, 14812, -2026, -2026, -2026,
    1137, 14194,  1509, -2026, -2026, -2026, 12285, 16013, 16042, -2026,
   -2026,  9971,  1741,  -193,   158, -2026, -2026,  -193,   179, -2026,
    1742, -2026, 16071, -2026, 12285, -2026,   598, -2026, -2026, -2026,
   -2026, 14192, -2026, 12285, 18126, 14845,    52, 12285,  1512, -2026,
   -2026, 14878, -2026, -2026,   793, -2026,   -44, -2026,   -22, -2026,
   -2026, -2026,  4962,   749, 13567,  1513,   794, -2026, 12285, -2026,
    7856, 16100, -2026, 12285, -2026,  -193,  -193, -2026, -2026, -2026,
     598,  1745,  1746,  1516, 18151,   796,  1747,  6675,   248,   256,
     775, -2026, -2026, 14130, -2026,  1517, -2026, -2026, 12285, 12285,
   -2026,   826, -2026,  1521,  7856, 16129, 16158,  1748, 14130, 14130,
     831,  1767,  1775, -2026, -2026,   834, -2026,  1777, -2026, -2026,
    1780, 14130, -2026, -2026, -2026
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -2026, -2026, -2026, -2026,   341, -2026, -2026, -2026, -2026,  -433,
   -2026, -2026, -2026, -2026, -2026, -2026, -2026, -2026, -2026, -2026,
   -2026, -2026,  -785,  -137,  4689,  3927,  -434, -2026,  1313, -2026,
   -2026, -2026, -2026, -2026, -2026, -2006, -2026,   281,    90,  -237,
   -2026,  -194, -2026,    29,   328, -2026,  1802, -2026,   985,   -45,
    1217, -2026,     6,  -662,  -104, -2026, -2026, -2026, -2026, -2026,
   -2026,   690,  1806, -2026, -2026, -2026, -2026, -1308, -1310,  1808,
   -1831,  1809, -2026, -2026, -2026,  1164, -2026,  -254, -2026, -2026,
   -2026, -2026,  2546, -2026, -2026, -1514,   192,  1815, -2026,     7,
   -2026, -2026,   -68, -2026, -2025,   746, -2026,   -72,  3270,  3256,
     377,  -334,   -33, -2026,   -32,    48, -2026, -2026,   -14,   168,
   -1792,  -160,   999, -2026,    -3
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -610
static const yytype_int16 yytable[] =
{
     151,   662,  1109,   343,   345,   493,   348,  1581,  1115,   133,
    1007,  1008,  1758,  1583,   472,  1999,   177,  2000,   689,   159,
     329,   438,   440,   390,   179,   583,   177,   383,   612,  2127,
     356,  1835,  1113,   385,   178,   177,   787,  1360,   991,   454,
     387,   177,  2149,  1992,   166,   168,  1576,  1578,   364,  1184,
     361,  1718,   362,   589,   312,   317,  1334,  1336,  2249,   317,
     670,   671,   339,   340,   177,   497,   498,   334,   370,   798,
    1912,   371,   670,   671,   341,   192,   815,  1568,   342,   196,
     394,   826,   318,   360,   372,   330,  1124,   779,   331,  1913,
     590,   312,  1461,  1002,  2183,   323,   312,   335,   324,   325,
     326,   393,   180,     5,   181,  1719,   504,   813,  2038,   780,
    1463,   327,   434,   336,   337,   814,  1561,   339,   340,   476,
     781,   782,  1405,   357,   486,   489,   490,  1385,   154,   341,
    1386,   634,  1464,   347,   819,   670,   671,   528,   780,   670,
     671,   634,   820,  1465,  1466,     4,   535,  1251,   478,   781,
     782,   363,  1252,   488,   488,   488,  1009,   156,   480,  1709,
    1013,   821,   495,   433,  2237,   437,   670,   671,   824,   822,
     670,   671,   523,   790,  1423,   791,   825,   180,   170,   181,
     614,  1248,   328,  1254,  2228,  2239,  1255,  1564,   537,   386,
     730,  1582,  1130,   670,   671,  1678,   388,   783,   784,   477,
     180,   488,   181,   973,   466,   467,   312,   155,   992,  1255,
     312,   670,   671,  1537,  1962,   312,   312,   488,   577,   578,
     579,   790,  1405,   791,   792,  2265,   783,   784,  1577,  1579,
     505,   451,  2255,   670,   671,   452,   507,   358,  1108,   594,
     157,  1978,  1836,   678,   790,  1929,   791,   647,   648,   649,
     125,   158,   825,   319,  2256,   694,   320,   125,   321,  2290,
     125,   698,   699,   700,   125,   462,   463,   464,  1114,   125,
     665,   587,   667,  1581,   588,   125,   165,   312,   674,   679,
     684,   685,   686,   690,   160,   691,  1075,   439,   441,   153,
     391,   584,   312,  1412,   613,   312,   610,   359,   125,  1059,
     455,   704,   161,  1361,   456,   790,   609,   791,   162,   167,
     169,   312,   312,   365,  1185,   312,   312,   312,   312,  1406,
    1409,  1335,  1337,  2250,   466,   467,   312,   799,   163,   800,
     312,  -602,   393,   801,   816,   761,   817,   764,   193,   827,
     818,   817,   197,   395,   164,   828,   312,   312,   770,   312,
     312,   312,   180,   171,   181,   462,   463,   464,   465,   833,
    1424,  1425,  1426,  1427,   180,   834,   181,  1121,   172,   352,
     312,   353,   105,   312,   106,   107,   108,   109,   110,   466,
     467,   173,   114,   115,  1138,   117,   466,   467,  1408,   635,
    2245,   636,  1219,   174,  1149,   637,   466,   467,   836,   635,
     564,   636,   565,   860,   834,   637,  1405,   175,   670,   671,
    1854,   861,   767,   670,   671,   915,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   628,
     629,   630,   631,   632,   670,   671,  1131,  1132,   633,  1131,
    1132,   488,  1428,   312,  1958,   466,   467,  1875,   731,  1825,
     732,  -606,   312,   312,   733,   462,   463,   464,   465,   790,
     189,   791,   790,   479,   791,   687,   176,  1363,   312,   688,
    1383,   462,   463,   464,   465,   802,   498,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,   466,   467,   190,  1310,   633,
     779,   841,   191,   670,   671,  1979,   790,   774,   791,  1229,
    1260,   670,   671,  1448,   870,   152,  1311,   825,  1453,   153,
     932,   870,   780,  1495,  2278,   208,   870,   312,   194,  1312,
    1313,  1314,  2279,   781,   782,  1315,  1316,   909,  1454,   911,
     869,   913,   914,  2144,   870,  2115,   870,   195,   183,   670,
     671,   184,   312,  2116,   185,   198,   186,   998,   199,  1000,
    1001,   312,   905,   935,   936,   672,   488,    48,   488,   312,
     488,   488,   495,   466,   467,   323,  1014,  1063,   324,   922,
     326,   200,   670,   671,   670,   671,   201,  1026,   312,   312,
     312,   327,   488,   488,   312,   179,   209,   179,   673,   312,
     680,   202,  1005,  1006,   614,   938,   203,   940,   667,   204,
     783,   784,   205,    70,    71,    72,    73,  1051,    75,    76,
     206,  1580,   943,   466,   467,   312,   870,   207,    85,   214,
    -604,   970,   215,  1610,    91,   216,   719,   210,   153,   462,
     463,   464,   465,   462,   463,   464,   465,   939,   217,   213,
    1110,  1310,   977,   312,   312,   978,   870,   211,  1876,   870,
    1584,  1585,  1090,   466,   467,  1827,  1828,   466,   467,  1311,
     466,   467,  1411,  1438,  1762,  1359,  1763,  -605,   480,   480,
     780,   212,  1312,  1313,  1314,  2150,  2151,   219,  1315,  1316,
    2152,   781,   782,   790,   312,   791,   785,   786,   312,   312,
     790,   220,   791,   974,  1062,   312,  1064,  1065,  1066,  1067,
    1068,  1069,   313,  1071,  1072,  1073,  1074,   670,   671,  1079,
    1080,  1081,   729,   629,   630,   631,   632,  1058,  1824,   314,
    1825,   633,   495,   488,   495,   488,   488,   488,   488,   488,
     488,   315,   488,   488,   488,   488,  1077,  1310,   488,   488,
     488,   179,  1083,   631,   632,   312,  1015,   316,   332,   633,
     870,  1082,  1126,   333,   351,  1311,   338,  1777,   783,   784,
    2154,  2155,  1016,   312,  1802,  2152,   870,  1092,  1312,  1313,
    1314,   870,  1098,   346,  1315,  1316,  1099,   466,   467,   312,
    1270,   349,  1271,  1145,   779,  1118,   466,   467,  1078,  1358,
    1258,  1359,  1294,   310,   870,  1156,   870,   350,   380,  1295,
    1333,   312,  1135,   870,   870,   354,   780,   312,  1525,   312,
    1526,  1339,   495,  1147,   355,   870,  1340,   781,   782,   366,
     870,  1343,  1154,  1535,   488,   870,  1272,   367,   369,   379,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   868,   629,   630,   631,   632,  1855,  1943,
     381,  1944,   633,  1562,   790,   312,   791,   312,  1862,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,   368,   382,   384,
    1389,   633,  1162,  1611,   870,  1299,  1418,   403,  1310,   389,
     870,   396,  1502,   312,   783,   784,   870,  1509,  2243,   397,
    1520,   870,   445,   312,  1521,  1534,  1311,  1542,   404,   870,
     435,   870,  1272,  1612,  1310,   444,  1613,  1614,   312,  1312,
    1313,  1314,   446,  1581,  1302,  1315,  1316,   447,   448,   449,
    1560,  1308,  1311,   312,   870,  1319,  1676,   450,   453,  1770,
     870,  1624,  2270,   870,  1771,  1312,  1313,  1314,   870,   312,
    1581,  1315,  1316,   457,   458,   536,  1810,  1407,  1410,  1859,
    1811,   312,  1882,  1860,  1643,   484,   870,  1883,  1885,  1245,
     312,  1521,   870,  1963,  1272,  2019,   483,   870,   132,  2020,
    1641,  1642,   312,   626,   627,   729,   629,   630,   631,   632,
     153,  1663,  2039,  2068,   633,  2069,  2040,   870,  2085,   870,
     502,   504,   870,  2086,   187,  1680,  2112,   870,   506,  2121,
     825,  2258,  1686,  2122,  2145,  2146,   310,  2172,   870,   870,
     534,   870,  2193,  2194,  1288,  2202,   870,   870,  2210,  2020,
    2219,  2226,   870,   511,   870,  2020,  -212,  2280,   515,   322,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,   580,   646,  2254,  2262,   633,  2275,   870,
    2122,  -213,  2020,   529,   572,   655,   575,  -214,  1647,   660,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,  1473,   312,   586,  2287,   633,
     585,  1447,  2288,  2297,  1414,   442,  2300,  2020,   591,   595,
    2301,   598,   312,   599,   600,   611,   452,   643,   644,   651,
     652,   653,   659,   692,   656,   312,   693,   695,  1954,  1955,
     488,  1536,  1538,   661,   663,   664,   474,   696,   697,   707,
     701,   474,   474,   474,   702,   712,   703,   708,   709,   710,
     474,   711,   713,   714,   716,   722,  1415,   738,   755,   721,
     739,   312,   312,   740,   312,   312,   312,   751,   312,   312,
     312,   312,   312,   312,   312,   752,   312,   312,   312,   756,
     754,   757,   758,   177,   405,   760,   759,   762,   765,   474,
     763,   480,   776,   773,   789,  1507,  1508,   794,   796,   797,
     152,   771,   772,   838,   842,   474,   803,   866,   872,   873,
     906,   844,   874,   944,   916,   946,   917,   788,   918,   919,
     926,   927,   928,   312,   488,   488,   930,   934,   633,   406,
     407,   408,   409,   410,   411,   412,   413,   414,   947,   982,
     983,   986,   415,   416,   417,   418,   996,   576,   997,  1020,
     419,   420,   421,   422,   999,  1018,   312,  1021,  1024,   423,
    1036,   424,  1038,  1049,  1052,  1091,  1085,   592,   593,  1087,
    1101,  1097,   312,   312,   312,  1102,  1107,   425,  1106,  1111,
     426,  1122,  1123,  1139,   183,  1128,  1141,   184,  1144,  1151,
     185,  1153,   186,  1155,  1158,  1163,  1159,  1164,  1165,  1536,
    1538,  1167,  1168,    48,  1169,  1171,  1595,  1172,  1173,  1174,
    1175,  1176,  1858,  1177,  1179,  1180,  1181,  1189,   912,  1217,
    1218,   312,  1226,  1227,   460,  1228,  1236,  1242,   480,   480,
    1253,  1247,  1259,  1263,  1275,   488,  1616,   646,  1267,   933,
    1618,  1276,  1277,  1283,  1285,   312,  1297,   312,   312,  1622,
    1305,  1623,  1306,  1309,  1625,  1322,  1323,  1324,  1326,  1338,
     312,  1348,  1350,  1351,   728,   488,  1352,  1357,  1366,   488,
    1367,  1368,  1371,  1379,  1381,  1382,  1388,  1393,   488,  1392,
     488,  1394,  1395,   488,  1398,  1399,  1400,  1404,  1417,  1435,
    1419,  1420,  1441,  1442,  1443,  1444,   312,  1452,   427,   428,
     429,  1449,  1456,  1457,  1476,  1665,  1480,  1494,  -215,   393,
     430,  2158,  1529,  1513,   431,  1546,   432,   125,  2002,  1547,
    1548,  1551,  1552,  1554,  1553,  1555,  1556,  1558,  1559,   474,
    1570,  1573,  1575,  1569,   488,  1574,  1589,  1588,  1590,   312,
    1591,   312,  1592,   466,   467,   775,  1596,  1597,  1598,  1599,
    -603,  1600,  1664,  1602,  1604,  1607,  1628,  1619,  1626,  1640,
     312,  1637,  1620,  1627,  1645,  1629,  1631,   810,  1635,  1646,
    1649,  1651,  1656,   312,  1658,  1650,  1659,   312,  1662,  1660,
    1677,  1683,   810,   810,  1681,  1675,  1684,  1688,  1704,  1706,
    1245,  1705,  1708,  1710,  1867,  1867,  1714,  1715,  1716,  1721,
    1722,  1723,  1724,  1725,  1726,  1728,  1856,  1729,  1730,  1694,
    1731,  1699,  1732,  1743,  1801,  1748,  1749,  1750,  1752,  1756,
    1760,  1769,  1103,  1775,  1776,  1793,  2008,  1846,  1782,  1783,
    1784,  1848,  1785,  1790,  1786,  1798,  1791,  1792,  1799,  1803,
    1804,  1805,  1807,   312,   312,   312,  1812,  1817,  1819,  1826,
    1830,   312,   312,   312,   474,  1833,   474,  1840,   474,   474,
     474,  1820,  1386,  1845,  1850,  1877,  1852,  1853,  1879,  1753,
     312,  1881,  1849,  1886,  1887,  1890,  1874,  1899,  1905,  1869,
     474,   474,  1907,  1889,  1893,   312,  1908,  1909,  1910,  1915,
    1918,  1914,  1919,  1923,  1924,  1925,  1926,  1928,  1936,   312,
    1938,   312,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
    1255,  1959,  1941,  1965,   633,  1942,  1966,  1967,  1933,  1972,
    1934,  1935,  1973,  1974,  1995,  2006,  2007,  1994,  2012,  1996,
    -609,   825,  1906,   393,  -607,  2024,  2025,  1888,  2026,  2027,
    2028,   495,   495,  2033,  2037,  2042,  2043,   312,  2044,  2049,
    2045,  2046,  2047,   810,  2056,  2063,  2058,  2064,  2072,  2079,
    2178,  2081,  2067,  2073,  2082,  1843,   488,  2075,  2076,   810,
    2084,  2095,  2088,   810,   810,   810,  2096,  2110,  2106,   312,
    2097,  2107,  1262,  2108,   312,   795,  2103,  2104,  2111,  2105,
    2113,  2114,  2119,  2011,  2138,  2161,  2166,  2162,  2167,  2174,
    2173,  2176,  2184,  2187,  2206,  2175,  2192,  2209,  2213,  -608,
     474,   474,   474,   474,   474,   474,   474,   474,   474,  1282,
     474,   474,   474,   474,  2220,  2188,   474,   474,   474,  2189,
    1898,  2201,  2203,  2222,  2214,  2200,   810,  2235,  2240,   810,
    2207,  2271,  2272,  2276,  2293,   810,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,  2177,  2298,   312,  2217,   633,  2230,  2211,   312,
     312,  2299,  2223,  2302,  2252,  2261,  2303,  2273,  2284,  1679,
    2246,  1125,  2289,  1127,  1746,  1904,   480,   480,  1986,  2128,
    2100,  1988,  1937,  1712,   312,   131,   929,  1434,   312,   141,
     474,   142,   143,   985,   837,  2156,  1842,   312,   149,  1672,
    2003,  1991,   474,  1868,  1146,     0,     0,   488,     0,     0,
     488,     0,     0,     0,  1949,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1401,   312,     0,     0,     0,
    1414,     0,     0,     0,     0,     0,     0,   393,     0,   312,
     495,  1421,     0,     0,     0,     7,     8,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1985,     0,     0,     0,
       0,     0,     0,  1990,  1993,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   495,     0,     0,
       0,     0,  2004,     0,     0,     0,     0,     0,     0,     0,
    1474,  1475,   812,  1477,  1478,  1479,     0,  1481,  1482,  1483,
    1484,  1485,  1486,  1487,     0,  1490,  1491,  1492,     0,     0,
       0,   312,   312,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   729,   629,   630,   631,
     632,     0,     0,     0,     0,   633,   312,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
       0,     0,  1506,    45,    46,    47,    48,     0,  2164,   312,
       0,    50,     0,   810,     0,   810,   810,     0,     0,     0,
     804,    58,     0,     0,    61,   805,     0,   806,   807,   810,
     808,     0,     0,     0,     0,  1530,     0,     0,     0,     0,
       0,   810,     0,     0,     0,     0,     0,   312,    82,     0,
       0,  1543,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   312,     0,   810,     0,     0,  2133,
       0,     0,   312,   312,  2101,     0,     0,   101,   102,   103,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   312,     0,     0,   312,     0,     0,
    1586,  2221,     0,     0,     0,   810,     0,     0,   312,   480,
       0,     0,     0,  2204,     0,     0,  1342,  2208,   312,  2132,
       0,     0,     0,     0,  1603,     0,  1605,  1606,     0,     0,
       0,     0,     0,   393,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2244,     0,     0,   312,     0,   474,     0,
       0,     0,     0,     0,   830,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2236,     0,     0,     0,  2238,
       0,  1493,     0,     0,     0,  1636,     0,     0,     0,   312,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   177,   405,     0,     0,  2268,  2269,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   312,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1698,
       0,     0,   474,   474,     0,     0,     0,     0,     0,     0,
       0,     0,  1713,     0,     0,     0,  1717,     0,     0,   406,
     407,   408,   409,   410,   411,   412,   413,   414,     0,  2229,
       0,  2282,   415,   416,   417,   418,     0,   312,     0,     0,
     419,   420,   421,   422,     0,     0,  2294,  2296,     0,   423,
       0,   424,     0,     0,     0,     0,     0,     0,     0,  2304,
     488,     0,     0,     0,     0,     0,     0,   425,     0,     0,
     426,   312,     0,     0,   810,   488,   488,     0,     0,     0,
       0,     0,  1772,  1773,  1774,     0,     0,     0,   488,     0,
    1779,  1780,  1781,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1796,
       0,     0,     0,   474,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,     0,     0,     0,     0,   633,     0,  1816,     0,
    1818,     0,     0,   474,     0,     0,     0,   474,     0,     0,
       0,     0,     0,     0,     0,     0,   474,     0,   474,     0,
       0,   474,     0,     0,     0,     0,     0,     0,  1630,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,     0,   427,   428,
     429,   633,     0,     0,     0,     0,  1873,     0,     0,     0,
     430,     0,     0,     0,   431,     0,   432,   125,     0,     0,
       0,     0,   474,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1897,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     221,   177,   405,     0,     0,     0,     0,   222,   223,   224,
       0,     0,   225,   226,   227,   228,   229,   230,   231,   232,
     233,   234,   235,   236,   237,   238,   239,   240,   241,   242,
     399,   244,   245,   246,   247,   248,   249,   250,   251,     0,
       0,     0,     0,     0,     0,     0,     0,   406,   407,   408,
     409,   410,   411,   412,   413,   414,   257,   258,   259,   260,
     415,   416,   417,   418,   261,     0,     0,     0,   419,   420,
     421,   422,     0,  1940,     0,     0,     0,   423,     0,   424,
     266,   267,   268,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   270,    27,   425,   271,     0,   426,     0,
       0,     0,     0,     0,     0,   221,   177,     0,   398,     0,
       0,     0,   222,   223,   224,     0,  1975,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   241,   242,   399,   244,   245,   246,   247,
     248,   249,   250,   251,     0,  2001,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2010,     0,
       0,   257,   258,   259,   260,     0,     0,     0,     0,   261,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   266,   267,   268,     0,   474,
     474,     0,     0,     0,     0,     0,     0,     0,   270,    27,
       0,   271,     0,     0,     0,     0,     0,   401,     0,     0,
       0,     0,     0,  1557,   474,   285,   427,   428,   429,   286,
     443,     0,     0,     0,     0,   288,   289,   290,   430,   291,
     292,   293,   431,     0,   432,   125,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   475,     0,     0,
       0,   485,   294,   400,     0,  2080,   491,     0,     0,   296,
       0,     0,     0,   496,   375,  1587,   499,     0,  1692,     0,
       0,   299,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   508,   509,   510,     0,   512,
     513,   514,     0,   516,   517,   518,   519,   520,   521,   522,
       0,   524,   525,   526,   527,     0,     0,     0,     0,   531,
       0,     0,     0,     0,     0,     0,  2120,     0,     0,     0,
     285,     0,     0,     0,   286,     0,     0,     0,     0,     0,
     288,   289,   290,  2129,   291,   292,   293,     0,     0,     0,
     125,     0,     0,  1634,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   294,   400,     0,
       0,     0,     0,  1873,   296,   474,     0,     0,   474,   375,
       0,     0,     0,     0,     0,     0,   299,  2163,     0,     0,
       0,   810,     0,   810,     0,     0,     0,     0,     0,     0,
     601,   603,   605,   606,   531,     0,     0,     0,   474,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   640,
     531,   531,     0,     0,     0,  1873,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   658,     0,     0,
       0,     0,     0,     0,     0,   474,     0,   668,   669,     0,
       0,     0,     0,   669,     0,   531,   531,   683,  2205,     0,
       0,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   729,   629,   630,   631,   632,     0,
       0,   705,   531,   633,     0,     0,     0,     0,     0,     0,
       0,     0,   715,     0,   717,   718,     0,   720,     0,     0,
       0,   723,   724,   725,     0,     0,   727,     0,     0,     0,
     734,     0,     0,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   729,   629,   630,   631,
     632,     0,     0,     0,     0,   633,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   531,     0,     0,     0,  1873,   769,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   777,   778,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   811,
    1873,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   729,   629,   630,   631,   632,     0,
       0,     0,   843,   633,     0,     0,     0,   848,     0,     0,
       0,   852,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   867,   603,     0,     0,     0,
     871,     0,  1652,     0,   875,   876,   877,   878,   879,   880,
     881,   882,   883,   884,   885,   886,   887,   888,   889,   890,
     891,   892,   894,   895,   896,   897,   898,   899,   900,   901,
     902,   902,     0,   907,   908,     0,   910,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   920,     0,     0,
     924,   925,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   902,     0,     0,     0,     0,   531,   810,
       0,  1794,     0,     0,     0,     0,     0,     0,     0,     0,
     948,   949,   950,   951,   952,   953,   954,   955,   956,   957,
     958,   959,   960,   961,   963,   965,   966,   967,   968,   969,
    1847,   971,   972,     0,     0,     0,     0,     0,     0,   979,
     980,   981,     0,     0,     0,     0,     0,   987,   988,   989,
     990,     0,   531,   531,     0,     0,   810,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   601,   727,  1010,     0,     0,     0,     0,     0,   810,
       0,     0,     0,  1022,  1023,     0,  1025,     0,     0,  1027,
       0,     0,     0,   531,     0,     0,  1851,   531,   531,  1035,
       0,     0,     0,  1039,   531,  1041,  1042,  1043,   474,     0,
    1044,     0,  1046,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1056,   474,   474,  1057,     0,   971,   972,     0,
       0,     0,     0,     0,     0,     0,   474,     0,     0,     0,
    1070,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   531,     0,     0,     0,     0,     0,
       0,  1089,     0,     0,     0,     0,     0,     0,     0,  1100,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,   531,     0,
    1116,     0,   633,     0,     0,  1119,  1120,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     531,     0,  1136,  1137,     0,     0,   531,     0,   531,  1143,
       0,     0,     0,  1136,     0,  1150,     0,     0,  1152,     0,
       0,     0,     0,     0,  1157,  1857,     0,     0,  1160,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,  1178,     0,     0,
       0,   633,  1182,     0,   963,     0,  1186,     0,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   729,   629,   630,   631,   632,     0,     0,     0,     0,
     633,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   531,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   531,  1231,  1232,  1233,     0,     0,     0,   533,
       0,     0,  1239,  1240,  1241,     0,  1243,   531,     0,     0,
    1246,     0,     0,   532,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,     0,     0,     0,     0,   633,     0,   531,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     531,     0,     0,     0,     0,     0,     0,     0,  1281,     0,
       0,     0,  1287,     0,     0,     0,     0,     0,  1293,     0,
       0,   531,     0,     0,     0,     0,     0,     0,     0,  1303,
    1304,     0,     0,     0,     0,  1307,     0,     0,     0,     0,
       0,     0,     0,     0,  1325,   604,     0,  1327,   532,     0,
     641,   642,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   532,   532,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1353,     0,  1355,  1356,
       0,     0,     0,     0,     0,   681,   682,     0,     0,     0,
       0,   177,   405,     0,     0,     0,     0,     0,     0,   532,
     532,  1377,     0,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   729,   629,   630,   631,
     632,  1397,     0,     0,     0,   633,   532,     0,  1403,     0,
       0,     0,     0,     0,     0,  1416,     0,   406,   407,   408,
     409,   410,   411,   412,   413,   414,     0,     0,  1439,  1440,
     415,   416,   417,   418,   531,     0,     0,     0,   419,   420,
     421,   422,     0,     0,     0,     0,     0,   423,     0,   424,
       0,     0,     0,     0,     0,     0,     0,  1459,     0,     0,
       0,     0,   768,     0,     0,   425,     0,  1471,   426,     0,
       0,     0,   183,     0,     0,   184,   532,     0,   185,     0,
     186,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    48,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1496,     0,
       0,     0,   460,     0,     0,     0,     0,     0,  1497,  1498,
    1499,  1500,  1501,     0,     0,     0,     0,  1503,  1504,     0,
    1505,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1518,     0,
       0,     0,     0,  1523,  1524,     0,     0,     0,     0,     0,
     604,  1527,  1528,     0,     0,     0,     0,     0,     0,     0,
    1532,  1533,     0,     0,     0,     0,  1539,  1540,     0,     0,
       0,     0,   531,   531,     0,   893,   427,   428,   429,     0,
       0,     0,     0,     0,   903,   904,     0,     0,   430,     0,
       0,     0,   431,     0,   432,   125,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1572,   941,     0,
       0,     0,     0,     0,     0,     0,     0,   937,     0,     0,
       0,     0,   532,     0,     0,   790,     0,   791,  1863,     0,
       0,  1593,     0,  1594,     0,     0,     0,     0,     0,     0,
       0,     0,  1601,     0,     0,     0,     0,     0,   964,     0,
       0,     0,     0,     0,  1539,  1540,     0,     0,     0,   531,
       0,     0,   993,   994,     0,     0,     0,  1617,     0,     0,
       0,     0,     0,     0,     0,     0,   532,   532,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1633,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1639,  1029,     0,  1644,     0,  1033,  1034,     0,
       0,     0,     0,     0,  1040,     0,     0,   532,     0,     0,
       0,   532,   532,     0,     0,     0,     0,     0,   532,     0,
       0,     0,     0,     0,  1666,     0,     0,  1669,   531,  1673,
     531,     0,     0,     0,     0,     0,     0,     0,  1682,     0,
       0,  1685,     0,  1682,   436,   405,  1691,  1693,     0,     0,
    1701,  1702,  1703,     0,  1084,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   532,  1970,
       0,     0,     0,     0,     0,  1727,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1112,     0,
     406,   407,   408,   409,   410,   411,   412,   413,   414,     0,
       0,     0,   532,   415,   416,   417,   418,     0,     0,     0,
    1134,   419,   420,   421,   422,     0,  1140,     0,  1142,     0,
     423,     0,   424,     0,   532,     0,     0,     0,     0,     0,
     532,     0,   532,     0,     0,     0,     0,     0,   425,  1778,
       0,   426,     0,     0,     0,     0,     0,     0,     0,     0,
    1787,  1788,  1789,     0,     0,     0,     0,     0,     0,  1795,
       0,  1797,     0,     0,     0,     0,     0,     0,  1800,     0,
       0,     0,     0,     0,   531,     0,     0,     0,   964,     0,
    1187,     0,     0,  1813,  1814,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1821,  1822,  1823,     0,     0,     0,
       0,     0,  1220,     0,     0,  1834,     0,     0,     0,     0,
       0,     0,  1230,     0,     0,  1844,   532,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   532,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1861,     0,     0,     0,
       0,   532,     0,     0,  1870,  1871,  1971,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1266,   427,
     428,   429,     0,     0,     0,     0,     0,     0,     0,     0,
    1274,   430,   532,     0,     0,   431,  1894,   432,     0,     0,
       0,     0,     0,  1902,   532,     0,     0,     0,     0,     0,
       0,  1296,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   532,     0,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,     0,  1920,  1921,  1922,   633,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1927,     0,     0,     0,     0,  1930,  1931,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1939,     0,     0,     0,     0,     0,     0,   531,   531,
    1947,  2191,  1948,     0,     0,     0,     0,     0,  1956,  1957,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   531,     0,     0,     0,   531,  1969,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1930,  1931,     0,     0,  1983,     0,     0,  1987,     0,     0,
       0,  1989,     0,     0,  1446,     0,     0,     0,     0,     0,
       0,  1998,     0,     0,     0,     0,     0,     0,   532,     0,
     793,  2005,     0,  2071,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2016,     0,     0,     0,     0,
    2022,  2023,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2029,     0,     0,  2030,  2029,
       0,     0,  2034,     0,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,     0,  2048,     0,     0,   633,     0,     0,  2053,
    2054,  2055,     0,     0,     0,     0,     0,     0,     0,     0,
     531,   531,     0,     0,     0,     0,     0,  2065,  2066,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2074,
       0,     0,     0,     0,     0,     0,     0,     0,  2083,   921,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2089,  2090,     0,     0,   727,   531,     0,
       0,     0,  1544,  1545,     0,     0,  2094,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   532,   532,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2117,  2118,     0,   975,     0,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   729,   629,   630,   631,   632,  2131,     0,     0,     0,
     633,   531,   531,  2136,     0,     0,     0,     0,  2139,     0,
       0,     0,  2143,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   531,     0,     0,  1615,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   532,  2168,  2109,     0,   531,     0,     0,
       0,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   729,   629,   630,   631,   632,     0,
       0,     0,  2180,   633,     0,     0,     0,     0,  2185,     0,
       0,  2186,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2197,     0,  2198,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1671,     0,
    1674,     0,     0,     0,     0,     0,  2212,     0,     0,     0,
       0,     0,   532,     0,   532,     0,     0,   182,     0,   188,
       0,     0,     0,     0,     0,     0,     0,  2224,  2225,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  2231,     0,     0,     0,     0,   531,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2242,     0,     0,     0,     0,     0,     0,     0,     0,  2022,
       0,  2147,     0,  2251,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,     0,     0,  2264,     0,   633,     0,     0,  2267,
       0,     0,  1190,  1191,  1192,  1193,  1194,  1195,  1196,  1197,
    1198,  1199,  1200,  1201,     0,  1203,  1204,  1205,  1206,     0,
    1208,  1209,  1210,  1211,  2285,  2286,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1223,     0,  1225,     0,
     473,     0,     0,     0,  1806,     0,     0,     0,     0,  1235,
       0,     0,     0,     0,     0,     0,     0,     0,   532,     0,
       0,     0,     0,  1249,  1250,     0,     0,     0,     0,     0,
       0,     0,  1261,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   729,   629,   630,   631,
     632,  2148,     0,     0,     0,   633,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2218,   538,   539,   540,   541,   542,
     543,   544,   545,   546,   547,   548,   549,   550,   551,   552,
     553,   554,   555,   556,   557,   558,   559,   560,   561,   562,
     563,   566,   567,   568,   569,   570,   571,     0,   573,   574,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   581,
     582,     0,     0,     0,     0,     0,     0,  1903,  2257,     0,
       0,     0,     0,     0,     0,   596,   597,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1362,  1364,
    1365,     0,     0,     0,  1369,  1370,     0,     0,  1373,  1374,
    1375,  1376,     0,  1378,     0,     0,     0,     0,  1384,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,     0,     0,     0,
       0,   633,     0,     0,     0,     0,     0,     0,  1945,  1946,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   532,   532,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1964,     0,     0,     0,  1968,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   532,     0,     0,
       0,   532,     0,     0,     0,     0,     0,  1470,   726,  1472,
       0,     0,     0,     0,     0,   735,   736,   737,     0,     0,
       0,   741,   742,   743,   744,   745,   746,   747,     0,   748,
       0,     0,     0,     0,   749,   750,     0,     0,   753,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,     0,     0,     0,
       0,   633,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
       0,     0,     0,     0,   633,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2061,  2062,     0,     0,     0,     0,     0,     0,     0,     0,
    1541,     0,     0,     0,   532,   532,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   729,
     629,   630,   631,   632,     0,     0,     0,     0,   633,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2093,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   221,     6,
     374,     0,   532,     0,     0,   222,   223,   224,     0,     0,
     225,   226,   227,   228,   229,   230,   231,   232,   233,   234,
     235,   236,   237,   238,   239,   240,   241,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,     0,     0,     0,     0,     0,     0,     0,   945,
       0,  2134,  2135,     0,   257,   258,   259,   260,     0,     0,
       0,     0,   261,   262,     0,   532,   532,     0,     0,     0,
       0,     0,   263,   264,   265,     0,  2157,     0,   266,   267,
     268,     0,     0,   269,     0,     0,     0,     0,     0,     0,
     532,   270,    27,     0,   271,  1653,     0,  2171,  2041,   614,
     272,     0,     0,   273,     0,     0,   274,     0,   275,     0,
       0,   532,     0,     0,     0,    44,     0,     0,     0,   276,
     277,   278,     0,     0,   279,     0,     0,     0,     0,     0,
       0,     0,     0,   280,     0,    59,    60,     0,   281,  1695,
     282,     0,     0,   283,   614,     0,     0,     0,     0,    70,
      71,    72,    73,    74,    75,    76,    77,    78,    79,    80,
      81,     0,     0,     0,    85,     0,     0,     0,     0,     0,
      91,     0,     0,  1733,  1734,  1735,  1736,  1737,  1738,  1739,
       7,     8,   614,     0,  1744,  1745,     0,     0,     0,     0,
       0,  1747,     0,     0,     0,   284,     0,     0,     0,     0,
       0,  1755,     0,     0,     0,  1759,     0,  2234,  1761,     0,
       0,     0,     0,   285,     0,     0,     0,   286,   287,  1768,
       0,   532,     0,   288,   289,   290,     0,   291,   292,   293,
       0,     0,     0,   125,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     294,   295,     0,     0,     0,     0,     0,   296,     0,     0,
       0,     0,   375,     0,     0,     0,   376,     0,     0,   299,
       0,     0,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,     0,     0,     0,    45,    46,
      47,    48,  1829,     0,  1832,     0,    50,     0,  1839,     0,
    1841,     0,     0,     0,     0,   804,    58,     0,     0,    61,
     805,     0,   806,   807,     0,   808,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1864,     0,    82,     0,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   868,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,     0,
       0,     0,   101,   102,   103,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1256,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1273,     0,     0,     0,     0,     0,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   868,   629,   630,   631,   632,     0,     0,     0,   831,
     633,  1932,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   221,     6,   405,     0,     0,   706,
       0,   222,   223,   224,     0,     0,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,  1053,     0,
       0,   406,   407,   408,   409,   410,   411,   412,   413,   414,
     257,   258,   259,   260,   415,   416,   417,   418,   261,   262,
       0,     0,   419,   420,   421,   422,     0,     0,   263,   264,
     265,   423,  1549,   424,   266,   267,   268,     0,     0,   269,
       0,     0,  2013,     0,     0,  2014,     0,   270,    27,   425,
     271,     0,   426,     0,     0,     0,   272,     0,     0,   273,
       0,     0,   274,     0,   275,     0,     0,     0,     0,     0,
       0,    44,     0,     0,     0,   276,   277,   278,     0,     0,
     279,     0,     0,     0,     0,     0,     0,     0,     0,   280,
       0,    59,    60,  1462,   281,     0,   282,  2050,  2051,   283,
       0,     0,     0,     0,  2057,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,     0,     0,     0,
      85,     0,     0,     0,     0,     0,    91,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,     0,     0,     0,     0,   633,
       0,   284,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2098,  2099,     0,     0,     0,   285,
     427,   428,   429,   286,   287,     0,     0,     0,     0,   288,
     289,   290,   430,   291,   292,   293,   431,     0,   432,   125,
    1264,     0,     0,     0,     0,     0,     0,     0,     0,  1531,
       0,     0,     0,     0,     0,     0,   294,   530,     0,     0,
       0,     0,     0,   296,     0,  2130,     0,     0,   375,     0,
       0,     0,     0,   607,     0,   299,     0,     0,     0,     0,
       0,     0,     0,     0,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,   221,     6,   405,     0,   633,  1670,     0,   222,
     223,   224,     0,     0,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,     0,     0,     0,   406,
     407,   408,   409,   410,   411,   412,   413,   414,   257,   258,
     259,   260,   415,   416,   417,   418,   261,   262,     0,     0,
     419,   420,   421,   422,     0,     0,   263,   264,   265,   423,
       0,   424,   266,   267,   268,     0,     0,   269,     0,     0,
       0,     0,     0,     0,     0,   270,    27,   425,   271,     0,
     426,     0,     0,     0,   272,     0,     0,   273,  1654,  1655,
     274,     0,   275,     0,     0,     0,     0,     0,     0,    44,
       0,     0,     0,   276,   277,   278,     0,     0,   279,     0,
       0,     0,     0,     0,     0,     0,     0,   280,     0,    59,
      60,     0,   281,     0,   282,     0,     0,   283,     0,     0,
       0,     0,     0,    70,    71,    72,    73,    74,    75,    76,
      77,    78,    79,    80,    81,     0,     0,     0,    85,     0,
       0,     0,     0,     0,    91,     0,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   729,
     629,   630,   631,   632,  2277,     0,     0,     0,   633,   284,
       0,     0,     0,     0,  1265,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1757,     0,   285,   427,   428,
     429,   286,   287,     0,  1764,     0,     0,   288,   289,   290,
     430,   291,   292,   293,   431,     0,   432,   125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,   530,     0,     0,     0,     0,
       0,   296,     0,     0,     0,     0,   375,   221,     6,   405,
       0,     0,     0,   299,   222,   223,   224,     0,     0,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,     0,     0,     0,  1696,   407,   408,   409,   410,   411,
     412,   413,   414,   257,   258,   259,   260,   415,   416,   417,
     418,   261,   262,     0,     0,   419,   420,   421,   422,     0,
       0,   263,   264,   265,   423,     0,   424,   266,   267,   268,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
     270,    27,   425,   271,     0,   426,     0,     0,     0,   272,
       0,     0,   273,     0,     0,   274,     0,   275,     0,     0,
       0,     0,     0,     0,    44,  1900,     0,     0,   276,   277,
     278,     0,     0,   279,     0,     0,     0,     0,     0,     0,
       0,     0,   280,     0,    59,    60,     0,   281,     0,   282,
       0,     0,   283,     0,     0,     0,     0,     0,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
       0,     0,     0,    85,     0,     0,     0,     0,     0,    91,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,   284,     0,     0,     0,     0,  1609,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   285,   427,   428,   429,   286,   287,     0,     0,
       0,     0,   288,   289,   290,   430,   291,   292,   293,   431,
       0,   432,   125,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   294,
     295,     0,     0,     0,     0,     0,   296,     0,     0,     0,
       0,   375,   221,     6,   405,  1697,     0,     0,   299,   222,
     223,   224,     0,     0,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,     0,     0,     0,   406,
     407,   408,   409,   410,   411,   412,   413,   414,   257,   258,
     259,   260,   415,   416,   417,   418,   261,   262,     0,     0,
     419,   420,   421,   422,     0,     0,   263,   264,   265,   423,
       0,   424,   266,   267,   268,     0,     0,   269,     0,     0,
       0,     0,     0,     0,     0,   270,    27,   425,   271,     0,
     426,     0,     0,     0,   272,     0,     0,   273,     0,     0,
     274,     0,   275,     0,     0,     0,     0,     0,     0,    44,
       0,     0,     0,   276,   277,   278,     0,     0,   279,     0,
       0,     0,     0,     0,     0,     0,     0,   280,     0,    59,
      60,     0,   281,     0,   282,     0,     0,   283,     0,     0,
       0,     0,     0,    70,    71,    72,    73,    74,    75,    76,
      77,    78,    79,    80,    81,     0,     0,     0,    85,     0,
       0,     0,     0,     0,    91,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,   284,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   285,   427,   428,
     429,   286,   287,     0,     0,     0,     0,   288,   289,   290,
     430,   291,   292,   293,   431,     0,   432,   125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,   295,     0,     0,     0,     0,
       0,   296,     0,     0,     0,     0,   375,   221,   177,   405,
     298,   459,     0,   299,   222,   223,   224,     0,     0,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   399,   244,   245,
     246,   247,   248,   249,   250,   251,     0,     0,     0,     0,
       0,     0,     0,     0,   406,   407,   408,   409,   410,   411,
     412,   413,   414,   257,   258,   259,   260,   415,   416,   417,
     418,   261,     0,     0,     0,   419,   420,   421,   422,     0,
       0,     0,     0,     0,   423,     0,   424,   266,   267,   268,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     270,    27,   425,   271,     0,   426,     0,     0,     0,   183,
     177,   405,   184,     0,     0,   185,     0,   186,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    48,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,     0,     0,   460,
       0,   633,     0,   790,     0,   791,   406,   407,   408,   409,
     410,   411,   412,   413,   414,     0,     0,     0,     0,   415,
     416,   417,   418,     0,     0,     0,     0,   419,   420,   421,
     422,     0,     0,     0,     0,     0,   423,     0,   424,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   425,     0,     0,   426,     0,     0,
       0,   183,     0,     0,   184,   461,     0,   185,     0,   186,
       0,     0,   285,   427,   428,   429,   286,     0,     0,     0,
      48,     0,   288,   289,   290,   430,   291,   292,   293,   431,
       0,   432,   125,     0,   462,   463,   464,   465,     0,     0,
       0,   460,     0,     0,     0,     0,     0,     0,     0,   294,
     400,     0,     0,     0,     0,     0,   296,     0,   466,   467,
       0,   468,     0,   469,   221,     6,     0,   470,   299,   706,
       0,   222,   223,   224,     0,     0,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,     0,     0,
       0,     0,     0,     0,     0,   427,   428,   429,     0,     0,
     257,   258,   259,   260,     0,     0,     0,   430,   261,   262,
       0,   431,     0,   432,   125,     0,     0,     0,   263,   264,
     265,     0,     0,     0,   266,   267,   268,     0,     0,   269,
       0,     0,     0,     0,     0,     0,     0,   270,    27,     0,
     271,     0,     0,     0,     0,     0,   272,  1863,     0,   273,
       0,     0,   274,     0,   275,     0,     0,     0,     0,     0,
       0,    44,     0,     0,     0,   276,   277,   278,     0,     0,
     279,     0,     0,     0,     0,     0,     0,     0,     0,   280,
       0,    59,    60,     0,   281,     0,   282,     0,     0,   283,
       0,     0,     0,     0,     0,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,     0,     0,     0,
      85,     0,     0,     0,     0,     0,    91,     0,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   729,   629,   630,   631,   632,     0,     0,     0,     0,
     633,   284,   790,     0,   791,     0,     0,     0,     0,     0,
    1831,     0,     0,     0,     0,     0,     0,     0,     0,   285,
       0,     0,     0,   286,   287,     0,     0,     0,     0,   288,
     289,   290,     0,   291,   292,   293,     0,     0,     0,   125,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   294,   530,     0,     0,
       0,     0,     0,   296,     0,     0,     0,     0,   375,   221,
       6,   374,     0,   607,     0,   299,   222,   223,   224,     0,
       0,   225,   226,   227,   228,   229,   230,   231,   232,   233,
     234,   235,   236,   237,   238,   239,   240,   241,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   257,   258,   259,   260,     0,
       0,     0,     0,   261,   262,     0,     0,     0,     0,     0,
       0,     0,     0,   263,   264,   265,     0,     0,     0,   266,
     267,   268,     0,     0,   269,     0,     0,     0,     0,     0,
       0,     0,   270,    27,     0,   271,     0,     0,     0,     0,
       0,   272,     0,     0,   273,     0,     0,   274,     0,   275,
       0,     0,     0,     0,     0,     0,    44,     0,     0,     0,
     276,   277,   278,     0,     0,   279,     0,     0,     0,     0,
       0,     0,     0,     0,   280,     0,    59,    60,     0,   281,
       0,   282,     0,     0,   283,     0,     0,     0,     0,     0,
      70,    71,    72,    73,    74,    75,    76,    77,    78,    79,
      80,    81,     0,     0,     0,    85,     0,     0,     0,     0,
       0,    91,     0,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   729,   629,   630,   631,
     632,     0,     0,     0,     0,   633,   284,  1037,     0,     0,
       0,     0,     0,     0,     0,  1003,     0,     0,     0,     0,
       0,     0,     0,     0,   285,     0,     0,     0,   286,   287,
       0,     0,     0,     0,   288,   289,   290,     0,   291,   292,
     293,     0,     0,     0,   125,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,   295,     0,     0,     0,     0,     0,   296,     0,
       0,     0,     0,   375,   221,     6,     0,   931,     0,     0,
     299,   222,   223,   224,     0,     0,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     257,   258,   259,   260,     0,     0,     0,     0,   261,   262,
       0,     0,     0,     0,     0,     0,     0,     0,   263,   264,
     265,     0,     0,     0,   266,   267,   268,     0,     0,   269,
       0,     0,     0,     0,     0,     0,     0,   270,    27,     0,
     271,     0,     0,     0,     0,     0,   272,     0,     0,   273,
       0,     0,   274,     0,   275,     0,     0,     0,     0,     0,
       0,    44,     0,     0,     0,   276,   277,   278,     0,     0,
     279,     0,     0,     0,     0,     0,     0,     0,     0,   280,
       0,    59,    60,     0,   281,     0,   282,     0,     0,   283,
       0,     0,     0,     0,     0,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,     0,     0,     0,
      85,     0,     0,     0,     0,     0,    91,     0,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   729,   629,   630,   631,   632,     0,     0,     0,     0,
     633,   284,  1488,     0,     0,     0,     0,     0,     0,     0,
    1489,     0,     0,     0,     0,     0,     0,     0,     0,   285,
       0,     0,     0,   286,   287,     0,     0,     0,     0,   288,
     289,   290,     0,   291,   292,   293,     0,     0,     0,   125,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   294,   295,     0,     0,
       0,     0,     0,   296,     0,     0,     0,     0,   297,   221,
       6,     0,   298,     0,     0,   299,   222,   223,   224,     0,
       0,   225,   226,   227,   228,   229,   230,   231,   232,   233,
     234,   235,   236,   237,   238,   239,   240,   241,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   257,   258,   259,   260,     0,
       0,     0,     0,   261,   262,     0,     0,     0,     0,     0,
       0,     0,     0,   263,   264,   265,     0,     0,     0,   266,
     267,   268,     0,     0,   269,     0,     0,     0,     0,     0,
       0,     0,   270,    27,     0,   271,     0,     0,     0,     0,
       0,   272,     0,     0,   273,     0,     0,   274,     0,   275,
       0,     0,     0,     0,     0,     0,    44,     0,     0,     0,
     276,   277,   278,     0,     0,   279,     0,     0,     0,     0,
       0,     0,     0,     0,   280,     0,    59,    60,     0,   281,
       0,   282,     0,     0,   283,     0,     0,     0,     0,     0,
      70,    71,    72,    73,    74,    75,    76,    77,    78,    79,
      80,    81,     0,     0,     0,    85,     0,     0,     0,     0,
       0,    91,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
       0,     0,     0,     0,   633,     0,   284,     0,     0,     0,
    1689,     0,     0,     0,  1690,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   285,     0,     0,     0,   286,   287,
       0,     0,     0,     0,   288,   289,   290,     0,   291,   292,
     293,     0,     0,     0,   125,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,   295,     0,     0,     0,     0,     0,   296,     0,
       0,     0,     0,   375,   221,     6,     0,   298,     0,     0,
     299,   222,   223,   224,     0,     0,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     257,   258,   259,   260,     0,     0,     0,     0,   261,   262,
       0,     0,     0,     0,     0,     0,     0,     0,   263,   264,
     265,     0,     0,     0,   266,   267,   268,     0,     0,   269,
       0,     0,     0,     0,     0,     0,     0,   270,    27,     0,
     271,     0,     0,     0,     0,     0,   272,     0,     0,   273,
       0,     0,   274,     0,   275,     0,     0,     0,     0,     0,
       0,    44,     0,     0,     0,   276,   277,   278,     0,     0,
     279,     0,     0,     0,     0,     0,     0,     0,     0,   280,
       0,    59,    60,     0,   281,     0,   282,     0,     0,   283,
       0,     0,     0,     0,     0,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,     0,     0,     0,
      85,     0,     0,     0,     0,     0,    91,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,     0,     0,     0,     0,   633,
       0,   284,     0,     0,     0,  1895,     0,     0,     0,  1896,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   285,
       0,     0,     0,   286,   287,     0,     0,     0,     0,   288,
     289,   290,     0,   291,   292,   293,     0,     0,     0,   125,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   294,   530,     0,     0,
       0,     0,     0,   296,     0,     0,     0,     0,   375,   221,
       6,     0,   602,     0,     0,   299,   222,   223,   224,     0,
       0,   225,   226,   227,   228,   229,   230,   231,   232,   233,
     234,   235,   236,   237,   238,   239,   240,   241,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   257,   258,   259,   260,     0,
       0,     0,     0,   261,   262,     0,     0,     0,     0,     0,
       0,     0,     0,   263,   264,   265,     0,     0,     0,   266,
     267,   268,     0,     0,   269,     0,     0,     0,     0,     0,
       0,     0,   270,    27,     0,   271,     0,     0,     0,     0,
       0,   272,     0,     0,   273,     0,     0,   274,     0,   275,
       0,     0,     0,     0,     0,     0,    44,     0,     0,     0,
     276,   277,   278,     0,     0,   279,     0,     0,     0,     0,
       0,     0,     0,     0,   280,     0,    59,    60,     0,   281,
       0,   282,     0,     0,   283,     0,     0,     0,     0,     0,
      70,    71,    72,    73,    74,    75,    76,    77,    78,    79,
      80,    81,     0,     0,     0,    85,     0,     0,     0,     0,
       0,    91,     0,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   729,   629,   630,   631,
     632,     0,     0,     0,     0,   633,   284,  1916,     0,     0,
       0,     0,     0,     0,     0,  1917,     0,     0,     0,     0,
       0,     0,     0,     0,   285,     0,     0,     0,   286,   287,
       0,     0,     0,     0,   288,   289,   290,     0,   291,   292,
     293,     0,     0,     0,   125,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,   530,     0,     0,     0,     0,     0,   296,     0,
       0,     0,     0,   375,   221,     6,     0,     0,   607,     0,
     299,   222,   223,   224,     0,     0,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     257,   258,   259,   260,     0,     0,     0,     0,   261,   262,
       0,     0,     0,     0,     0,     0,     0,     0,   263,   264,
     265,     0,     0,     0,   266,   267,   268,     0,     0,   269,
       0,     0,     0,     0,     0,     0,     0,   270,    27,     0,
     271,     0,     0,     0,     0,     0,   272,     0,     0,   273,
       0,     0,   274,     0,   275,     0,     0,     0,     0,     0,
       0,    44,     0,     0,     0,   276,   277,   278,     0,     0,
     279,     0,     0,     0,     0,     0,     0,     0,     0,   280,
       0,    59,    60,     0,   281,     0,   282,     0,     0,   283,
       0,     0,     0,     0,     0,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,     0,     0,     0,
      85,     0,     0,     0,     0,     0,    91,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,     0,     0,     0,     0,   633,
       0,   284,     0,     0,     0,  1952,     0,     0,     0,  1953,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   285,
       0,     0,     0,   286,   287,     0,     0,     0,     0,   288,
     289,   290,     0,   291,   292,   293,     0,     0,     0,   125,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   294,   295,     0,     0,
       0,     0,     0,   296,     0,     0,     0,     0,   645,   221,
       6,     0,   298,     0,     0,   299,   222,   223,   224,     0,
       0,   225,   226,   227,   228,   229,   230,   231,   232,   233,
     234,   235,   236,   237,   238,   239,   240,   241,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   257,   258,   259,   260,     0,
       0,     0,     0,   261,   262,     0,     0,     0,     0,     0,
       0,     0,     0,   263,   264,   265,     0,     0,     0,   266,
     267,   268,     0,     0,   269,     0,     0,     0,     0,     0,
       0,     0,   270,    27,     0,   271,     0,     0,     0,     0,
       0,   272,     0,     0,   273,     0,     0,   274,     0,   275,
       0,     0,     0,     0,     0,     0,    44,     0,     0,     0,
     276,   277,   278,     0,     0,   279,     0,     0,     0,     0,
       0,     0,     0,     0,   280,     0,    59,    60,     0,   281,
       0,   282,     0,     0,   283,     0,     0,     0,     0,     0,
      70,    71,    72,    73,    74,    75,    76,    77,    78,    79,
      80,    81,     0,     0,     0,    85,     0,     0,     0,     0,
       0,    91,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
       0,     0,     0,     0,   633,     0,   284,     0,     0,     0,
    1976,     0,     0,     0,  1977,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   285,     0,     0,     0,   286,   287,
       0,     0,     0,     0,   288,   289,   290,     0,   291,   292,
     293,     0,     0,     0,   125,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,   295,     0,     0,     0,     0,     0,   296,     0,
       0,     0,     0,   654,   221,     6,     0,   298,     0,     0,
     299,   222,   223,   224,     0,     0,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     257,   258,   259,   260,     0,     0,     0,     0,   261,   262,
       0,     0,     0,     0,     0,     0,     0,     0,   263,   264,
     265,     0,     0,     0,   266,   267,   268,     0,     0,   269,
       0,     0,     0,     0,     0,     0,     0,   270,    27,     0,
     271,     0,     0,     0,     0,     0,   272,     0,     0,   273,
       0,     0,   274,     0,   275,     0,     0,     0,     0,     0,
       0,    44,     0,     0,     0,   276,   277,   278,     0,     0,
     279,     0,     0,     0,     0,     0,     0,     0,     0,   280,
       0,    59,    60,     0,   281,     0,   282,     0,     0,   283,
       0,     0,     0,     0,     0,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,     0,     0,     0,
      85,     0,     0,     0,     0,     0,    91,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,     0,     0,     0,     0,   633,
       0,   284,     0,     0,     0,  2159,     0,     0,     0,  2160,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   285,
       0,     0,     0,   286,   287,     0,     0,     0,     0,   288,
     289,   290,     0,   291,   292,   293,     0,     0,     0,   125,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   294,   530,     0,     0,
       0,     0,     0,   296,     0,     0,     0,     0,   375,   221,
       6,     0,   962,     0,  1445,   299,   222,   223,   224,     0,
       0,   225,   226,   227,   228,   229,   230,   231,   232,   233,
     234,   235,   236,   237,   238,   239,   240,   241,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   257,   258,   259,   260,     0,
       0,     0,     0,   261,   262,     0,     0,     0,     0,     0,
       0,     0,     0,   263,   264,   265,     0,     0,     0,   266,
     267,   268,     0,     0,   269,     0,     0,     0,     0,     0,
       0,     0,   270,    27,     0,   271,     0,     0,     0,     0,
       0,   272,     0,     0,   273,     0,     0,   274,     0,   275,
       0,     0,     0,     0,     0,     0,    44,     0,     0,     0,
     276,   277,   278,     0,     0,   279,     0,     0,     0,     0,
       0,     0,     0,     0,   280,     0,    59,    60,     0,   281,
       0,   282,     0,     0,   283,     0,     0,     0,     0,     0,
      70,    71,    72,    73,    74,    75,    76,    77,    78,    79,
      80,    81,     0,     0,     0,    85,     0,     0,     0,     0,
       0,    91,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
       0,     0,     0,     0,   633,     0,   284,     0,     0,     0,
       0,     0,     0,     0,   823,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   285,     0,     0,     0,   286,   287,
       0,     0,     0,     0,   288,   289,   290,     0,   291,   292,
     293,     0,     0,     0,   125,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,   530,     0,     0,     0,     0,     0,   296,   221,
       6,     0,     0,   375,     0,     0,   222,   223,   224,     0,
     299,   225,   226,   227,   228,   229,   230,   231,   232,   233,
     234,   235,   236,   237,   238,   239,   240,   241,   242,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   257,   258,   259,   260,     0,
       0,     0,     0,   261,   262,     0,     0,     0,     0,     0,
       0,     0,     0,   263,   264,   265,     0,     0,     0,   266,
     267,   268,     0,     0,   269,     0,     0,     0,     0,     0,
       0,     0,   270,    27,     0,   271,     0,     0,     0,     0,
       0,   272,     0,     0,   273,     0,     0,   274,     0,   275,
       0,     0,     0,     0,     0,     0,    44,     0,     0,     0,
     276,   277,   278,     0,     0,   279,     0,     0,     0,     0,
       0,     0,     0,     0,   280,     0,    59,    60,     0,   281,
       0,   282,     0,     0,   283,     0,     0,     0,     0,     0,
      70,    71,    72,    73,    74,    75,    76,    77,    78,    79,
      80,    81,     0,     0,     0,    85,     0,     0,     0,     0,
       0,    91,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
       0,     0,     0,     0,   633,     0,   284,     0,     0,     0,
       0,     0,     0,     0,   829,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   285,     0,     0,     0,   286,   287,
       0,     0,     0,     0,   288,   289,   290,     0,   291,   292,
     293,     0,     0,     0,   125,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,   530,     0,     0,     0,     0,     0,   296,     0,
       0,     0,     0,   375,   221,     6,     0,     0,  2092,     0,
     299,   222,   223,   224,     0,     0,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     257,   258,   259,   260,     0,     0,     0,     0,   261,   262,
       0,     0,     0,     0,     0,     0,     0,     0,   263,   264,
     265,     0,     0,     0,   266,   267,   268,     0,     0,   269,
       0,     0,     0,     0,     0,     0,     0,   270,    27,     0,
     271,     0,     0,     0,     0,     0,   272,     0,     0,   273,
       0,     0,   274,     0,   275,     0,     0,     0,     0,     0,
       0,    44,     0,     0,     0,   276,   277,   278,     0,     0,
     279,     0,     0,     0,     0,     0,     0,     0,     0,   280,
       0,    59,    60,     0,   281,     0,   282,     0,     0,   283,
       0,     0,     0,     0,     0,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,     0,     0,     0,
      85,     0,     0,     0,     0,     0,    91,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,     0,     0,     0,     0,   633,
       0,   284,     0,     0,     0,     0,     0,     0,     0,   832,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   285,
       0,     0,     0,   286,   287,     0,     0,     0,     0,   288,
     289,   290,     0,   291,   292,   293,     0,     0,     0,   125,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   294,   530,     0,     0,
       0,     0,     0,   296,   221,   177,   405,     0,   375,     0,
       0,   222,   223,   224,     0,   299,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   242,   399,   244,   245,   246,   247,   248,
     249,   250,   251,     0,     0,     0,     0,     0,     0,     0,
       0,   406,   407,   408,   409,   410,   411,   412,   413,   414,
     257,   258,   259,   260,   415,   416,   417,   418,   261,     0,
       0,     0,   419,   420,   421,   422,     0,     0,     0,     0,
       0,   423,     0,   424,   266,   267,   268,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   270,    27,   425,
     271,     0,   426,   221,   177,   405,     0,     0,     0,     0,
     222,   223,   224,     0,     0,   225,   226,   227,   228,   229,
     230,   231,   232,   233,   234,   235,   236,   237,   238,   239,
     240,   241,   242,   399,   244,   245,   246,   247,   248,   249,
     250,   251,     0,     0,     0,     0,     0,     0,     0,     0,
    1696,   407,   408,   409,   410,   411,   412,   413,   414,   257,
     258,   259,   260,   415,   416,   417,   418,   261,     0,     0,
       0,   419,   420,   421,   422,     0,     0,     0,     0,     0,
     423,     0,   424,   266,   267,   268,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   270,    27,   425,   271,
       0,   426,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   285,
     427,   428,   429,   286,     0,     0,     0,     0,     0,   288,
     289,   290,   430,   291,   292,   293,   431,     0,   432,   125,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   294,  1981,     0,     0,
       0,     0,     0,   296,     0,     0,     0,     0,   375,     0,
       0,     0,  1982,     0,     0,   299,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   729,
     629,   630,   631,   632,     0,     0,     0,     0,   633,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1003,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   285,   427,
     428,   429,   286,     0,     0,     0,     0,     0,   288,   289,
     290,   430,   291,   292,   293,   431,     0,   432,   125,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   294,   400,     0,     0,     0,
       0,     0,   296,     0,     0,     0,     0,   375,   221,   177,
     405,  1863,     0,     0,   299,   222,   223,   224,     0,     0,
     225,   226,   227,   228,   229,   230,   231,   232,   233,   234,
     235,   236,   237,   238,   239,   240,   241,   242,   399,   244,
     245,   246,   247,   248,   249,   250,   251,     0,     0,     0,
       0,     0,     0,     0,     0,   406,   407,   408,   409,   410,
     411,   412,   413,   414,   257,   258,   259,   260,   415,   416,
     417,   418,   261,     0,     0,     0,   419,   420,   421,   422,
       0,     0,     0,     0,     0,   423,     0,   424,   266,   267,
     268,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   270,    27,   425,   271,     0,   426,   221,   177,     0,
       0,     0,     0,     0,   222,   223,   224,     0,     0,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   399,   244,   245,
     246,   247,   248,   249,   250,   251,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   257,   258,   259,   260,     0,     0,     0,
       0,   261,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   266,   267,   268,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     270,    27,     0,   271,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   285,   427,   428,   429,   286,     0,     0,
       0,     0,     0,   288,   289,   290,   430,   291,   292,   293,
     431,     0,   432,   125,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     294,   400,     0,     0,     0,     0,     0,   296,     0,     0,
       0,     0,   375,     0,     0,     0,     0,     0,     0,   299,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1004,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   285,     0,     0,     0,   286,     0,     0,     0,
       0,     0,   288,   289,   290,     0,   291,   292,   293,     0,
       0,     0,   125,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   294,
     400,     0,     0,     0,     0,     0,   296,     0,     0,     0,
       0,   375,   221,   177,     0,   657,     0,     0,   299,   222,
     223,   224,     0,     0,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   399,   244,   245,   246,   247,   248,   249,   250,
     251,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   257,   258,
     259,   260,     0,     0,     0,     0,   261,     7,     8,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   266,   267,   268,     0,     0,     0,     0,     0,
       0,     0,   221,   177,     0,   270,    27,   923,   271,   222,
     223,   224,     0,     0,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   399,   244,   245,   246,   247,   248,   249,   250,
     251,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   257,   258,
     259,   260,     0,     0,     0,     0,   261,     0,     0,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,   266,   267,   268,    45,    46,    47,    48,     0,
       0,     0,     0,    50,     0,   270,    27,     0,   271,     0,
       0,     0,   804,    58,     0,     0,    61,   805,     0,   806,
     807,     0,   808,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   285,     0,     0,
      82,   286,     0,     0,     0,     0,     0,   288,   289,   290,
       0,   291,   292,   293,     0,     0,     0,   125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   101,
     102,   103,     0,     0,   675,   676,     0,     0,     0,     0,
       0,   296,     0,     0,     0,     0,   677,     0,     0,     0,
     342,     0,     0,   299,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,     0,     0,     0,     0,   633,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1050,   285,     0,     0,
       0,   286,     0,     0,     0,     0,     0,   288,   289,   290,
       0,   291,   292,   293,     0,     0,  1011,   125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,   400,     0,     0,     0,     0,
       0,   296,   221,   177,     0,     0,   375,     0,     0,   222,
     223,   224,     0,   299,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   399,   244,   245,   246,   247,   248,   249,   250,
     251,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   257,   258,
     259,   260,     0,     0,     0,     0,   261,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   266,   267,   268,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   270,    27,     0,   271,   221,
     177,     0,  1396,     0,     0,     0,   222,   223,   224,     0,
       0,   225,   226,   227,   228,   229,   230,   231,   232,   233,
     234,   235,   236,   237,   238,   239,   240,   241,   242,   399,
     244,   245,   246,   247,   248,   249,   250,   251,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       8,     0,     0,     0,     0,   257,   258,   259,   260,     0,
       0,     0,     0,   261,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   266,
     267,   268,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,    27,     0,   271,     0,     0,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   729,   629,   630,   631,   632,     0,   285,     0,     0,
     633,   286,     0,     0,     0,     0,     0,   288,   289,   290,
    1161,   291,   292,   293,     0,     0,     0,   125,     0,     0,
       0,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,   294,   400,     0,    45,    46,    47,
      48,   296,     0,     0,     0,    50,   375,  1148,     0,     0,
       0,     0,     0,   299,   804,    58,     0,     0,    61,   805,
       0,   806,   807,     0,   808,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    82,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   285,     0,     0,     0,   286,     0,
       0,     0,     0,     0,   288,   289,   290,     0,   291,   292,
     293,   101,   102,   103,   125,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,   400,     0,     0,     0,     0,     0,   296,   221,
     177,     0,  1571,   375,     0,     0,   222,   223,   224,     0,
     299,   225,   226,   227,   228,   229,   230,   231,   232,   233,
     234,   235,   236,   237,   238,   239,   240,   241,   242,   399,
     244,   245,   246,   247,   248,   249,   250,   251,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1028,     0,
       0,     0,     0,     0,     0,   257,   258,   259,   260,     0,
       0,     0,     0,   261,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   266,
     267,   268,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   270,    27,     0,   271,   221,   177,     0,  1632,
       0,     0,     0,   222,   223,   224,     0,     0,   225,   226,
     227,   228,   229,   230,   231,   232,   233,   234,   235,   236,
     237,   238,   239,   240,   241,   242,   399,   244,   245,   246,
     247,   248,   249,   250,   251,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   257,   258,   259,   260,     0,     0,     0,     0,
     261,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   266,   267,   268,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   270,
      27,     0,   271,     0,     0,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,   285,     0,     0,   633,   286,     0,
       0,     0,     0,     0,   288,   289,   290,  1202,   291,   292,
     293,     0,     0,     0,   125,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,   400,     0,     0,     0,     0,     0,   296,     0,
     221,   177,     0,   375,     0,     0,     0,   222,   223,   224,
     299,     0,   225,   226,   227,   228,   229,   230,   231,   232,
     233,   234,   235,   236,   237,   238,   239,   240,   241,   242,
     399,   244,   245,   246,   247,   248,   249,   250,   251,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   285,     0,     0,     0,   286,   257,   258,   259,   260,
       0,   288,   289,   290,   261,   291,   292,   293,     0,     0,
       0,   125,     0,     0,     0,     0,     0,     0,     0,     0,
     266,   267,   268,     0,     0,     0,     0,     0,   294,   400,
       0,     0,     0,   270,    27,   296,   271,   221,   177,     0,
     375,     0,     0,     0,   222,   223,   224,   299,     0,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   399,   244,   245,
     246,   247,   248,   249,   250,   251,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   257,   258,   259,   260,     0,     0,     0,
       0,   261,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   266,   267,   268,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     270,    27,     0,   271,     0,     0,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   729,
     629,   630,   631,   632,     0,   285,     0,     0,   633,   286,
       0,     0,     0,     0,     0,   288,   289,   290,  1212,   291,
     292,   293,     0,     0,     0,   125,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   294,   400,     0,     0,     0,     0,     0,   296,
       0,   221,   177,     0,   375,  1687,     0,     0,   222,   223,
     224,   299,     0,   225,   226,   227,   228,   229,   230,   231,
     232,   233,   234,   235,   236,   237,   238,   239,   240,   241,
     242,   399,   244,   245,   246,   247,   248,   249,   250,   251,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   285,     0,     0,     0,   286,   257,   258,   259,
     260,     0,   288,   289,   290,   261,   291,   292,   293,     0,
       0,     0,   125,     0,     0,     0,     0,     0,     0,     0,
       0,   266,   267,   268,     0,     0,     0,     0,     0,   294,
     400,     0,     0,     0,   270,    27,   296,   271,   221,   177,
       0,   375,  2031,     0,     0,   222,   223,   224,   299,     0,
     225,   226,   227,   228,   229,   230,   231,   232,   233,   234,
     235,   236,   237,   238,   239,   240,   241,   242,   399,   244,
     245,   246,   247,   248,   249,   250,   251,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     7,     8,
       0,     0,     0,     0,   257,   258,   259,   260,     0,     0,
       0,     0,   261,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   266,   267,
     268,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   270,    27,     0,   271,     0,     0,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,     0,   285,     0,     0,   633,
     286,     0,     0,     0,     0,     0,   288,   289,   290,  1213,
     291,   292,   293,     0,     0,     0,   125,     0,     0,     0,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,   294,   400,     0,    45,    46,    47,    48,
     296,     0,     0,     0,    50,   375,     0,     0,     0,  2091,
       0,     0,   299,   804,    58,     0,     0,    61,   805,     0,
     806,   807,     0,   808,     7,     8,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    82,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   285,     0,     0,     0,   286,     0,     0,
       0,     0,     0,   288,   289,   290,     0,   291,   292,   293,
     101,   102,   103,   125,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     7,     8,     0,     0,
     294,   400,     0,     0,     0,     0,     0,   296,     0,     0,
       0,     0,   375,     0,     0,     0,     0,     0,     0,   299,
       0,     0,     0,     0,     0,     0,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,     0,
       0,     0,    45,    46,    47,    48,     0,     0,     0,     0,
      50,     0,     0,     0,     0,     0,     0,  1030,     0,   804,
      58,     0,     0,    61,   805,     0,   806,   807,     0,   808,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    82,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,     0,     0,     0,    45,    46,    47,    48,     7,     8,
       0,     0,    50,     0,     0,     0,   101,   102,   103,     0,
       0,   804,    58,     0,     0,    61,   805,     0,   806,   807,
       0,   808,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    82,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       7,     8,   633,     0,     0,     0,     0,     0,   101,   102,
     103,     0,  1214,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1031,     0,     0,     0,     0,     0,     0,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,     0,     0,     0,    45,    46,    47,    48,
       0,     0,     0,     0,    50,     0,     0,     0,     0,     0,
       0,     0,     0,   804,    58,     0,     0,    61,   805,     0,
     806,   807,     0,   808,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1032,     0,     0,     0,     0,
       0,    82,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,     0,     0,     0,    45,    46,
      47,    48,     7,     8,     0,     0,    50,     0,     0,     0,
     101,   102,   103,     0,     0,   804,    58,     0,     0,    61,
     805,     0,   806,   807,     0,   808,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    82,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,     0,     0,     7,     8,   633,     0,     0,     0,
       0,     0,   101,   102,   103,     0,  1215,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1086,     0,     0,
       0,     0,     0,     0,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,     0,     0,     0,
      45,    46,    47,    48,     0,     0,     0,     0,    50,     0,
       0,     0,     0,     0,     0,     0,     0,   804,    58,     0,
       0,    61,   805,     0,   806,   807,     0,   808,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1088,
       0,     0,     0,     0,     0,    82,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,     0,
       0,     0,    45,    46,    47,    48,     7,     8,     0,     0,
      50,     0,     0,     0,   101,   102,   103,     0,     0,   804,
      58,     0,     0,    61,   805,     0,   806,   807,     0,   808,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    82,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   729,   629,   630,   631,   632,     0,     0,     7,     8,
     633,     0,     0,     0,     0,     0,   101,   102,   103,     0,
    1216,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1298,     0,     0,     0,     0,     0,     0,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,     0,     0,     0,    45,    46,    47,    48,     0,     0,
       0,     0,    50,     0,     0,     0,     0,     0,     0,     0,
       0,   804,    58,     0,     0,    61,   805,     0,   806,   807,
       0,   808,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1300,     0,     0,     0,     0,     0,    82,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,     0,     0,     0,    45,    46,    47,    48,
       7,     8,     0,     0,    50,     0,     0,     0,   101,   102,
     103,     0,     0,   804,    58,     0,     0,    61,   805,     0,
     806,   807,     0,   808,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    82,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
       0,     0,     7,     8,   633,     0,     0,     0,     0,     0,
     101,   102,   103,     0,  1221,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1301,     0,     0,     0,     0,
       0,     0,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,     0,     0,     0,    45,    46,
      47,    48,     0,     0,     0,     0,    50,     0,     0,     0,
       0,     0,     0,     0,     0,   804,    58,     0,     0,    61,
     805,     0,   806,   807,     0,   808,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1320,     0,     0,
       0,     0,     0,    82,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,     0,     0,     0,
      45,    46,    47,    48,     7,     8,     0,     0,    50,     0,
       0,     0,   101,   102,   103,     0,     0,   804,    58,     0,
       0,    61,   805,     0,   806,   807,     0,   808,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    82,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   729,
     629,   630,   631,   632,     0,     0,     7,     8,   633,     0,
       0,     0,     0,     0,   101,   102,   103,     0,  1222,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1331,
       0,     0,     0,     0,     0,     0,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,     0,
       0,     0,    45,    46,    47,    48,     0,     0,     0,     0,
      50,     0,     0,     0,     0,     0,     0,     0,     0,   804,
      58,     0,     0,    61,   805,     0,   806,   807,     0,   808,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1354,     0,     0,     0,     0,     0,    82,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,     0,     0,     0,    45,    46,    47,    48,     7,     8,
       0,     0,    50,     0,     0,     0,   101,   102,   103,     0,
       0,   804,    58,     0,     0,    61,   805,     0,   806,   807,
       0,   808,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    82,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       7,     8,   633,     0,     0,     0,     0,     0,   101,   102,
     103,     0,  1224,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1391,     0,     0,     0,     0,     0,     0,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,     0,     0,     0,    45,    46,    47,    48,
       0,     0,     0,     0,    50,     0,     0,     0,     0,     0,
       0,     0,     0,   804,    58,     0,     0,    61,   805,     0,
     806,   807,     0,   808,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1563,     0,     0,     0,     0,
       0,    82,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,     0,     0,     0,    45,    46,
      47,    48,     0,     0,     0,     0,    50,     0,     0,     0,
     101,   102,   103,     0,     0,   804,    58,     0,     0,    61,
     805,     0,   806,   807,     0,   808,     0,     0,     0,     0,
       0,    -4,     1,     0,     0,    -4,     0,     0,     0,     0,
       0,     0,     0,    82,    -4,    -4,     0,     0,     0,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,     0,     0,     0,
       0,   633,   101,   102,   103,     0,     0,     0,    -4,    -4,
      -4,  1346,     0,     0,     0,     0,     0,  2215,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    -4,
      -4,    -4,     0,     0,     0,     0,    -4,    -4,     0,     0,
       0,     0,    -4,     0,     0,     0,     0,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,     0,    -4,    -4,     0,    -4,     0,
       0,     0,     0,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,  2259,
       0,    -4,    -4,    -4,    -4,    -4,     0,     0,    -4,     0,
      -4,     0,    -4,    -4,     0,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,     0,
       0,    -4,    -4,    -4,     0,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,     0,     0,     0,    -4,    -4,    -4,     0,     0,     0,
      -4,     0,     0,     0,     0,    -4,    -4,    -4,    -4,     0,
       0,    -4,     0,    -4,     0,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,     0,
       6,     0,     0,     0,     0,    -4,    -4,    -4,    -4,     7,
       8,     0,     0,     0,     0,     0,     0,    -4,     0,    -4,
      -4,     0,     0,     0,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,     0,     9,    10,    11,   633,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1372,     0,     0,     0,
       0,     0,     0,     0,    12,    13,    14,     0,     0,     0,
       0,    15,    16,     0,     0,     0,     0,    17,     0,     0,
       0,     0,    18,    19,    20,    21,    22,    23,    24,     0,
      25,    26,     0,    27,     0,     0,     0,     0,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,     0,     0,    44,    45,    46,    47,
      48,     0,     0,    49,     0,    50,     0,    51,    52,     0,
      53,    54,    55,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,     0,     0,    67,    68,    69,     0,
      70,    71,    72,    73,    74,    75,    76,    77,    78,    79,
      80,    81,    82,    83,    84,    85,    86,    87,    88,    89,
      90,    91,    92,    93,    94,    95,     0,     0,     0,    96,
      97,    98,     0,     0,     0,    99,     0,     0,     0,     0,
     100,   101,   102,   103,   177,   405,   104,     0,   105,     0,
     106,   107,   108,   109,   110,   111,   112,   113,   114,   115,
     116,   117,   118,   119,     0,     0,     0,     0,     0,     0,
     120,   121,   122,   123,     0,     0,     0,     0,     0,     0,
       0,     0,   124,     0,   125,   126,     0,     0,     0,     0,
     406,   407,   408,   409,   410,   411,   412,   413,   414,     0,
       0,     0,     0,   415,   416,   417,   418,     0,     0,   405,
       0,   419,   420,   421,   422,     7,     8,     0,     0,     0,
     423,     0,   424,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   425,     0,
       0,   426,     0,     0,     0,   183,     0,     0,   184,     0,
       0,   185,     0,   186,   406,   407,   408,   409,   410,   411,
     412,   413,   414,     0,    48,     0,     0,   415,   416,   417,
     418,     0,     0,     0,     0,   419,   420,   421,   422,     0,
       0,     0,     0,     0,   423,   460,   424,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   425,     0,     0,   426,     0,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
       0,     0,     0,    45,    46,    47,    48,     0,     0,     0,
       0,    50,     0,     0,     0,     0,     0,     0,     0,     0,
     804,    58,     0,     0,    61,   805,     0,   806,   807,     0,
     808,     7,     8,     0,  1094,     0,     0,     0,     0,   427,
     428,   429,     0,     0,     0,     0,     0,     0,    82,     0,
       0,   430,  1095,     0,     0,   431,     0,   432,   125,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,   101,   102,   103,
       0,   633,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1455,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   427,   428,   429,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   430,     0,     0,     0,   431,
       0,   432,     0,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,     0,     0,     0,    45,
      46,    47,    48,     0,     0,     0,     0,    50,     0,     0,
       0,     0,     0,     0,     0,     0,   804,    58,     0,     0,
      61,   805,     0,   806,   807,     0,   808,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    82,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,     0,
       0,     0,     0,   101,   102,   103,     0,  1460,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   729,   629,   630,   631,   632,     0,     0,     0,     0,
     633,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1565,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   729,   629,   630,   631,   632,     0,
       0,     0,     0,   633,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1566,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,     0,     0,     0,     0,   633,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1608,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,     0,     0,     0,     0,   633,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1740,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1741,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   729,   629,   630,   631,
     632,     0,     0,     0,     0,   633,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1742,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   729,
     629,   630,   631,   632,     0,     0,     0,     0,   633,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1892,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,     0,     0,     0,
       0,   633,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2017,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
       0,     0,     0,     0,   633,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2018,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2052,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   729,   629,   630,   631,   632,     0,     0,     0,     0,
     633,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2125,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   729,   629,   630,   631,   632,     0,
       0,     0,     0,   633,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2140,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,     0,     0,     0,     0,   633,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2142,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,     0,     0,     0,     0,   633,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2181,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  2182,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   729,   629,   630,   631,
     632,     0,     0,     0,     0,   633,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2196,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   729,
     629,   630,   631,   632,     0,     0,     0,     0,   633,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2227,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,     0,     0,     0,
       0,   633,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2248,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
       0,     0,     0,     0,   633,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2253,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,     0,
       0,     0,     0,   865,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,     0,     0,     0,     0,   633,     0,     0,     0,
       0,     0,  1129,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   729,   629,   630,   631,
     632,     0,     0,     0,     0,   633,     0,     0,     0,     0,
       0,  1188,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
       0,     0,     0,     0,   633,     0,     0,     0,     0,     0,
    1237,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   729,   629,   630,   631,   632,     0,
       0,     0,     0,   633,     0,     0,     0,     0,     0,  1238,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,     0,     0,     0,     0,  1290,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,     0,     0,     0,
       0,   633,     0,     0,     0,     0,     0,  1329,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   729,   629,   630,   631,   632,     0,     0,     0,     0,
     633,     0,     0,     0,     0,     0,  1341,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,     0,     0,     0,     0,   633,
       0,     0,     0,     0,     0,  1402,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   729,
     629,   630,   631,   632,     0,     0,     0,     0,   633,     0,
       0,     0,     0,     0,  1422,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,     0,
       0,     0,     0,  1458,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,     0,     0,     0,     0,   633,     0,     0,     0,
       0,     0,  1510,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   729,   629,   630,   631,
     632,     0,     0,     0,     0,   633,     0,     0,     0,     0,
       0,  1511,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
       0,     0,     0,     0,   633,     0,     0,     0,     0,     0,
    1512,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   729,   629,   630,   631,   632,     0,
       0,     0,     0,   633,     0,     0,     0,     0,     0,  1515,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,     0,     0,     0,     0,  1516,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,     0,     0,     0,
       0,   633,     0,     0,     0,     0,     0,  1517,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   729,   629,   630,   631,   632,     0,     0,     0,     0,
     633,     0,     0,     0,     0,     0,  1519,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,     0,     0,     0,     0,   633,
       0,     0,     0,     0,     0,  1522,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   729,
     629,   630,   631,   632,     0,     0,     0,     0,   633,     0,
       0,     0,     0,     0,  1567,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,     0,
       0,     0,     0,  1638,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,     0,     0,     0,     0,   633,     0,     0,     0,
       0,     0,  1751,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   729,   629,   630,   631,
     632,     0,     0,     0,     0,   633,     0,     0,     0,     0,
       0,  1808,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
       0,     0,     0,     0,   633,     0,     0,     0,     0,     0,
    1809,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   729,   629,   630,   631,   632,     0,
       0,     0,     0,   633,     0,     0,     0,     0,     0,  1950,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,     0,     0,     0,     0,  1961,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,     0,     0,     0,
       0,   633,     0,     0,     0,     0,     0,  1997,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   729,   629,   630,   631,   632,     0,     0,     0,     0,
     633,     0,     0,     0,     0,     0,  2032,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,     0,     0,     0,     0,   633,
       0,     0,     0,     0,     0,  2077,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   729,
     629,   630,   631,   632,     0,     0,     0,     0,   633,     0,
       0,     0,     0,     0,  2087,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,     0,
       0,     0,     0,  2102,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,     0,     0,     0,     0,   633,     0,     0,     0,
       0,     0,  2126,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   729,   629,   630,   631,
     632,     0,     0,     0,     0,   633,     0,     0,     0,     0,
       0,  2141,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
       0,     0,     0,     0,   633,     0,     0,     0,     0,     0,
    2165,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   729,   629,   630,   631,   632,     0,
       0,     0,     0,   633,     0,     0,     0,     0,     0,  2169,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,     0,     0,     0,     0,  2170,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,     0,     0,     0,
       0,   633,     0,     0,     0,     0,     0,  2195,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   729,   629,   630,   631,   632,     0,     0,     0,     0,
     633,     0,     0,     0,     0,     0,  2199,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,     0,     0,     0,     0,   633,
       0,     0,     0,     0,     0,  2232,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   729,
     629,   630,   631,   632,     0,     0,     0,     0,   633,     0,
       0,     0,     0,     0,  2233,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,     0,
       0,     0,     0,  2241,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,     0,     0,     0,     0,   633,     0,     0,     0,
       0,     0,  2266,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   729,   629,   630,   631,
     632,     0,     0,     0,     0,   633,     0,     0,     0,     0,
       0,  2291,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
       0,     0,     0,     0,   633,     0,     0,     0,     0,     0,
    2292,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   729,   629,   630,   631,   632,     0,
       0,     0,     0,   633,     0,     0,     0,     0,   766,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,     0,     0,     0,
       0,   633,     0,     0,     0,     0,   995,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,     0,     0,     0,     0,   633,
       0,     0,     0,     0,  2070,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,     0,
       0,  1060,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
       0,     0,     0,     0,   633,     0,     0,     0,  1105,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,     0,     0,     0,
       0,   633,     0,     0,     0,  1269,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   729,
     629,   630,   631,   632,     0,     0,     0,     0,   633,     0,
       0,     0,  1330,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   729,   629,   630,   631,
     632,     0,     0,     0,     0,   633,     0,     0,     0,  1332,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,     0,     0,  1344,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     729,   629,   630,   631,   632,     0,     0,     0,     0,   633,
       0,     0,     0,  1345,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   729,   629,   630,
     631,   632,     0,     0,     0,     0,   633,     0,     0,     0,
    1437,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   729,   629,   630,   631,   632,     0,
       0,     0,     0,   633,     0,     0,     0,  1451,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   729,   629,   630,   631,   632,     0,     0,     0,     0,
     633,     0,     0,     0,  1667,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,     0,
       0,  1767,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   729,   629,   630,   631,   632,
       0,     0,     0,     0,   633,     0,     0,     0,  1815,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   729,   629,   630,   631,   632,     0,     0,     0,
       0,   633,     0,     0,     0,  2009,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   729,
     629,   630,   631,   632,     0,     0,     0,     0,   633,     0,
       0,     0,  2060,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   729,   629,   630,   631,
     632,     0,     0,     0,     0,   633,     0,     0,     0,  2078,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,   845,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,   846,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,   847,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,   849,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,   850,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,   851,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,   853,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,   854,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,   855,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,   856,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,   857,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,   858,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,   859,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,   862,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,   863,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,   864,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,   942,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,   976,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1017,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1037,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1045,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1047,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1048,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1054,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1055,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1093,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1104,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1166,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1170,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1183,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1268,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1278,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1279,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1280,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1289,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1291,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1292,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1328,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1347,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1349,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1390,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1436,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1450,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1668,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1707,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1754,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1766,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1878,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1880,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1884,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1891,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1951,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  1960,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  1980,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  2059,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  2123,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  2124,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  2137,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633,     0,  2247,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   729,   629,
     630,   631,   632,     0,     0,     0,     0,   633,     0,  2274,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   729,   629,   630,   631,   632,     0,     0,
       0,     0,   633
};

static const yytype_int16 yycheck[] =
{
       3,   335,   787,    71,    72,   165,    74,  1317,   793,     3,
     672,   673,  1526,  1321,   151,  1846,     4,  1848,     4,     6,
      65,     5,     5,     4,    27,     5,     4,    99,     5,  2035,
       4,     4,     7,   111,    27,     4,   470,     7,     6,     6,
     111,     4,  2067,  1835,     6,     6,     6,     6,     6,     6,
       4,   149,     6,    68,    57,   111,     6,     6,     6,   111,
     255,   256,   255,   256,     4,   169,   170,   170,   108,     9,
     105,   111,   255,   256,   267,     4,     9,   272,   271,     4,
       4,     9,   138,    86,   124,   108,   138,     4,   111,   124,
     105,    94,     7,   276,  2119,   108,    99,   200,   111,   112,
     113,   104,   267,     0,   269,   203,     9,   268,  1900,    26,
       4,   124,   115,   216,   217,   276,     4,   255,   256,   151,
      37,    38,     7,    97,   156,   157,   158,   273,    14,   267,
     276,     9,    26,   271,   268,   255,   256,   209,    26,   255,
     256,     9,   276,    37,    38,     6,   218,   268,   151,    37,
      38,   105,   273,   156,   157,   158,   276,   267,   152,     6,
     276,   268,   165,   115,     6,   117,   255,   256,   268,   276,
     255,   256,   204,   268,     4,   270,   276,   267,   271,   269,
       8,   276,   195,   273,  2190,     6,   276,   276,   220,   267,
       9,   276,     6,   255,   256,     6,   267,   114,   115,   151,
     267,   204,   269,   637,   264,   265,   209,   111,   176,   276,
     213,   255,   256,   273,   276,   218,   219,   220,   263,   264,
     265,   268,     7,   270,   271,  2250,   114,   115,   188,   188,
     182,   267,   276,   255,   256,   271,   188,   211,     7,   284,
     267,     8,   215,   347,   268,  1759,   270,   319,   320,   321,
     238,   267,   276,   108,   276,   359,   111,   238,   113,  2284,
     238,   365,   366,   367,   238,   240,   241,   242,   243,   238,
     338,   108,   340,  1583,   111,   238,   267,   280,   346,   347,
     352,   353,   354,   269,   271,   271,   274,   271,   271,   275,
     271,   271,   295,   271,   271,   298,   299,   271,   238,   733,
     267,   373,     6,   273,   271,   268,   299,   270,     6,   271,
     271,   314,   315,   271,   271,   318,   319,   320,   321,  1104,
    1105,   271,   271,   271,   264,   265,   329,   267,     6,   269,
     333,   271,   335,   273,   267,   439,   269,   441,   267,   267,
     273,   269,   267,   267,     6,   273,   349,   350,   452,   352,
     353,   354,   267,     6,   269,   240,   241,   242,   243,   270,
     190,   191,   192,   193,   267,   276,   269,   801,     6,   111,
     373,   113,   202,   376,   204,   205,   206,   207,   208,   264,
     265,     6,   212,   213,   818,   215,   264,   265,   273,   267,
    2221,   269,   270,     6,   828,   273,   264,   265,   270,   267,
     267,   269,   269,   268,   276,   273,     7,   269,   255,   256,
       7,   276,   444,   255,   256,   575,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,   255,   256,   250,   251,   266,   250,
     251,   444,   272,   446,   272,   264,   265,   267,   267,   269,
     269,   271,   455,   456,   273,   240,   241,   242,   243,   268,
     267,   270,   268,     4,   270,   267,   269,   276,   471,   271,
     276,   240,   241,   242,   243,   478,   580,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,   264,   265,   267,   149,   266,
       4,   504,   267,   255,   256,   272,   268,   459,   270,   268,
     944,   255,   256,   268,   276,   271,   167,   276,   268,   275,
     592,   276,    26,  1185,   276,   271,   276,   530,   267,   180,
     181,   182,   276,    37,    38,   186,   187,   569,   268,   571,
     272,   573,   574,  2057,   276,   268,   276,   267,   105,   255,
     256,   108,   555,   276,   111,   267,   113,   661,   267,   663,
     664,   564,   565,   595,   596,   271,   569,   124,   571,   572,
     573,   574,   575,   264,   265,   108,   680,   737,   111,   582,
     113,   267,   255,   256,   255,   256,   267,   691,   591,   592,
     593,   124,   595,   596,   597,   598,   128,   600,   271,   602,
     271,   267,   670,   671,     8,   598,   267,   600,   676,   267,
     114,   115,   267,   154,   155,   156,   157,   721,   159,   160,
     267,   272,   272,   264,   265,   628,   276,   267,   169,   105,
     271,   634,   108,     8,   175,   111,   273,   111,   275,   240,
     241,   242,   243,   240,   241,   242,   243,   599,   124,   271,
     787,   149,   272,   656,   657,   272,   276,     6,     4,   276,
    1322,  1323,   766,   264,   265,     6,     7,   264,   265,   167,
     264,   265,  1106,   267,   267,   269,   269,   271,   672,   673,
      26,     6,   180,   181,   182,   154,   155,   113,   186,   187,
     159,    37,    38,   268,   697,   270,   200,   201,   701,   702,
     268,   267,   270,   271,   736,   708,   738,   739,   740,   741,
     742,   743,   267,   745,   746,   747,   748,   255,   256,   751,
     752,   753,   257,   258,   259,   260,   261,   730,   267,   271,
     269,   266,   735,   736,   737,   738,   739,   740,   741,   742,
     743,   271,   745,   746,   747,   748,   749,   149,   751,   752,
     753,   754,   755,   260,   261,   758,   272,   111,   267,   266,
     276,   754,   807,   108,   267,   167,   271,  1552,   114,   115,
     154,   155,   272,   776,   272,   159,   276,   272,   180,   181,
     182,   276,   272,   271,   186,   187,   276,   264,   265,   792,
     267,   271,   269,   825,     4,   798,   264,   265,   750,   267,
     272,   269,   272,    57,   276,   837,   276,   271,     4,   272,
     272,   814,   815,   276,   276,   111,    26,   820,  1252,   822,
    1254,   272,   825,   826,   108,   276,   272,    37,    38,   271,
     276,   272,   835,  1267,   837,   276,   973,   271,   111,   111,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,  1643,     4,
       4,     6,   266,  1297,   268,   868,   270,   870,  1653,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,   108,     4,     4,
     272,   266,   844,   268,   276,   999,   272,     6,   149,   267,
     276,   267,   272,   906,   114,   115,   276,   272,  2216,   267,
     272,   276,     6,   916,   276,   272,   167,   272,   269,   276,
     267,   276,  1059,  1357,   149,   269,  1360,  1361,   931,   180,
     181,   182,   271,  2243,  1002,   186,   187,     6,     6,     6,
     272,  1009,   167,   946,   276,  1013,   272,     6,     6,   272,
     276,  1385,  2260,   276,   272,   180,   181,   182,   276,   962,
    2270,   186,   187,     6,   275,   219,   272,  1104,  1105,   272,
     276,   974,   272,   276,  1408,     6,   276,   272,   272,   931,
     983,   276,   276,   272,  1121,   272,   271,   276,     3,   276,
     200,   201,   995,   255,   256,   257,   258,   259,   260,   261,
     275,  1435,   272,   272,   266,   272,   276,   276,   272,   276,
     267,     9,   276,   272,    29,  1449,   272,   276,   267,   272,
     276,   272,  1456,   276,   272,   272,   280,   272,   276,   276,
     271,   276,   272,   272,   986,   272,   276,   276,   272,   276,
     272,   272,   276,   267,   276,   276,   203,   272,   267,    64,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,   271,   318,   272,   272,   266,   272,   276,
     276,   203,   276,   267,   267,   329,   267,   203,  1412,   333,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,  1163,  1099,   111,   272,   266,
     271,  1133,   276,   272,  1107,   120,   272,   276,   138,   267,
     276,   267,  1115,   267,   267,   203,   271,   267,   267,   267,
     271,   267,     4,     6,   271,  1128,   269,     6,  1790,  1791,
    1133,  1268,  1269,   271,   271,   271,   151,     6,   271,     7,
     271,   156,   157,   158,   271,     6,   271,   271,   269,   269,
     165,   269,     6,   267,   267,   203,  1108,   267,   269,   271,
     267,  1164,  1165,   267,  1167,  1168,  1169,   267,  1171,  1172,
    1173,  1174,  1175,  1176,  1177,   267,  1179,  1180,  1181,     6,
     267,     6,   271,     4,     5,     8,     6,     6,   267,   204,
       8,  1185,     7,   271,     6,  1227,  1228,   271,   271,     6,
     271,   455,   456,   100,   276,   220,   272,     7,     6,     6,
     271,   276,   268,   273,   271,    68,   271,   471,   271,   271,
     271,   271,   271,  1226,  1227,  1228,   271,   271,   266,    50,
      51,    52,    53,    54,    55,    56,    57,    58,     8,     7,
       7,   267,    63,    64,    65,    66,   268,   262,     6,     6,
      71,    72,    73,    74,   271,     7,  1259,     7,     6,    80,
       6,    82,   272,   200,   271,   270,   272,   282,   283,   272,
       6,   268,  1275,  1276,  1277,   271,     7,    98,   273,     6,
     101,   269,   267,     6,   105,   271,     6,   108,     6,   271,
     111,     6,   113,     6,   268,     7,   269,     7,     7,  1436,
    1437,     7,     7,   124,     7,     7,  1338,     7,     7,     7,
       7,     7,  1646,     7,     7,     7,     7,     6,   572,   268,
     270,  1324,   276,   276,   145,   276,   272,   271,  1322,  1323,
     268,   276,     7,   272,     7,  1338,  1368,   591,   273,   593,
    1372,   271,   271,     4,     6,  1348,   273,  1350,  1351,  1381,
     272,  1383,   272,   149,  1386,   271,   271,     7,     6,   271,
    1363,     7,     7,     7,     6,  1368,   273,   273,   268,  1372,
     268,   276,   276,     9,   276,   268,   270,   203,  1381,   275,
    1383,     7,   170,  1386,   272,   271,     6,     6,     6,   273,
      50,    50,   267,   271,   267,   271,  1399,   267,   219,   220,
     221,   273,   273,   267,     7,  1437,     7,     7,   203,  1412,
     231,  2073,   268,   276,   235,     7,   237,   238,  1852,     7,
       7,     6,   268,     7,   276,     7,     7,     7,     7,   444,
       4,   271,   267,   123,  1437,     6,   105,   271,     6,  1442,
       6,  1444,     6,   264,   265,   460,   111,     7,     7,     6,
     271,     6,   273,     7,     7,     4,     6,   274,   268,     6,
    1463,   272,   276,   276,     6,   271,   271,   482,   271,     7,
       6,     6,     6,  1476,   267,   269,   267,  1480,     6,   271,
       6,     6,   497,   498,   273,   272,     6,     6,   270,     6,
    1442,   276,     6,   142,  1654,  1655,     6,     6,     6,     6,
       6,     6,     6,     6,     6,     6,  1643,     6,     6,  1461,
       5,  1463,   272,   268,  1582,   129,   129,   129,   203,   268,
       6,     6,   776,     4,     6,   269,  1860,  1631,   271,   271,
       7,  1635,     6,   271,     7,     6,   271,   271,     6,   272,
     272,     6,   271,  1546,  1547,  1548,   271,     6,     6,     6,
     276,  1554,  1555,  1556,   569,   276,   571,   268,   573,   574,
     575,   199,   276,   271,     6,     6,   273,     7,     6,  1521,
    1573,   272,   276,     6,     6,     4,   271,     7,     6,   267,
     595,   596,     6,   267,   267,  1588,     6,     6,   149,     6,
       5,   109,     6,   271,   271,   271,   111,   268,     6,  1602,
       6,  1604,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
     276,   276,   149,     6,   266,   149,     6,     6,  1765,     6,
     271,   271,     6,     6,   268,     6,     6,   276,     6,   276,
     271,   276,  1710,  1646,   271,     6,     6,  1679,     6,     6,
       6,  1654,  1655,     6,   271,     7,   153,  1660,     6,     5,
     271,   271,   271,   678,   271,     6,   268,     6,     6,     6,
     201,     7,   271,   271,   271,  1627,  1679,   272,   272,   694,
       6,     6,   198,   698,   699,   700,     6,   273,     7,  1692,
     268,     6,   946,     6,  1697,     6,   272,   272,     6,   272,
       6,     6,   271,  1863,     6,     6,     6,   272,     6,     6,
     268,     6,     6,     6,     6,   271,   267,     6,     6,   271,
     735,   736,   737,   738,   739,   740,   741,   742,   743,   983,
     745,   746,   747,   748,     6,   272,   751,   752,   753,   272,
    1692,   271,   271,     6,   149,   268,   761,     6,     6,   764,
     271,     6,     6,     6,     6,   770,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,  2106,     6,  1777,   271,   266,   268,   272,  1782,
    1783,     6,   271,     6,   272,   272,     6,   271,   271,  1448,
    2223,   806,   271,   808,  1513,  1705,  1790,  1791,  1830,  2036,
    1994,  1833,  1773,  1475,  1807,     3,   589,  1117,  1811,     3,
     825,     3,     3,   649,   501,  2069,  1624,  1820,     3,  1442,
    1853,  1835,   837,  1655,   825,    -1,    -1,  1830,    -1,    -1,
    1833,    -1,    -1,    -1,  1786,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1099,  1849,    -1,    -1,    -1,
    1853,    -1,    -1,    -1,    -1,    -1,    -1,  1860,    -1,  1862,
    1863,  1115,    -1,    -1,    -1,    13,    14,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1828,    -1,    -1,    -1,
      -1,    -1,    -1,  1835,  1836,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1900,    -1,    -1,
      -1,    -1,  1854,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1164,  1165,     6,  1167,  1168,  1169,    -1,  1171,  1172,  1173,
    1174,  1175,  1176,  1177,    -1,  1179,  1180,  1181,    -1,    -1,
      -1,  1934,  1935,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,  1959,   105,   106,   107,
     108,   109,   110,   111,   112,   113,   114,   115,   116,   117,
      -1,    -1,  1226,   121,   122,   123,   124,    -1,  2082,  1982,
      -1,   129,    -1,   998,    -1,  1000,  1001,    -1,    -1,    -1,
     138,   139,    -1,    -1,   142,   143,    -1,   145,   146,  1014,
     148,    -1,    -1,    -1,    -1,  1259,    -1,    -1,    -1,    -1,
      -1,  1026,    -1,    -1,    -1,    -1,    -1,  2020,   166,    -1,
      -1,  1275,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2037,    -1,  1051,    -1,    -1,  2042,
      -1,    -1,  2045,  2046,  1996,    -1,    -1,   195,   196,   197,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2067,    -1,    -1,  2070,    -1,    -1,
    1324,  2175,    -1,    -1,    -1,  1090,    -1,    -1,  2081,  2073,
      -1,    -1,    -1,  2151,    -1,    -1,     6,  2155,  2091,  2041,
      -1,    -1,    -1,    -1,  1348,    -1,  1350,  1351,    -1,    -1,
      -1,    -1,    -1,  2106,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2217,    -1,    -1,  2119,    -1,  1133,    -1,
      -1,    -1,    -1,    -1,   272,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2203,    -1,    -1,    -1,  2207,
      -1,     6,    -1,    -1,    -1,  1399,    -1,    -1,    -1,  2152,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     4,     5,    -1,    -1,  2255,  2256,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2201,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1463,
      -1,    -1,  1227,  1228,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1476,    -1,    -1,    -1,  1480,    -1,    -1,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    -1,  2191,
      -1,  2273,    63,    64,    65,    66,    -1,  2250,    -1,    -1,
      71,    72,    73,    74,    -1,    -1,  2288,  2289,    -1,    80,
      -1,    82,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2301,
    2273,    -1,    -1,    -1,    -1,    -1,    -1,    98,    -1,    -1,
     101,  2284,    -1,    -1,  1299,  2288,  2289,    -1,    -1,    -1,
      -1,    -1,  1546,  1547,  1548,    -1,    -1,    -1,  2301,    -1,
    1554,  1555,  1556,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1573,
      -1,    -1,    -1,  1338,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,  1602,    -1,
    1604,    -1,    -1,  1368,    -1,    -1,    -1,  1372,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1381,    -1,  1383,    -1,
      -1,  1386,    -1,    -1,    -1,    -1,    -1,    -1,  1393,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,   219,   220,
     221,   266,    -1,    -1,    -1,    -1,  1660,    -1,    -1,    -1,
     231,    -1,    -1,    -1,   235,    -1,   237,   238,    -1,    -1,
      -1,    -1,  1437,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1692,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
       3,     4,     5,    -1,    -1,    -1,    -1,    10,    11,    12,
      -1,    -1,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    -1,    -1,    -1,    71,    72,
      73,    74,    -1,  1777,    -1,    -1,    -1,    80,    -1,    82,
      83,    84,    85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    96,    97,    98,    99,    -1,   101,    -1,
      -1,    -1,    -1,    -1,    -1,     3,     4,    -1,     6,    -1,
      -1,    -1,    10,    11,    12,    -1,  1820,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    -1,  1849,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1862,    -1,
      -1,    59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    83,    84,    85,    -1,  1654,
    1655,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,
      -1,    99,    -1,    -1,    -1,    -1,    -1,   111,    -1,    -1,
      -1,    -1,    -1,     6,  1679,   218,   219,   220,   221,   222,
     124,    -1,    -1,    -1,    -1,   228,   229,   230,   231,   232,
     233,   234,   235,    -1,   237,   238,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   151,    -1,    -1,
      -1,   155,   255,   256,    -1,  1959,   160,    -1,    -1,   262,
      -1,    -1,    -1,   167,   267,     6,   170,    -1,   271,    -1,
      -1,   274,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   189,   190,   191,    -1,   193,
     194,   195,    -1,   197,   198,   199,   200,   201,   202,   203,
      -1,   205,   206,   207,   208,    -1,    -1,    -1,    -1,   213,
      -1,    -1,    -1,    -1,    -1,    -1,  2020,    -1,    -1,    -1,
     218,    -1,    -1,    -1,   222,    -1,    -1,    -1,    -1,    -1,
     228,   229,   230,  2037,   232,   233,   234,    -1,    -1,    -1,
     238,    -1,    -1,     6,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,   256,    -1,
      -1,    -1,    -1,  2067,   262,  1830,    -1,    -1,  1833,   267,
      -1,    -1,    -1,    -1,    -1,    -1,   274,  2081,    -1,    -1,
      -1,  1846,    -1,  1848,    -1,    -1,    -1,    -1,    -1,    -1,
     294,   295,   296,   297,   298,    -1,    -1,    -1,  1863,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   313,
     314,   315,    -1,    -1,    -1,  2119,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   331,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1900,    -1,   341,   342,    -1,
      -1,    -1,    -1,   347,    -1,   349,   350,   351,  2152,    -1,
      -1,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,    -1,
      -1,   375,   376,   266,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   386,    -1,   388,   389,    -1,   391,    -1,    -1,
      -1,   395,   396,   397,    -1,    -1,   400,    -1,    -1,    -1,
     404,    -1,    -1,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   446,    -1,    -1,    -1,  2250,   451,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   468,   469,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   483,
    2284,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,    -1,
      -1,    -1,   506,   266,    -1,    -1,    -1,   511,    -1,    -1,
      -1,   515,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   529,   530,    -1,    -1,    -1,
     534,    -1,     6,    -1,   538,   539,   540,   541,   542,   543,
     544,   545,   546,   547,   548,   549,   550,   551,   552,   553,
     554,   555,   556,   557,   558,   559,   560,   561,   562,   563,
     564,   565,    -1,   567,   568,    -1,   570,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   581,    -1,    -1,
     584,   585,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   597,    -1,    -1,    -1,    -1,   602,  2164,
      -1,     6,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   629,   630,   631,   632,   633,
       6,   635,   636,    -1,    -1,    -1,    -1,    -1,    -1,   643,
     644,   645,    -1,    -1,    -1,    -1,    -1,   651,   652,   653,
     654,    -1,   656,   657,    -1,    -1,  2221,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   675,   676,   677,    -1,    -1,    -1,    -1,    -1,  2244,
      -1,    -1,    -1,   687,   688,    -1,   690,    -1,    -1,   693,
      -1,    -1,    -1,   697,    -1,    -1,     6,   701,   702,   703,
      -1,    -1,    -1,   707,   708,   709,   710,   711,  2273,    -1,
     714,    -1,   716,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   726,  2288,  2289,   729,    -1,   731,   732,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2301,    -1,    -1,    -1,
     744,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   758,    -1,    -1,    -1,    -1,    -1,
      -1,   765,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   773,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,   792,    -1,
     794,    -1,   266,    -1,    -1,   799,   800,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     814,    -1,   816,   817,    -1,    -1,   820,    -1,   822,   823,
      -1,    -1,    -1,   827,    -1,   829,    -1,    -1,   832,    -1,
      -1,    -1,    -1,    -1,   838,     6,    -1,    -1,   842,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,   861,    -1,    -1,
      -1,   266,   866,    -1,   868,    -1,   870,    -1,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   906,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   916,   917,   918,   919,    -1,    -1,    -1,   213,
      -1,    -1,   926,   927,   928,    -1,   930,   931,    -1,    -1,
     934,    -1,    -1,   213,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,   962,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     974,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   982,    -1,
      -1,    -1,   986,    -1,    -1,    -1,    -1,    -1,   992,    -1,
      -1,   995,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1003,
    1004,    -1,    -1,    -1,    -1,  1009,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1018,   295,    -1,  1021,   298,    -1,
     314,   315,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   314,   315,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1050,    -1,  1052,  1053,
      -1,    -1,    -1,    -1,    -1,   349,   350,    -1,    -1,    -1,
      -1,     4,     5,    -1,    -1,    -1,    -1,    -1,    -1,   349,
     350,  1075,    -1,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,  1095,    -1,    -1,    -1,   266,   376,    -1,  1102,    -1,
      -1,    -1,    -1,    -1,    -1,  1109,    -1,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    -1,    -1,  1122,  1123,
      63,    64,    65,    66,  1128,    -1,    -1,    -1,    71,    72,
      73,    74,    -1,    -1,    -1,    -1,    -1,    80,    -1,    82,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1151,    -1,    -1,
      -1,    -1,   446,    -1,    -1,    98,    -1,  1161,   101,    -1,
      -1,    -1,   105,    -1,    -1,   108,   446,    -1,   111,    -1,
     113,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1202,    -1,
      -1,    -1,   145,    -1,    -1,    -1,    -1,    -1,  1212,  1213,
    1214,  1215,  1216,    -1,    -1,    -1,    -1,  1221,  1222,    -1,
    1224,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1242,    -1,
      -1,    -1,    -1,  1247,  1248,    -1,    -1,    -1,    -1,    -1,
     530,  1255,  1256,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1264,  1265,    -1,    -1,    -1,    -1,  1270,  1271,    -1,    -1,
      -1,    -1,  1276,  1277,    -1,   555,   219,   220,   221,    -1,
      -1,    -1,    -1,    -1,   564,   565,    -1,    -1,   231,    -1,
      -1,    -1,   235,    -1,   237,   238,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1311,   602,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   597,    -1,    -1,
      -1,    -1,   602,    -1,    -1,   268,    -1,   270,   271,    -1,
      -1,  1335,    -1,  1337,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1346,    -1,    -1,    -1,    -1,    -1,   628,    -1,
      -1,    -1,    -1,    -1,  1358,  1359,    -1,    -1,    -1,  1363,
      -1,    -1,   656,   657,    -1,    -1,    -1,  1371,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   656,   657,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1395,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1406,   697,    -1,  1409,    -1,   701,   702,    -1,
      -1,    -1,    -1,    -1,   708,    -1,    -1,   697,    -1,    -1,
      -1,   701,   702,    -1,    -1,    -1,    -1,    -1,   708,    -1,
      -1,    -1,    -1,    -1,  1438,    -1,    -1,  1441,  1442,  1443,
    1444,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1452,    -1,
      -1,  1455,    -1,  1457,     4,     5,  1460,  1461,    -1,    -1,
    1464,  1465,  1466,    -1,   758,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   758,     6,
      -1,    -1,    -1,    -1,    -1,  1489,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   792,    -1,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    -1,
      -1,    -1,   792,    63,    64,    65,    66,    -1,    -1,    -1,
     814,    71,    72,    73,    74,    -1,   820,    -1,   822,    -1,
      80,    -1,    82,    -1,   814,    -1,    -1,    -1,    -1,    -1,
     820,    -1,   822,    -1,    -1,    -1,    -1,    -1,    98,  1553,
      -1,   101,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1564,  1565,  1566,    -1,    -1,    -1,    -1,    -1,    -1,  1573,
      -1,  1575,    -1,    -1,    -1,    -1,    -1,    -1,  1582,    -1,
      -1,    -1,    -1,    -1,  1588,    -1,    -1,    -1,   868,    -1,
     870,    -1,    -1,  1597,  1598,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1608,  1609,  1610,    -1,    -1,    -1,
      -1,    -1,   906,    -1,    -1,  1619,    -1,    -1,    -1,    -1,
      -1,    -1,   916,    -1,    -1,  1629,   906,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   916,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1650,    -1,    -1,    -1,
      -1,   931,    -1,    -1,  1658,  1659,     6,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   962,   219,
     220,   221,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     974,   231,   962,    -1,    -1,   235,  1690,   237,    -1,    -1,
      -1,    -1,    -1,  1697,   974,    -1,    -1,    -1,    -1,    -1,
      -1,   995,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   995,    -1,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,  1740,  1741,  1742,   266,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1757,    -1,    -1,    -1,    -1,  1762,  1763,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1775,    -1,    -1,    -1,    -1,    -1,    -1,  1782,  1783,
    1784,     7,  1786,    -1,    -1,    -1,    -1,    -1,  1792,  1793,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1807,    -1,    -1,    -1,  1811,  1812,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1824,  1825,    -1,    -1,  1828,    -1,    -1,  1831,    -1,    -1,
      -1,  1835,    -1,    -1,  1128,    -1,    -1,    -1,    -1,    -1,
      -1,  1845,    -1,    -1,    -1,    -1,    -1,    -1,  1128,    -1,
     473,  1855,    -1,     6,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1869,    -1,    -1,    -1,    -1,
    1874,  1875,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1889,    -1,    -1,  1892,  1893,
      -1,    -1,  1896,    -1,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,  1917,    -1,    -1,   266,    -1,    -1,  1923,
    1924,  1925,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1934,  1935,    -1,    -1,    -1,    -1,    -1,  1941,  1942,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1953,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1962,   582,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1977,  1978,    -1,    -1,  1981,  1982,    -1,
      -1,    -1,  1276,  1277,    -1,    -1,     6,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1276,  1277,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2017,  2018,    -1,   639,    -1,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,  2040,    -1,    -1,    -1,
     266,  2045,  2046,  2047,    -1,    -1,    -1,    -1,  2052,    -1,
      -1,    -1,  2056,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2070,    -1,    -1,  1363,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1363,  2088,     6,    -1,  2091,    -1,    -1,
      -1,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,    -1,
      -1,    -1,  2116,   266,    -1,    -1,    -1,    -1,  2122,    -1,
      -1,  2125,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2140,    -1,  2142,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1442,    -1,
    1444,    -1,    -1,    -1,    -1,    -1,  2160,    -1,    -1,    -1,
      -1,    -1,  1442,    -1,  1444,    -1,    -1,    28,    -1,    30,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2181,  2182,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2196,    -1,    -1,    -1,    -1,  2201,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2214,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2223,
      -1,     6,    -1,  2227,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,  2248,    -1,   266,    -1,    -1,  2253,
      -1,    -1,   875,   876,   877,   878,   879,   880,   881,   882,
     883,   884,   885,   886,    -1,   888,   889,   890,   891,    -1,
     893,   894,   895,   896,  2278,  2279,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   909,    -1,   911,    -1,
     151,    -1,    -1,    -1,  1588,    -1,    -1,    -1,    -1,   922,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1588,    -1,
      -1,    -1,    -1,   936,   937,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   945,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,     6,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     6,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,    -1,   259,   260,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   270,
     271,    -1,    -1,    -1,    -1,    -1,    -1,  1697,     6,    -1,
      -1,    -1,    -1,    -1,    -1,   286,   287,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1061,  1062,
    1063,    -1,    -1,    -1,  1067,  1068,    -1,    -1,  1071,  1072,
    1073,  1074,    -1,  1076,    -1,    -1,    -1,    -1,  1081,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,  1782,  1783,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1782,  1783,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1807,    -1,    -1,    -1,  1811,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1807,    -1,    -1,
      -1,  1811,    -1,    -1,    -1,    -1,    -1,  1160,   399,  1162,
      -1,    -1,    -1,    -1,    -1,   406,   407,   408,    -1,    -1,
      -1,   412,   413,   414,   415,   416,   417,   418,    -1,   420,
      -1,    -1,    -1,    -1,   425,   426,    -1,    -1,   429,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1934,  1935,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1273,    -1,    -1,    -1,  1934,  1935,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1982,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,     4,
       5,    -1,  1982,    -1,    -1,    10,    11,    12,    -1,    -1,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   610,
      -1,  2045,  2046,    -1,    59,    60,    61,    62,    -1,    -1,
      -1,    -1,    67,    68,    -1,  2045,  2046,    -1,    -1,    -1,
      -1,    -1,    77,    78,    79,    -1,  2070,    -1,    83,    84,
      85,    -1,    -1,    88,    -1,    -1,    -1,    -1,    -1,    -1,
    2070,    96,    97,    -1,    99,  1418,    -1,  2091,     7,     8,
     105,    -1,    -1,   108,    -1,    -1,   111,    -1,   113,    -1,
      -1,  2091,    -1,    -1,    -1,   120,    -1,    -1,    -1,   124,
     125,   126,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   138,    -1,   140,   141,    -1,   143,  1462,
     145,    -1,    -1,   148,     8,    -1,    -1,    -1,    -1,   154,
     155,   156,   157,   158,   159,   160,   161,   162,   163,   164,
     165,    -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,    -1,
     175,    -1,    -1,  1496,  1497,  1498,  1499,  1500,  1501,  1502,
      13,    14,     8,    -1,  1507,  1508,    -1,    -1,    -1,    -1,
      -1,  1514,    -1,    -1,    -1,   200,    -1,    -1,    -1,    -1,
      -1,  1524,    -1,    -1,    -1,  1528,    -1,  2201,  1531,    -1,
      -1,    -1,    -1,   218,    -1,    -1,    -1,   222,   223,  1542,
      -1,  2201,    -1,   228,   229,   230,    -1,   232,   233,   234,
      -1,    -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     255,   256,    -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,
      -1,    -1,   267,    -1,    -1,    -1,   271,    -1,    -1,   274,
      -1,    -1,   105,   106,   107,   108,   109,   110,   111,   112,
     113,   114,   115,   116,   117,    -1,    -1,    -1,   121,   122,
     123,   124,  1615,    -1,  1617,    -1,   129,    -1,  1621,    -1,
    1623,    -1,    -1,    -1,    -1,   138,   139,    -1,    -1,   142,
     143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1654,    -1,   166,    -1,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,
      -1,    -1,   195,   196,   197,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   940,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   973,    -1,    -1,    -1,    -1,    -1,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,   272,
     266,  1764,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,     4,     5,    -1,    -1,     8,
      -1,    10,    11,    12,    -1,    -1,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    46,     8,    -1,
      -1,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      -1,    -1,    71,    72,    73,    74,    -1,    -1,    77,    78,
      79,    80,   149,    82,    83,    84,    85,    -1,    -1,    88,
      -1,    -1,  1865,    -1,    -1,  1868,    -1,    96,    97,    98,
      99,    -1,   101,    -1,    -1,    -1,   105,    -1,    -1,   108,
      -1,    -1,   111,    -1,   113,    -1,    -1,    -1,    -1,    -1,
      -1,   120,    -1,    -1,    -1,   124,   125,   126,    -1,    -1,
     129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
      -1,   140,   141,  1154,   143,    -1,   145,  1920,  1921,   148,
      -1,    -1,    -1,    -1,  1927,   154,   155,   156,   157,   158,
     159,   160,   161,   162,   163,   164,   165,    -1,    -1,    -1,
     169,    -1,    -1,    -1,    -1,    -1,   175,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,
      -1,   200,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1987,  1988,    -1,    -1,    -1,   218,
     219,   220,   221,   222,   223,    -1,    -1,    -1,    -1,   228,
     229,   230,   231,   232,   233,   234,   235,    -1,   237,   238,
       8,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1260,
      -1,    -1,    -1,    -1,    -1,    -1,   255,   256,    -1,    -1,
      -1,    -1,    -1,   262,    -1,  2038,    -1,    -1,   267,    -1,
      -1,    -1,    -1,   272,    -1,   274,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,     3,     4,     5,    -1,   266,     8,    -1,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    -1,    -1,    -1,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    -1,    -1,
      71,    72,    73,    74,    -1,    -1,    77,    78,    79,    80,
      -1,    82,    83,    84,    85,    -1,    -1,    88,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    98,    99,    -1,
     101,    -1,    -1,    -1,   105,    -1,    -1,   108,  1419,  1420,
     111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,
      -1,    -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,
     141,    -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,
      -1,    -1,    -1,   154,   155,   156,   157,   158,   159,   160,
     161,   162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,
      -1,    -1,    -1,    -1,   175,    -1,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,  2267,    -1,    -1,    -1,   266,   200,
      -1,    -1,    -1,    -1,     8,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1526,    -1,   218,   219,   220,
     221,   222,   223,    -1,  1535,    -1,    -1,   228,   229,   230,
     231,   232,   233,   234,   235,    -1,   237,   238,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   255,   256,    -1,    -1,    -1,    -1,
      -1,   262,    -1,    -1,    -1,    -1,   267,     3,     4,     5,
      -1,    -1,    -1,   274,    10,    11,    12,    -1,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    -1,    -1,    -1,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    -1,    -1,    71,    72,    73,    74,    -1,
      -1,    77,    78,    79,    80,    -1,    82,    83,    84,    85,
      -1,    -1,    88,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      96,    97,    98,    99,    -1,   101,    -1,    -1,    -1,   105,
      -1,    -1,   108,    -1,    -1,   111,    -1,   113,    -1,    -1,
      -1,    -1,    -1,    -1,   120,  1696,    -1,    -1,   124,   125,
     126,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,    -1,   140,   141,    -1,   143,    -1,   145,
      -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,   154,   155,
     156,   157,   158,   159,   160,   161,   162,   163,   164,   165,
      -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,    -1,   175,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   200,    -1,    -1,    -1,    -1,     8,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   218,   219,   220,   221,   222,   223,    -1,    -1,
      -1,    -1,   228,   229,   230,   231,   232,   233,   234,   235,
      -1,   237,   238,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,
     256,    -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,    -1,
      -1,   267,     3,     4,     5,   271,    -1,    -1,   274,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    -1,    -1,    -1,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    -1,    -1,
      71,    72,    73,    74,    -1,    -1,    77,    78,    79,    80,
      -1,    82,    83,    84,    85,    -1,    -1,    88,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    98,    99,    -1,
     101,    -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,
     111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,
      -1,    -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,
     141,    -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,
      -1,    -1,    -1,   154,   155,   156,   157,   158,   159,   160,
     161,   162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,
      -1,    -1,    -1,    -1,   175,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   200,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,   219,   220,
     221,   222,   223,    -1,    -1,    -1,    -1,   228,   229,   230,
     231,   232,   233,   234,   235,    -1,   237,   238,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   255,   256,    -1,    -1,    -1,    -1,
      -1,   262,    -1,    -1,    -1,    -1,   267,     3,     4,     5,
     271,     7,    -1,   274,    10,    11,    12,    -1,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    -1,    -1,    -1,    71,    72,    73,    74,    -1,
      -1,    -1,    -1,    -1,    80,    -1,    82,    83,    84,    85,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      96,    97,    98,    99,    -1,   101,    -1,    -1,    -1,   105,
       4,     5,   108,    -1,    -1,   111,    -1,   113,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   124,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,   145,
      -1,   266,    -1,   268,    -1,   270,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    -1,    -1,    -1,    -1,    63,
      64,    65,    66,    -1,    -1,    -1,    -1,    71,    72,    73,
      74,    -1,    -1,    -1,    -1,    -1,    80,    -1,    82,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    98,    -1,    -1,   101,    -1,    -1,
      -1,   105,    -1,    -1,   108,   211,    -1,   111,    -1,   113,
      -1,    -1,   218,   219,   220,   221,   222,    -1,    -1,    -1,
     124,    -1,   228,   229,   230,   231,   232,   233,   234,   235,
      -1,   237,   238,    -1,   240,   241,   242,   243,    -1,    -1,
      -1,   145,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,
     256,    -1,    -1,    -1,    -1,    -1,   262,    -1,   264,   265,
      -1,   267,    -1,   269,     3,     4,    -1,   273,   274,     8,
      -1,    10,    11,    12,    -1,    -1,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    46,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   219,   220,   221,    -1,    -1,
      59,    60,    61,    62,    -1,    -1,    -1,   231,    67,    68,
      -1,   235,    -1,   237,   238,    -1,    -1,    -1,    77,    78,
      79,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,    88,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    -1,
      99,    -1,    -1,    -1,    -1,    -1,   105,   271,    -1,   108,
      -1,    -1,   111,    -1,   113,    -1,    -1,    -1,    -1,    -1,
      -1,   120,    -1,    -1,    -1,   124,   125,   126,    -1,    -1,
     129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
      -1,   140,   141,    -1,   143,    -1,   145,    -1,    -1,   148,
      -1,    -1,    -1,    -1,    -1,   154,   155,   156,   157,   158,
     159,   160,   161,   162,   163,   164,   165,    -1,    -1,    -1,
     169,    -1,    -1,    -1,    -1,    -1,   175,    -1,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,   200,   268,    -1,   270,    -1,    -1,    -1,    -1,    -1,
     276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,
      -1,    -1,    -1,   222,   223,    -1,    -1,    -1,    -1,   228,
     229,   230,    -1,   232,   233,   234,    -1,    -1,    -1,   238,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   255,   256,    -1,    -1,
      -1,    -1,    -1,   262,    -1,    -1,    -1,    -1,   267,     3,
       4,     5,    -1,   272,    -1,   274,    10,    11,    12,    -1,
      -1,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,
      -1,    -1,    -1,    67,    68,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    77,    78,    79,    -1,    -1,    -1,    83,
      84,    85,    -1,    -1,    88,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    96,    97,    -1,    99,    -1,    -1,    -1,    -1,
      -1,   105,    -1,    -1,   108,    -1,    -1,   111,    -1,   113,
      -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,
     124,   125,   126,    -1,    -1,   129,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   138,    -1,   140,   141,    -1,   143,
      -1,   145,    -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,
     154,   155,   156,   157,   158,   159,   160,   161,   162,   163,
     164,   165,    -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,
      -1,   175,    -1,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,   200,   268,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   276,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   218,    -1,    -1,    -1,   222,   223,
      -1,    -1,    -1,    -1,   228,   229,   230,    -1,   232,   233,
     234,    -1,    -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   255,   256,    -1,    -1,    -1,    -1,    -1,   262,    -1,
      -1,    -1,    -1,   267,     3,     4,    -1,   271,    -1,    -1,
     274,    10,    11,    12,    -1,    -1,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    46,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,    68,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    77,    78,
      79,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,    88,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    -1,
      99,    -1,    -1,    -1,    -1,    -1,   105,    -1,    -1,   108,
      -1,    -1,   111,    -1,   113,    -1,    -1,    -1,    -1,    -1,
      -1,   120,    -1,    -1,    -1,   124,   125,   126,    -1,    -1,
     129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
      -1,   140,   141,    -1,   143,    -1,   145,    -1,    -1,   148,
      -1,    -1,    -1,    -1,    -1,   154,   155,   156,   157,   158,
     159,   160,   161,   162,   163,   164,   165,    -1,    -1,    -1,
     169,    -1,    -1,    -1,    -1,    -1,   175,    -1,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,   200,   268,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,
      -1,    -1,    -1,   222,   223,    -1,    -1,    -1,    -1,   228,
     229,   230,    -1,   232,   233,   234,    -1,    -1,    -1,   238,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   255,   256,    -1,    -1,
      -1,    -1,    -1,   262,    -1,    -1,    -1,    -1,   267,     3,
       4,    -1,   271,    -1,    -1,   274,    10,    11,    12,    -1,
      -1,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,
      -1,    -1,    -1,    67,    68,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    77,    78,    79,    -1,    -1,    -1,    83,
      84,    85,    -1,    -1,    88,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    96,    97,    -1,    99,    -1,    -1,    -1,    -1,
      -1,   105,    -1,    -1,   108,    -1,    -1,   111,    -1,   113,
      -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,
     124,   125,   126,    -1,    -1,   129,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   138,    -1,   140,   141,    -1,   143,
      -1,   145,    -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,
     154,   155,   156,   157,   158,   159,   160,   161,   162,   163,
     164,   165,    -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,
      -1,   175,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,   200,    -1,    -1,    -1,
     272,    -1,    -1,    -1,   276,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   218,    -1,    -1,    -1,   222,   223,
      -1,    -1,    -1,    -1,   228,   229,   230,    -1,   232,   233,
     234,    -1,    -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   255,   256,    -1,    -1,    -1,    -1,    -1,   262,    -1,
      -1,    -1,    -1,   267,     3,     4,    -1,   271,    -1,    -1,
     274,    10,    11,    12,    -1,    -1,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    46,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,    68,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    77,    78,
      79,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,    88,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    -1,
      99,    -1,    -1,    -1,    -1,    -1,   105,    -1,    -1,   108,
      -1,    -1,   111,    -1,   113,    -1,    -1,    -1,    -1,    -1,
      -1,   120,    -1,    -1,    -1,   124,   125,   126,    -1,    -1,
     129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
      -1,   140,   141,    -1,   143,    -1,   145,    -1,    -1,   148,
      -1,    -1,    -1,    -1,    -1,   154,   155,   156,   157,   158,
     159,   160,   161,   162,   163,   164,   165,    -1,    -1,    -1,
     169,    -1,    -1,    -1,    -1,    -1,   175,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,
      -1,   200,    -1,    -1,    -1,   272,    -1,    -1,    -1,   276,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,
      -1,    -1,    -1,   222,   223,    -1,    -1,    -1,    -1,   228,
     229,   230,    -1,   232,   233,   234,    -1,    -1,    -1,   238,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   255,   256,    -1,    -1,
      -1,    -1,    -1,   262,    -1,    -1,    -1,    -1,   267,     3,
       4,    -1,   271,    -1,    -1,   274,    10,    11,    12,    -1,
      -1,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,
      -1,    -1,    -1,    67,    68,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    77,    78,    79,    -1,    -1,    -1,    83,
      84,    85,    -1,    -1,    88,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    96,    97,    -1,    99,    -1,    -1,    -1,    -1,
      -1,   105,    -1,    -1,   108,    -1,    -1,   111,    -1,   113,
      -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,
     124,   125,   126,    -1,    -1,   129,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   138,    -1,   140,   141,    -1,   143,
      -1,   145,    -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,
     154,   155,   156,   157,   158,   159,   160,   161,   162,   163,
     164,   165,    -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,
      -1,   175,    -1,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,   200,   268,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   276,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   218,    -1,    -1,    -1,   222,   223,
      -1,    -1,    -1,    -1,   228,   229,   230,    -1,   232,   233,
     234,    -1,    -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   255,   256,    -1,    -1,    -1,    -1,    -1,   262,    -1,
      -1,    -1,    -1,   267,     3,     4,    -1,    -1,   272,    -1,
     274,    10,    11,    12,    -1,    -1,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    46,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,    68,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    77,    78,
      79,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,    88,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    -1,
      99,    -1,    -1,    -1,    -1,    -1,   105,    -1,    -1,   108,
      -1,    -1,   111,    -1,   113,    -1,    -1,    -1,    -1,    -1,
      -1,   120,    -1,    -1,    -1,   124,   125,   126,    -1,    -1,
     129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
      -1,   140,   141,    -1,   143,    -1,   145,    -1,    -1,   148,
      -1,    -1,    -1,    -1,    -1,   154,   155,   156,   157,   158,
     159,   160,   161,   162,   163,   164,   165,    -1,    -1,    -1,
     169,    -1,    -1,    -1,    -1,    -1,   175,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,
      -1,   200,    -1,    -1,    -1,   272,    -1,    -1,    -1,   276,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,
      -1,    -1,    -1,   222,   223,    -1,    -1,    -1,    -1,   228,
     229,   230,    -1,   232,   233,   234,    -1,    -1,    -1,   238,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   255,   256,    -1,    -1,
      -1,    -1,    -1,   262,    -1,    -1,    -1,    -1,   267,     3,
       4,    -1,   271,    -1,    -1,   274,    10,    11,    12,    -1,
      -1,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,
      -1,    -1,    -1,    67,    68,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    77,    78,    79,    -1,    -1,    -1,    83,
      84,    85,    -1,    -1,    88,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    96,    97,    -1,    99,    -1,    -1,    -1,    -1,
      -1,   105,    -1,    -1,   108,    -1,    -1,   111,    -1,   113,
      -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,
     124,   125,   126,    -1,    -1,   129,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   138,    -1,   140,   141,    -1,   143,
      -1,   145,    -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,
     154,   155,   156,   157,   158,   159,   160,   161,   162,   163,
     164,   165,    -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,
      -1,   175,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,   200,    -1,    -1,    -1,
     272,    -1,    -1,    -1,   276,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   218,    -1,    -1,    -1,   222,   223,
      -1,    -1,    -1,    -1,   228,   229,   230,    -1,   232,   233,
     234,    -1,    -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   255,   256,    -1,    -1,    -1,    -1,    -1,   262,    -1,
      -1,    -1,    -1,   267,     3,     4,    -1,   271,    -1,    -1,
     274,    10,    11,    12,    -1,    -1,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    46,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,    68,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    77,    78,
      79,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,    88,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    -1,
      99,    -1,    -1,    -1,    -1,    -1,   105,    -1,    -1,   108,
      -1,    -1,   111,    -1,   113,    -1,    -1,    -1,    -1,    -1,
      -1,   120,    -1,    -1,    -1,   124,   125,   126,    -1,    -1,
     129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
      -1,   140,   141,    -1,   143,    -1,   145,    -1,    -1,   148,
      -1,    -1,    -1,    -1,    -1,   154,   155,   156,   157,   158,
     159,   160,   161,   162,   163,   164,   165,    -1,    -1,    -1,
     169,    -1,    -1,    -1,    -1,    -1,   175,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,
      -1,   200,    -1,    -1,    -1,   272,    -1,    -1,    -1,   276,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,
      -1,    -1,    -1,   222,   223,    -1,    -1,    -1,    -1,   228,
     229,   230,    -1,   232,   233,   234,    -1,    -1,    -1,   238,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   255,   256,    -1,    -1,
      -1,    -1,    -1,   262,    -1,    -1,    -1,    -1,   267,     3,
       4,    -1,   271,    -1,     8,   274,    10,    11,    12,    -1,
      -1,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,
      -1,    -1,    -1,    67,    68,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    77,    78,    79,    -1,    -1,    -1,    83,
      84,    85,    -1,    -1,    88,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    96,    97,    -1,    99,    -1,    -1,    -1,    -1,
      -1,   105,    -1,    -1,   108,    -1,    -1,   111,    -1,   113,
      -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,
     124,   125,   126,    -1,    -1,   129,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   138,    -1,   140,   141,    -1,   143,
      -1,   145,    -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,
     154,   155,   156,   157,   158,   159,   160,   161,   162,   163,
     164,   165,    -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,
      -1,   175,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,   200,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   276,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   218,    -1,    -1,    -1,   222,   223,
      -1,    -1,    -1,    -1,   228,   229,   230,    -1,   232,   233,
     234,    -1,    -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   255,   256,    -1,    -1,    -1,    -1,    -1,   262,     3,
       4,    -1,    -1,   267,    -1,    -1,    10,    11,    12,    -1,
     274,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,
      -1,    -1,    -1,    67,    68,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    77,    78,    79,    -1,    -1,    -1,    83,
      84,    85,    -1,    -1,    88,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    96,    97,    -1,    99,    -1,    -1,    -1,    -1,
      -1,   105,    -1,    -1,   108,    -1,    -1,   111,    -1,   113,
      -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,
     124,   125,   126,    -1,    -1,   129,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   138,    -1,   140,   141,    -1,   143,
      -1,   145,    -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,
     154,   155,   156,   157,   158,   159,   160,   161,   162,   163,
     164,   165,    -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,
      -1,   175,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,   200,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   276,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   218,    -1,    -1,    -1,   222,   223,
      -1,    -1,    -1,    -1,   228,   229,   230,    -1,   232,   233,
     234,    -1,    -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   255,   256,    -1,    -1,    -1,    -1,    -1,   262,    -1,
      -1,    -1,    -1,   267,     3,     4,    -1,    -1,   272,    -1,
     274,    10,    11,    12,    -1,    -1,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    46,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,    68,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    77,    78,
      79,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,    88,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    -1,
      99,    -1,    -1,    -1,    -1,    -1,   105,    -1,    -1,   108,
      -1,    -1,   111,    -1,   113,    -1,    -1,    -1,    -1,    -1,
      -1,   120,    -1,    -1,    -1,   124,   125,   126,    -1,    -1,
     129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
      -1,   140,   141,    -1,   143,    -1,   145,    -1,    -1,   148,
      -1,    -1,    -1,    -1,    -1,   154,   155,   156,   157,   158,
     159,   160,   161,   162,   163,   164,   165,    -1,    -1,    -1,
     169,    -1,    -1,    -1,    -1,    -1,   175,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,
      -1,   200,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,
      -1,    -1,    -1,   222,   223,    -1,    -1,    -1,    -1,   228,
     229,   230,    -1,   232,   233,   234,    -1,    -1,    -1,   238,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   255,   256,    -1,    -1,
      -1,    -1,    -1,   262,     3,     4,     5,    -1,   267,    -1,
      -1,    10,    11,    12,    -1,   274,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    -1,
      -1,    -1,    71,    72,    73,    74,    -1,    -1,    -1,    -1,
      -1,    80,    -1,    82,    83,    84,    85,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    98,
      99,    -1,   101,     3,     4,     5,    -1,    -1,    -1,    -1,
      10,    11,    12,    -1,    -1,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    -1,    -1,
      -1,    71,    72,    73,    74,    -1,    -1,    -1,    -1,    -1,
      80,    -1,    82,    83,    84,    85,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    98,    99,
      -1,   101,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,
     219,   220,   221,   222,    -1,    -1,    -1,    -1,    -1,   228,
     229,   230,   231,   232,   233,   234,   235,    -1,   237,   238,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   255,   256,    -1,    -1,
      -1,    -1,    -1,   262,    -1,    -1,    -1,    -1,   267,    -1,
      -1,    -1,   271,    -1,    -1,   274,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,   219,
     220,   221,   222,    -1,    -1,    -1,    -1,    -1,   228,   229,
     230,   231,   232,   233,   234,   235,    -1,   237,   238,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   255,   256,    -1,    -1,    -1,
      -1,    -1,   262,    -1,    -1,    -1,    -1,   267,     3,     4,
       5,   271,    -1,    -1,   274,    10,    11,    12,    -1,    -1,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    -1,    -1,    -1,    71,    72,    73,    74,
      -1,    -1,    -1,    -1,    -1,    80,    -1,    82,    83,    84,
      85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    96,    97,    98,    99,    -1,   101,     3,     4,    -1,
      -1,    -1,    -1,    -1,    10,    11,    12,    -1,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,    -1,
      -1,    67,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    83,    84,    85,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      96,    97,    -1,    99,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   218,   219,   220,   221,   222,    -1,    -1,
      -1,    -1,    -1,   228,   229,   230,   231,   232,   233,   234,
     235,    -1,   237,   238,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     255,   256,    -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,
      -1,    -1,   267,    -1,    -1,    -1,    -1,    -1,    -1,   274,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   218,    -1,    -1,    -1,   222,    -1,    -1,    -1,
      -1,    -1,   228,   229,   230,    -1,   232,   233,   234,    -1,
      -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,
     256,    -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,    -1,
      -1,   267,     3,     4,    -1,   271,    -1,    -1,   274,    10,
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
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,    -1,    -1,
     166,   222,    -1,    -1,    -1,    -1,    -1,   228,   229,   230,
      -1,   232,   233,   234,    -1,    -1,    -1,   238,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   195,
     196,   197,    -1,    -1,   255,   256,    -1,    -1,    -1,    -1,
      -1,   262,    -1,    -1,    -1,    -1,   267,    -1,    -1,    -1,
     271,    -1,    -1,   274,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   276,   218,    -1,    -1,
      -1,   222,    -1,    -1,    -1,    -1,    -1,   228,   229,   230,
      -1,   232,   233,   234,    -1,    -1,   272,   238,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   255,   256,    -1,    -1,    -1,    -1,
      -1,   262,     3,     4,    -1,    -1,   267,    -1,    -1,    10,
      11,    12,    -1,   274,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,     3,
       4,    -1,     6,    -1,    -1,    -1,    10,    11,    12,    -1,
      -1,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    13,
      14,    -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,
      -1,    -1,    -1,    67,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    83,
      84,    85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    96,    97,    -1,    99,    -1,    -1,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,   218,    -1,    -1,
     266,   222,    -1,    -1,    -1,    -1,    -1,   228,   229,   230,
     276,   232,   233,   234,    -1,    -1,    -1,   238,    -1,    -1,
      -1,   105,   106,   107,   108,   109,   110,   111,   112,   113,
     114,   115,   116,   117,   255,   256,    -1,   121,   122,   123,
     124,   262,    -1,    -1,    -1,   129,   267,   268,    -1,    -1,
      -1,    -1,    -1,   274,   138,   139,    -1,    -1,   142,   143,
      -1,   145,   146,    -1,   148,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   166,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   218,    -1,    -1,    -1,   222,    -1,
      -1,    -1,    -1,    -1,   228,   229,   230,    -1,   232,   233,
     234,   195,   196,   197,   238,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   255,   256,    -1,    -1,    -1,    -1,    -1,   262,     3,
       4,    -1,     6,   267,    -1,    -1,    10,    11,    12,    -1,
     274,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   272,    -1,
      -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,
      -1,    -1,    -1,    67,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    83,
      84,    85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    96,    97,    -1,    99,     3,     4,    -1,     6,
      -1,    -1,    -1,    10,    11,    12,    -1,    -1,    15,    16,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    59,    60,    61,    62,    -1,    -1,    -1,    -1,
      67,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    83,    84,    85,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,
      97,    -1,    99,    -1,    -1,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,   218,    -1,    -1,   266,   222,    -1,
      -1,    -1,    -1,    -1,   228,   229,   230,   276,   232,   233,
     234,    -1,    -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   255,   256,    -1,    -1,    -1,    -1,    -1,   262,    -1,
       3,     4,    -1,   267,    -1,    -1,    -1,    10,    11,    12,
     274,    -1,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   218,    -1,    -1,    -1,   222,    59,    60,    61,    62,
      -1,   228,   229,   230,    67,   232,   233,   234,    -1,    -1,
      -1,   238,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      83,    84,    85,    -1,    -1,    -1,    -1,    -1,   255,   256,
      -1,    -1,    -1,    96,    97,   262,    99,     3,     4,    -1,
     267,    -1,    -1,    -1,    10,    11,    12,   274,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,    -1,
      -1,    67,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    83,    84,    85,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      96,    97,    -1,    99,    -1,    -1,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,   218,    -1,    -1,   266,   222,
      -1,    -1,    -1,    -1,    -1,   228,   229,   230,   276,   232,
     233,   234,    -1,    -1,    -1,   238,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   255,   256,    -1,    -1,    -1,    -1,    -1,   262,
      -1,     3,     4,    -1,   267,   268,    -1,    -1,    10,    11,
      12,   274,    -1,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   218,    -1,    -1,    -1,   222,    59,    60,    61,
      62,    -1,   228,   229,   230,    67,   232,   233,   234,    -1,
      -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,   255,
     256,    -1,    -1,    -1,    96,    97,   262,    99,     3,     4,
      -1,   267,   268,    -1,    -1,    10,    11,    12,   274,    -1,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    13,    14,
      -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,
      -1,    -1,    67,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    83,    84,
      85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    96,    97,    -1,    99,    -1,    -1,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,   218,    -1,    -1,   266,
     222,    -1,    -1,    -1,    -1,    -1,   228,   229,   230,   276,
     232,   233,   234,    -1,    -1,    -1,   238,    -1,    -1,    -1,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,   255,   256,    -1,   121,   122,   123,   124,
     262,    -1,    -1,    -1,   129,   267,    -1,    -1,    -1,   271,
      -1,    -1,   274,   138,   139,    -1,    -1,   142,   143,    -1,
     145,   146,    -1,   148,    13,    14,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   166,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   218,    -1,    -1,    -1,   222,    -1,    -1,
      -1,    -1,    -1,   228,   229,   230,    -1,   232,   233,   234,
     195,   196,   197,   238,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    13,    14,    -1,    -1,
     255,   256,    -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,
      -1,    -1,   267,    -1,    -1,    -1,    -1,    -1,    -1,   274,
      -1,    -1,    -1,    -1,    -1,    -1,   105,   106,   107,   108,
     109,   110,   111,   112,   113,   114,   115,   116,   117,    -1,
      -1,    -1,   121,   122,   123,   124,    -1,    -1,    -1,    -1,
     129,    -1,    -1,    -1,    -1,    -1,    -1,   272,    -1,   138,
     139,    -1,    -1,   142,   143,    -1,   145,   146,    -1,   148,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   166,   105,   106,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     117,    -1,    -1,    -1,   121,   122,   123,   124,    13,    14,
      -1,    -1,   129,    -1,    -1,    -1,   195,   196,   197,    -1,
      -1,   138,   139,    -1,    -1,   142,   143,    -1,   145,   146,
      -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   166,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      13,    14,   266,    -1,    -1,    -1,    -1,    -1,   195,   196,
     197,    -1,   276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   272,    -1,    -1,    -1,    -1,    -1,    -1,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,    -1,    -1,    -1,   121,   122,   123,   124,
      -1,    -1,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   138,   139,    -1,    -1,   142,   143,    -1,
     145,   146,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   272,    -1,    -1,    -1,    -1,
      -1,   166,   105,   106,   107,   108,   109,   110,   111,   112,
     113,   114,   115,   116,   117,    -1,    -1,    -1,   121,   122,
     123,   124,    13,    14,    -1,    -1,   129,    -1,    -1,    -1,
     195,   196,   197,    -1,    -1,   138,   139,    -1,    -1,   142,
     143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   166,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    13,    14,   266,    -1,    -1,    -1,
      -1,    -1,   195,   196,   197,    -1,   276,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   272,    -1,    -1,
      -1,    -1,    -1,    -1,   105,   106,   107,   108,   109,   110,
     111,   112,   113,   114,   115,   116,   117,    -1,    -1,    -1,
     121,   122,   123,   124,    -1,    -1,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,   139,    -1,
      -1,   142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   272,
      -1,    -1,    -1,    -1,    -1,   166,   105,   106,   107,   108,
     109,   110,   111,   112,   113,   114,   115,   116,   117,    -1,
      -1,    -1,   121,   122,   123,   124,    13,    14,    -1,    -1,
     129,    -1,    -1,    -1,   195,   196,   197,    -1,    -1,   138,
     139,    -1,    -1,   142,   143,    -1,   145,   146,    -1,   148,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   166,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    13,    14,
     266,    -1,    -1,    -1,    -1,    -1,   195,   196,   197,    -1,
     276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   272,    -1,    -1,    -1,    -1,    -1,    -1,   105,   106,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     117,    -1,    -1,    -1,   121,   122,   123,   124,    -1,    -1,
      -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   138,   139,    -1,    -1,   142,   143,    -1,   145,   146,
      -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   272,    -1,    -1,    -1,    -1,    -1,   166,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,    -1,    -1,    -1,   121,   122,   123,   124,
      13,    14,    -1,    -1,   129,    -1,    -1,    -1,   195,   196,
     197,    -1,    -1,   138,   139,    -1,    -1,   142,   143,    -1,
     145,   146,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   166,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    13,    14,   266,    -1,    -1,    -1,    -1,    -1,
     195,   196,   197,    -1,   276,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   272,    -1,    -1,    -1,    -1,
      -1,    -1,   105,   106,   107,   108,   109,   110,   111,   112,
     113,   114,   115,   116,   117,    -1,    -1,    -1,   121,   122,
     123,   124,    -1,    -1,    -1,    -1,   129,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   138,   139,    -1,    -1,   142,
     143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   272,    -1,    -1,
      -1,    -1,    -1,   166,   105,   106,   107,   108,   109,   110,
     111,   112,   113,   114,   115,   116,   117,    -1,    -1,    -1,
     121,   122,   123,   124,    13,    14,    -1,    -1,   129,    -1,
      -1,    -1,   195,   196,   197,    -1,    -1,   138,   139,    -1,
      -1,   142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   166,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    13,    14,   266,    -1,
      -1,    -1,    -1,    -1,   195,   196,   197,    -1,   276,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   272,
      -1,    -1,    -1,    -1,    -1,    -1,   105,   106,   107,   108,
     109,   110,   111,   112,   113,   114,   115,   116,   117,    -1,
      -1,    -1,   121,   122,   123,   124,    -1,    -1,    -1,    -1,
     129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
     139,    -1,    -1,   142,   143,    -1,   145,   146,    -1,   148,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   272,    -1,    -1,    -1,    -1,    -1,   166,   105,   106,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     117,    -1,    -1,    -1,   121,   122,   123,   124,    13,    14,
      -1,    -1,   129,    -1,    -1,    -1,   195,   196,   197,    -1,
      -1,   138,   139,    -1,    -1,   142,   143,    -1,   145,   146,
      -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   166,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      13,    14,   266,    -1,    -1,    -1,    -1,    -1,   195,   196,
     197,    -1,   276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   272,    -1,    -1,    -1,    -1,    -1,    -1,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,    -1,    -1,    -1,   121,   122,   123,   124,
      -1,    -1,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   138,   139,    -1,    -1,   142,   143,    -1,
     145,   146,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   272,    -1,    -1,    -1,    -1,
      -1,   166,   105,   106,   107,   108,   109,   110,   111,   112,
     113,   114,   115,   116,   117,    -1,    -1,    -1,   121,   122,
     123,   124,    -1,    -1,    -1,    -1,   129,    -1,    -1,    -1,
     195,   196,   197,    -1,    -1,   138,   139,    -1,    -1,   142,
     143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,    -1,
      -1,     0,     1,    -1,    -1,     4,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   166,    13,    14,    -1,    -1,    -1,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,   195,   196,   197,    -1,    -1,    -1,    47,    48,
      49,   276,    -1,    -1,    -1,    -1,    -1,   272,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    68,
      69,    70,    -1,    -1,    -1,    -1,    75,    76,    -1,    -1,
      -1,    -1,    81,    -1,    -1,    -1,    -1,    86,    87,    88,
      89,    90,    91,    92,    -1,    94,    95,    -1,    97,    -1,
      -1,    -1,    -1,   102,   103,   104,   105,   106,   107,   108,
     109,   110,   111,   112,   113,   114,   115,   116,   117,   272,
      -1,   120,   121,   122,   123,   124,    -1,    -1,   127,    -1,
     129,    -1,   131,   132,    -1,   134,   135,   136,   137,   138,
     139,   140,   141,   142,   143,   144,   145,   146,   147,    -1,
      -1,   150,   151,   152,    -1,   154,   155,   156,   157,   158,
     159,   160,   161,   162,   163,   164,   165,   166,   167,   168,
     169,   170,   171,   172,   173,   174,   175,   176,   177,   178,
     179,    -1,    -1,    -1,   183,   184,   185,    -1,    -1,    -1,
     189,    -1,    -1,    -1,    -1,   194,   195,   196,   197,    -1,
      -1,   200,    -1,   202,    -1,   204,   205,   206,   207,   208,
     209,   210,   211,   212,   213,   214,   215,   216,   217,    -1,
       4,    -1,    -1,    -1,    -1,   224,   225,   226,   227,    13,
      14,    -1,    -1,    -1,    -1,    -1,    -1,   236,    -1,   238,
     239,    -1,    -1,    -1,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    47,    48,    49,   266,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   276,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    68,    69,    70,    -1,    -1,    -1,
      -1,    75,    76,    -1,    -1,    -1,    -1,    81,    -1,    -1,
      -1,    -1,    86,    87,    88,    89,    90,    91,    92,    -1,
      94,    95,    -1,    97,    -1,    -1,    -1,    -1,   102,   103,
     104,   105,   106,   107,   108,   109,   110,   111,   112,   113,
     114,   115,   116,   117,    -1,    -1,   120,   121,   122,   123,
     124,    -1,    -1,   127,    -1,   129,    -1,   131,   132,    -1,
     134,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,    -1,    -1,   150,   151,   152,    -1,
     154,   155,   156,   157,   158,   159,   160,   161,   162,   163,
     164,   165,   166,   167,   168,   169,   170,   171,   172,   173,
     174,   175,   176,   177,   178,   179,    -1,    -1,    -1,   183,
     184,   185,    -1,    -1,    -1,   189,    -1,    -1,    -1,    -1,
     194,   195,   196,   197,     4,     5,   200,    -1,   202,    -1,
     204,   205,   206,   207,   208,   209,   210,   211,   212,   213,
     214,   215,   216,   217,    -1,    -1,    -1,    -1,    -1,    -1,
     224,   225,   226,   227,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   236,    -1,   238,   239,    -1,    -1,    -1,    -1,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    -1,
      -1,    -1,    -1,    63,    64,    65,    66,    -1,    -1,     5,
      -1,    71,    72,    73,    74,    13,    14,    -1,    -1,    -1,
      80,    -1,    82,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    98,    -1,
      -1,   101,    -1,    -1,    -1,   105,    -1,    -1,   108,    -1,
      -1,   111,    -1,   113,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    -1,   124,    -1,    -1,    63,    64,    65,
      66,    -1,    -1,    -1,    -1,    71,    72,    73,    74,    -1,
      -1,    -1,    -1,    -1,    80,   145,    82,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    98,    -1,    -1,   101,    -1,   105,   106,   107,
     108,   109,   110,   111,   112,   113,   114,   115,   116,   117,
      -1,    -1,    -1,   121,   122,   123,   124,    -1,    -1,    -1,
      -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     138,   139,    -1,    -1,   142,   143,    -1,   145,   146,    -1,
     148,    13,    14,    -1,   152,    -1,    -1,    -1,    -1,   219,
     220,   221,    -1,    -1,    -1,    -1,    -1,    -1,   166,    -1,
      -1,   231,   170,    -1,    -1,   235,    -1,   237,   238,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,   195,   196,   197,
      -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   219,   220,   221,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   231,    -1,    -1,    -1,   235,
      -1,   237,    -1,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,    -1,    -1,    -1,   121,
     122,   123,   124,    -1,    -1,    -1,    -1,   129,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   138,   139,    -1,    -1,
     142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   166,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,
      -1,    -1,    -1,   195,   196,   197,    -1,   276,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     276,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,    -1,
      -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   276,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   276,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   276,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   276,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   276,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   276,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     276,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,    -1,
      -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   276,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   276,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   276,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   276,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   276,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   276,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,
      -1,    -1,    -1,   272,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
      -1,    -1,   272,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,
      -1,   272,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,
     272,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,    -1,
      -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,   272,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,   272,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,    -1,    -1,    -1,    -1,    -1,   272,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,    -1,    -1,    -1,    -1,    -1,   272,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,
      -1,    -1,    -1,    -1,    -1,   272,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,
      -1,    -1,    -1,    -1,   272,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,
      -1,    -1,    -1,   272,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
      -1,    -1,   272,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,
      -1,   272,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,
     272,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,    -1,
      -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,   272,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,   272,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,    -1,    -1,    -1,    -1,    -1,   272,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,    -1,    -1,    -1,    -1,    -1,   272,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,
      -1,    -1,    -1,    -1,    -1,   272,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,
      -1,    -1,    -1,    -1,   272,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,
      -1,    -1,    -1,   272,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
      -1,    -1,   272,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,
      -1,   272,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,
     272,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,    -1,
      -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,   272,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,   272,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,    -1,    -1,    -1,    -1,    -1,   272,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,    -1,    -1,    -1,    -1,    -1,   272,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,
      -1,    -1,    -1,    -1,    -1,   272,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,
      -1,    -1,    -1,    -1,   272,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,
      -1,    -1,    -1,   272,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
      -1,    -1,   272,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,
      -1,   272,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,
     272,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,    -1,
      -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,   272,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,   272,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,    -1,    -1,    -1,    -1,    -1,   272,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,    -1,    -1,    -1,    -1,    -1,   272,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,
      -1,    -1,    -1,    -1,    -1,   272,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,
      -1,    -1,    -1,    -1,   272,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,
      -1,    -1,    -1,   272,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
      -1,    -1,   272,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,
      -1,   272,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,
     272,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,    -1,
      -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,   271,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,    -1,    -1,    -1,    -1,   271,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,
      -1,    -1,    -1,    -1,   271,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,
      -1,   270,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,   270,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,    -1,    -1,    -1,   270,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,
      -1,    -1,   270,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,   270,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,    -1,    -1,   270,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,
      -1,    -1,    -1,   270,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
     270,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,    -1,
      -1,    -1,    -1,   266,    -1,    -1,    -1,   270,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,    -1,    -1,    -1,   270,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,
      -1,   270,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,   270,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,    -1,    -1,    -1,   270,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,
      -1,    -1,   270,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,   270,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   268,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint16 yystos[] =
{
       0,     1,   278,   279,     6,     0,     4,    13,    14,    47,
      48,    49,    68,    69,    70,    75,    76,    81,    86,    87,
      88,    89,    90,    91,    92,    94,    95,    97,   102,   103,
     104,   105,   106,   107,   108,   109,   110,   111,   112,   113,
     114,   115,   116,   117,   120,   121,   122,   123,   124,   127,
     129,   131,   132,   134,   135,   136,   137,   138,   139,   140,
     141,   142,   143,   144,   145,   146,   147,   150,   151,   152,
     154,   155,   156,   157,   158,   159,   160,   161,   162,   163,
     164,   165,   166,   167,   168,   169,   170,   171,   172,   173,
     174,   175,   176,   177,   178,   179,   183,   184,   185,   189,
     194,   195,   196,   197,   200,   202,   204,   205,   206,   207,
     208,   209,   210,   211,   212,   213,   214,   215,   216,   217,
     224,   225,   226,   227,   236,   238,   239,   280,   282,   283,
     304,   323,   325,   329,   332,   333,   334,   335,   336,   337,
     338,   339,   346,   348,   349,   355,   356,   357,   358,   364,
     390,   391,   271,   275,    14,   111,   267,   267,   267,     6,
     271,     6,     6,     6,     6,   267,     6,   271,     6,   271,
     271,     6,     6,     6,     6,   269,   269,     4,   366,   391,
     267,   269,   301,   105,   108,   111,   113,   325,   301,   267,
     267,   267,     4,   267,   267,   267,     4,   267,   267,   267,
     267,   267,   267,   267,   267,   267,   267,   267,   271,   128,
     111,     6,     6,   271,   105,   108,   111,   124,   328,   113,
     267,     3,    10,    11,    12,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    59,    60,    61,
      62,    67,    68,    77,    78,    79,    83,    84,    85,    88,
      96,    99,   105,   108,   111,   113,   124,   125,   126,   129,
     138,   143,   145,   148,   200,   218,   222,   223,   228,   229,
     230,   232,   233,   234,   255,   256,   262,   267,   271,   274,
     325,   326,   329,   339,   346,   348,   359,   360,   364,   366,
     372,   375,   391,   267,   271,   271,   111,   111,   138,   108,
     111,   113,   325,   108,   111,   112,   113,   124,   195,   326,
     108,   111,   267,   108,   170,   200,   216,   217,   271,   255,
     256,   267,   271,   369,   370,   369,   271,   271,   369,   271,
     271,   267,   111,   113,   111,   108,     4,    97,   211,   271,
     391,     4,     6,   105,     6,   271,   271,   271,   108,   111,
     108,   111,   124,   327,     5,   267,   271,   372,   374,   111,
       4,     4,     4,   374,     4,   111,   267,   111,   267,   267,
       4,   271,   378,   391,     4,   267,   267,   267,     6,    33,
     256,   359,   391,     6,   269,     5,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    63,    64,    65,    66,    71,
      72,    73,    74,    80,    82,    98,   101,   219,   220,   221,
     231,   235,   237,   382,   391,   267,     4,   382,     5,   271,
       5,   271,   325,   359,   269,     6,   271,     6,     6,     6,
       6,   267,   271,     6,     6,   267,   271,     6,   275,     7,
     145,   211,   240,   241,   242,   243,   264,   265,   267,   269,
     273,   299,   300,   301,   325,   359,   381,   382,   391,     4,
     329,   330,   331,   271,     6,   359,   381,   382,   391,   381,
     381,   359,   381,   388,   389,   391,   359,   331,   331,   359,
     306,   310,   267,   368,     9,   382,   267,   382,   359,   359,
     359,   267,   359,   359,   359,   267,   359,   359,   359,   359,
     359,   359,   359,   381,   359,   359,   359,   359,   374,   267,
     256,   359,   375,   376,   271,   374,   372,   381,   301,   301,
     301,   301,   301,   301,   301,   301,   301,   301,   301,   301,
     301,   301,   301,   301,   301,   301,   301,   301,   301,   301,
     301,   301,   301,   301,   267,   269,   301,   301,   301,   301,
     301,   301,   267,   301,   301,   267,   325,   326,   326,   326,
     271,   301,   301,     5,   271,   271,   111,   108,   111,    68,
     105,   138,   325,   325,   326,   267,   301,   301,   267,   267,
     267,   359,   271,   359,   375,   359,   359,   272,   376,   366,
     391,   203,     5,   271,     8,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,   266,     9,   267,   269,   273,   300,   301,
     359,   376,   376,   267,   267,   267,   372,   374,   374,   374,
     324,   267,   271,   267,   267,   372,   271,   271,   359,     4,
     372,   271,   378,   271,   271,   369,   369,   369,   359,   359,
     255,   256,   271,   271,   369,   255,   256,   267,   331,   369,
     271,   376,   376,   359,   374,   374,   374,   267,   271,     4,
     269,   271,     6,   269,   331,     6,     6,   271,   331,   331,
     331,   271,   271,   271,   374,   359,     8,     7,   271,   269,
     269,   269,     6,     6,   267,   359,   267,   359,   359,   273,
     359,   271,   203,   359,   359,   359,   301,   359,     6,   257,
       9,   267,   269,   273,   359,   301,   301,   301,   267,   267,
     267,   301,   301,   301,   301,   301,   301,   301,   301,   301,
     301,   267,   267,   301,   267,   269,     6,     6,   271,     6,
       8,   331,     6,     8,   331,   267,   271,   381,   376,   359,
     331,   372,   372,   271,   382,   325,     7,   359,   359,     4,
      26,    37,    38,   114,   115,   200,   201,   303,   372,     6,
     268,   270,   271,   302,   271,     6,   271,     6,     9,   267,
     269,   273,   391,   272,   138,   143,   145,   146,   148,   323,
     325,   359,     6,   268,   276,     9,   267,   269,   273,   268,
     276,   268,   276,   276,   268,   276,     9,   267,   273,   276,
     272,   272,   276,   270,   276,   305,   270,   305,   100,   367,
     365,   391,   276,   359,   276,   268,   268,   268,   359,   268,
     268,   268,   359,   268,   268,   268,   268,   268,   268,   268,
     268,   276,   268,   268,   268,   272,     7,   359,   257,   272,
     276,   359,     6,     6,   268,   359,   359,   359,   359,   359,
     359,   359,   359,   359,   359,   359,   359,   359,   359,   359,
     359,   359,   359,   375,   359,   359,   359,   359,   359,   359,
     359,   359,   359,   375,   375,   391,   271,   359,   359,   381,
     359,   381,   372,   381,   381,   388,   271,   271,   271,   271,
     359,   302,   391,     8,   359,   359,   271,   271,   271,   327,
     271,   271,   374,   372,   271,   381,   381,   375,   366,   382,
     366,   376,   268,   272,   273,   301,    68,     8,   359,   359,
     359,   359,   359,   359,   359,   359,   359,   359,   359,   359,
     359,   359,   271,   359,   375,   359,   359,   359,   359,   359,
     391,   359,   359,   303,   271,   302,   268,   272,   272,   359,
     359,   359,     7,     7,   352,   352,   267,   359,   359,   359,
     359,     6,   176,   376,   376,   271,   268,     6,   331,   271,
     331,   331,   276,   276,   276,   369,   369,   330,   330,   276,
     359,   272,   343,   276,   331,   272,   272,   268,     7,   353,
       6,     7,   359,   359,     6,   359,   331,   359,   272,   376,
     272,   272,   272,   376,   376,   359,     6,   268,   272,   359,
     376,   359,   359,   359,   359,   268,   359,   268,   268,   200,
     276,   331,   271,     8,   268,   268,   359,   359,   391,   303,
     270,   388,   381,   388,   381,   381,   381,   381,   381,   381,
     359,   381,   381,   381,   381,   274,   384,   391,   382,   381,
     381,   381,   366,   391,   376,   272,   272,   272,   272,   359,
     331,   270,   272,   268,   152,   170,   347,   268,   272,   276,
     359,     6,   271,   372,   268,   270,   273,     7,     7,   299,
     300,     6,   376,     7,   243,   299,   359,   284,   391,   359,
     359,   303,   269,   267,   138,   325,   326,   325,   271,   272,
       6,   250,   251,   281,   376,   391,   359,   359,   303,     6,
     376,     6,   376,   359,     6,   381,   389,   391,   268,   303,
     359,   271,   359,     6,   391,     6,   381,   359,   268,   269,
     359,   276,   382,     7,     7,     7,   268,     7,     7,     7,
     268,     7,     7,     7,     7,     7,     7,     7,   359,     7,
       7,     7,   359,   268,     6,   271,   359,   375,   272,     6,
     302,   302,   302,   302,   302,   302,   302,   302,   302,   302,
     302,   302,   276,   302,   302,   302,   302,   302,   302,   302,
     302,   302,   276,   276,   276,   276,   276,   268,   270,   270,
     376,   276,   276,   302,   276,   302,   276,   276,   276,   268,
     376,   359,   359,   359,   361,   302,   272,   272,   272,   359,
     359,   359,   271,   359,   377,   382,   359,   276,   276,   302,
     302,   268,   273,   268,   273,   276,   301,   362,   272,     7,
     303,   302,   372,   272,     8,     8,   376,   273,   268,   270,
     267,   269,   300,   301,   376,     7,   271,   271,   268,   268,
     268,   359,   372,     4,   351,     6,   319,   359,   382,   268,
     272,   268,   268,   359,   272,   272,   376,   273,   272,   331,
     272,   272,   369,   359,   359,   272,   272,   359,   369,   149,
     149,   167,   180,   181,   182,   186,   187,   344,   345,   369,
     272,   340,   271,   271,     7,   359,     6,   359,   268,   272,
     270,   272,   270,   272,     6,   271,     6,   271,   271,   272,
     272,   272,     6,   272,   270,   270,   276,   268,     7,   268,
       7,     7,   273,   359,   272,   359,   359,   273,   267,   269,
       7,   273,   302,   276,   302,   302,   268,   268,   276,   302,
     302,   276,   276,   302,   302,   302,   302,   359,   302,     9,
     383,   276,   268,   276,   302,   273,   276,   363,   270,   272,
     268,   272,   275,   203,     7,   170,     6,   359,   272,   271,
       6,   372,   272,   359,     6,     7,   299,   300,   273,   299,
     300,   303,   271,   379,   391,   382,   359,     6,   272,    50,
      50,   372,   272,     4,   190,   191,   192,   193,   272,   287,
     291,   294,   296,   297,   338,   273,   268,   270,   267,   359,
     359,   267,   271,   267,   271,     8,   376,   381,   268,   273,
     268,   270,   267,   268,   268,   276,   273,   267,   272,   359,
     276,     7,   301,     4,    26,    37,    38,   313,   314,   315,
     302,   359,   302,   369,   372,   372,     7,   372,   372,   372,
       7,   372,   372,   372,   372,   372,   372,   372,   268,   276,
     372,   372,   372,     6,     7,   330,   359,   359,   359,   359,
     359,   359,   272,   359,   359,   359,   372,   381,   381,   272,
     272,   272,   272,   276,   312,   272,   272,   272,   359,   272,
     272,   276,   272,   359,   359,   303,   303,   359,   359,   268,
     372,   301,   359,   359,   272,   303,   300,   273,   300,   359,
     359,   302,   272,   372,   376,   376,     7,     7,     7,   149,
     350,     6,   268,   276,     7,     7,     7,     6,     7,     7,
     272,     4,   303,   272,   276,   276,   276,   272,   272,   123,
       4,     6,   359,   271,     6,   267,     6,   188,     6,   188,
     272,   345,   276,   344,   330,   330,   372,     6,   271,   105,
       6,     6,     6,   359,   359,   381,   111,     7,     7,     6,
       6,   359,     7,   372,     7,   372,   372,     4,   276,     8,
       8,   268,   303,   303,   303,   376,   381,   359,   381,   274,
     276,   316,   381,   381,   303,   381,   268,   276,     6,   271,
     325,   271,     6,   359,     6,   271,   372,   272,   272,   359,
       6,   200,   201,   303,   359,     6,     7,   378,   380,     6,
     269,     6,     6,   302,   301,   301,     6,   288,   267,   267,
     271,   298,     6,   303,   273,   381,   359,   270,   268,   359,
       8,   376,   377,   359,   376,   272,   272,     6,     6,   281,
     303,   273,   359,     6,     6,   359,   303,   268,     6,   272,
     276,   359,   271,   359,   382,   302,    50,   271,   372,   382,
     385,   359,   359,   359,   270,   276,     6,   268,     6,     6,
     142,   321,   321,   372,     6,     6,     6,   372,   149,   203,
     320,     6,     6,     6,     6,     6,     6,   359,     6,     6,
       6,     5,   272,   302,   302,   302,   302,   302,   302,   302,
     276,   276,   276,   268,   302,   302,   314,   302,   129,   129,
     129,   272,   203,   382,   268,   302,   268,   301,   362,   302,
       6,   302,   267,   269,   301,   303,   268,   270,   302,     6,
     272,   272,   372,   372,   372,     4,     6,   299,   359,   372,
     372,   372,   271,   271,     7,     6,     7,   359,   359,   359,
     271,   271,   271,   269,     6,   359,   372,   359,     6,     6,
     359,   369,   272,   272,   272,     6,   376,   271,   272,   272,
     272,   276,   271,   359,   359,   270,   372,     6,   372,     6,
     199,   359,   359,   359,   267,   269,     6,     6,     7,   302,
     276,   276,   302,   276,   359,     4,   215,   317,   318,   302,
     268,   302,   363,   382,   359,   271,   331,     6,   331,   276,
       6,     6,   273,     7,     7,   299,   300,     6,   378,   272,
     276,   359,   299,   271,   302,   386,   387,   388,   386,   267,
     359,   359,   371,   372,   271,   267,     4,     6,   268,     6,
     268,   272,   272,   272,   268,   272,     6,     6,   381,   267,
       4,   268,   276,   267,   359,   272,   276,   372,   382,     7,
     301,   311,   359,   375,   315,     6,   369,     6,     6,     6,
     149,   322,   105,   124,   109,     6,   268,   276,     5,     6,
     359,   359,   359,   271,   271,   271,   111,   359,   268,   362,
     359,   359,   302,   300,   271,   271,     6,   320,     6,   359,
     372,   149,   149,     4,     6,   376,   376,   359,   359,   382,
     272,   268,   272,   276,   330,   330,   359,   359,   272,   276,
     268,   272,   276,   272,   376,     6,     6,     6,   376,   359,
       6,     6,     6,     6,     6,   372,   272,   276,     8,   272,
     268,   256,   271,   359,   373,   382,   381,   359,   381,   359,
     382,   385,   387,   382,   276,   268,   276,   272,   359,   347,
     347,   372,   303,   379,   382,   359,     6,     6,   378,   270,
     372,   388,     6,   302,   302,   285,   359,   276,   276,   272,
     276,   286,   359,   359,     6,     6,     6,     6,     6,   359,
     359,   268,   272,     6,   359,   307,   309,   271,   387,   272,
     276,     7,     7,   153,     6,   271,   271,   271,   359,     5,
     302,   302,   276,   359,   359,   359,   271,   302,   268,   268,
     270,   376,   376,     6,     6,   359,   359,   271,   272,   272,
     271,     6,     6,   271,   359,   272,   272,   272,   270,     6,
     372,     7,   271,   359,     6,   272,   272,   272,   198,   359,
     359,   271,   272,   376,     6,     6,     6,   268,   302,   302,
     318,   382,   272,   272,   272,   272,     7,     6,     6,     6,
     273,     6,   272,     6,     6,   268,   276,   359,   359,   271,
     372,   272,   276,   268,   268,   276,   272,   312,   316,   372,
     302,   359,   382,   391,   376,   376,   359,   268,     6,   359,
     276,   272,   276,   359,   362,   272,   272,     6,     6,   371,
     154,   155,   159,   354,   154,   155,   354,   376,   330,   272,
     276,     6,   272,   372,   331,   272,     6,     6,   359,   272,
     272,   376,   272,   268,     6,   271,     6,   378,   201,   289,
     359,   276,   276,   371,     6,   359,   359,     6,   272,   272,
     308,     7,   267,   272,   272,   272,   276,   359,   359,   272,
     268,   271,   272,   271,   369,   372,     6,   271,   369,     6,
     272,   272,   359,     6,   149,   272,   341,   271,     6,   272,
       6,   331,     6,   271,   359,   359,   272,   276,   312,   382,
     268,   359,   272,   272,   376,     6,   369,     6,   369,     6,
       6,   272,   359,   344,   331,   347,   286,   268,   276,     6,
     271,   359,   272,   276,   272,   276,   276,     6,   272,   272,
     342,   272,   272,   292,   359,   371,   272,   359,   369,   369,
     344,     6,     6,   271,   268,   272,     6,   302,   276,   276,
     272,   290,   381,   295,   271,   359,   359,   272,   276,   271,
     371,   272,   272,     6,   381,   293,   381,   272,     6,     6,
     272,   276,     6,     6,   381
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
#line 288 "Gmsh.y"
    { yyerrok; return 1; ;}
    break;

  case 6:
#line 299 "Gmsh.y"
    { return 1; ;}
    break;

  case 7:
#line 300 "Gmsh.y"
    { return 1; ;}
    break;

  case 8:
#line 301 "Gmsh.y"
    { return 1; ;}
    break;

  case 9:
#line 303 "Gmsh.y"
    {
      // synchronize with GModel before switching kernel
      if(GModel::current()->getGEOInternals()->getChanged())
        GModel::current()->getGEOInternals()->synchronize(GModel::current());
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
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
#line 336 "Gmsh.y"
    { return 1; ;}
    break;

  case 11:
#line 340 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (1)].l)); ;}
    break;

  case 12:
#line 341 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (2)].l)); return 1; ;}
    break;

  case 13:
#line 342 "Gmsh.y"
    { ;}
    break;

  case 14:
#line 343 "Gmsh.y"
    { return 1; ;}
    break;

  case 15:
#line 344 "Gmsh.y"
    { return 1; ;}
    break;

  case 16:
#line 345 "Gmsh.y"
    { return 1; ;}
    break;

  case 17:
#line 347 "Gmsh.y"
    { ;}
    break;

  case 18:
#line 348 "Gmsh.y"
    { return 1; ;}
    break;

  case 19:
#line 349 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (1)].l)); ;}
    break;

  case 20:
#line 350 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (2)].l)); return 1; ;}
    break;

  case 21:
#line 351 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (1)].l)); ;}
    break;

  case 22:
#line 352 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (2)].l)); return 1; ;}
    break;

  case 23:
#line 353 "Gmsh.y"
    { return 1; ;}
    break;

  case 24:
#line 354 "Gmsh.y"
    { return 1; ;}
    break;

  case 25:
#line 355 "Gmsh.y"
    { return 1; ;}
    break;

  case 26:
#line 356 "Gmsh.y"
    { return 1; ;}
    break;

  case 27:
#line 357 "Gmsh.y"
    { return 1; ;}
    break;

  case 28:
#line 358 "Gmsh.y"
    { return 1; ;}
    break;

  case 29:
#line 359 "Gmsh.y"
    { return 1; ;}
    break;

  case 30:
#line 364 "Gmsh.y"
    {
      (yyval.c) = (char*)"w";
    ;}
    break;

  case 31:
#line 368 "Gmsh.y"
    {
      (yyval.c) = (char*)"a";
    ;}
    break;

  case 32:
#line 375 "Gmsh.y"
    {
      Msg::Direct("%s", (yyvsp[(3) - (5)].c));
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 33:
#line 380 "Gmsh.y"
    {
      Msg::Warning("%s", (yyvsp[(3) - (5)].c));
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 34:
#line 385 "Gmsh.y"
    {
      Msg::Error("%s", (yyvsp[(3) - (5)].c));
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 35:
#line 390 "Gmsh.y"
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

  case 36:
#line 404 "Gmsh.y"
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

  case 37:
#line 417 "Gmsh.y"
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

  case 38:
#line 430 "Gmsh.y"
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

  case 39:
#line 443 "Gmsh.y"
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

  case 40:
#line 471 "Gmsh.y"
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

  case 41:
#line 485 "Gmsh.y"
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

  case 42:
#line 498 "Gmsh.y"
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

  case 43:
#line 511 "Gmsh.y"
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

  case 44:
#line 529 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewData = new PViewDataList();
#endif
    ;}
    break;

  case 51:
#line 544 "Gmsh.y"
    { ViewCoord.push_back((yyvsp[(1) - (1)].d)); ;}
    break;

  case 52:
#line 546 "Gmsh.y"
    { ViewCoord.push_back((yyvsp[(3) - (3)].d)); ;}
    break;

  case 53:
#line 551 "Gmsh.y"
    { if(ViewValueList) ViewValueList->push_back((yyvsp[(1) - (1)].d)); ;}
    break;

  case 54:
#line 553 "Gmsh.y"
    { if(ViewValueList) ViewValueList->push_back((yyvsp[(3) - (3)].d)); ;}
    break;

  case 55:
#line 558 "Gmsh.y"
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

  case 56:
#line 577 "Gmsh.y"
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

  case 58:
#line 591 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(1) - (1)].c));
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 59:
#line 596 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(3) - (3)].c));
      Free((yyvsp[(3) - (3)].c));
    ;}
    break;

  case 60:
#line 604 "Gmsh.y"
    {
      ViewStrings.clear();
    ;}
    break;

  case 61:
#line 608 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewData->addString2D((yyvsp[(3) - (13)].d), (yyvsp[(5) - (13)].d), (yyvsp[(7) - (13)].d), ViewStrings);
#endif
    ;}
    break;

  case 62:
#line 617 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(1) - (1)].c));
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 63:
#line 622 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(3) - (3)].c));
      Free((yyvsp[(3) - (3)].c));
    ;}
    break;

  case 64:
#line 630 "Gmsh.y"
    {
      ViewStrings.clear();
    ;}
    break;

  case 65:
#line 634 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewData->addString3D((yyvsp[(3) - (15)].d), (yyvsp[(5) - (15)].d), (yyvsp[(7) - (15)].d), (yyvsp[(9) - (15)].d), ViewStrings);
#endif
    ;}
    break;

  case 66:
#line 644 "Gmsh.y"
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

  case 67:
#line 663 "Gmsh.y"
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

  case 68:
#line 682 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewTime.clear();
      ViewValueList = &ViewTime;
#endif
    ;}
    break;

  case 69:
#line 689 "Gmsh.y"
    {
#if defined(HAVE_POST)
      for(auto t : ViewTime) ViewData->addTime(t);
#endif
    ;}
    break;

  case 70:
#line 699 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 71:
#line 700 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 72:
#line 701 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 73:
#line 702 "Gmsh.y"
    { (yyval.i) = 3; ;}
    break;

  case 74:
#line 703 "Gmsh.y"
    { (yyval.i) = 4; ;}
    break;

  case 75:
#line 707 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 76:
#line 708 "Gmsh.y"
    { (yyval.i) = -1; ;}
    break;

  case 77:
#line 714 "Gmsh.y"
    { (yyval.c) = (char*)"("; ;}
    break;

  case 78:
#line 714 "Gmsh.y"
    { (yyval.c) = (char*)"["; ;}
    break;

  case 79:
#line 716 "Gmsh.y"
    { (yyval.c) = (char*)")"; ;}
    break;

  case 80:
#line 716 "Gmsh.y"
    { (yyval.c) = (char*)"]"; ;}
    break;

  case 81:
#line 721 "Gmsh.y"
    { (yyval.c) = (yyvsp[(1) - (1)].c); ;}
    break;

  case 82:
#line 722 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(4 * sizeof(char)); strcpy((yyval.c), "Min"); ;}
    break;

  case 83:
#line 723 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(4 * sizeof(char)); strcpy((yyval.c), "Max"); ;}
    break;

  case 84:
#line 724 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(5 * sizeof(char)); strcpy((yyval.c), "Step"); ;}
    break;

  case 85:
#line 725 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(4 * sizeof(char)); strcpy((yyval.c), "Box"); ;}
    break;

  case 86:
#line 726 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(9 * sizeof(char)); strcpy((yyval.c), "Cylinder"); ;}
    break;

  case 90:
#line 736 "Gmsh.y"
    {
      Msg::SetOnelabNumber((yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].d));
      Free((yyvsp[(3) - (7)].c));
    ;}
    break;

  case 91:
#line 741 "Gmsh.y"
    {
      Msg::SetOnelabString((yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].c));
      Free((yyvsp[(3) - (7)].c));
      Free((yyvsp[(5) - (7)].c));
    ;}
    break;

  case 92:
#line 747 "Gmsh.y"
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

  case 93:
#line 808 "Gmsh.y"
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

  case 94:
#line 823 "Gmsh.y"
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

  case 95:
#line 851 "Gmsh.y"
    {
      assignVariables((yyvsp[(1) - (9)].c), (yyvsp[(4) - (9)].l), (yyvsp[(7) - (9)].i), (yyvsp[(8) - (9)].l));
      Free((yyvsp[(1) - (9)].c));
      List_Delete((yyvsp[(4) - (9)].l));
      List_Delete((yyvsp[(8) - (9)].l));
    ;}
    break;

  case 96:
#line 861 "Gmsh.y"
    {
      assignVariable((yyvsp[(1) - (7)].c), (int)(yyvsp[(3) - (7)].d), (yyvsp[(5) - (7)].i), (yyvsp[(6) - (7)].d));
      Free((yyvsp[(1) - (7)].c));
    ;}
    break;

  case 97:
#line 866 "Gmsh.y"
    {
      incrementVariable((yyvsp[(1) - (6)].c), (int)(yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].i));
      Free((yyvsp[(1) - (6)].c));
    ;}
    break;

  case 98:
#line 874 "Gmsh.y"
    {
      assignVariable((yyvsp[(1) - (7)].c), (int)(yyvsp[(3) - (7)].d), (yyvsp[(5) - (7)].i), (yyvsp[(6) - (7)].d));
      Free((yyvsp[(1) - (7)].c));
    ;}
    break;

  case 99:
#line 879 "Gmsh.y"
    {
      incrementVariable((yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].i));
      Free((yyvsp[(1) - (6)].c));
    ;}
    break;

  case 100:
#line 887 "Gmsh.y"
    {
      gmsh_yystringsymbols[(yyvsp[(1) - (4)].c)] = std::vector<std::string>(1, (yyvsp[(3) - (4)].c));
      Free((yyvsp[(1) - (4)].c));
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 101:
#line 896 "Gmsh.y"
    {
      gmsh_yystringsymbols[(yyvsp[(1) - (8)].c)] = std::vector<std::string>();
      Free((yyvsp[(1) - (8)].c));
    ;}
    break;

  case 102:
#line 901 "Gmsh.y"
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

  case 103:
#line 913 "Gmsh.y"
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

  case 104:
#line 930 "Gmsh.y"
    {
      std::string tmp((yyvsp[(5) - (6)].c));
      StringOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (6)].c), 0, (yyvsp[(3) - (6)].c), tmp);
      Free((yyvsp[(1) - (6)].c)); Free((yyvsp[(3) - (6)].c)); Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 105:
#line 936 "Gmsh.y"
    {
      std::string tmp((yyvsp[(8) - (9)].c));
      StringOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (9)].c), (int)(yyvsp[(3) - (9)].d), (yyvsp[(6) - (9)].c), tmp);
      Free((yyvsp[(1) - (9)].c)); Free((yyvsp[(6) - (9)].c)); Free((yyvsp[(8) - (9)].c));
    ;}
    break;

  case 106:
#line 945 "Gmsh.y"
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

  case 107:
#line 963 "Gmsh.y"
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

  case 108:
#line 981 "Gmsh.y"
    {
      double d = 0.;
      if(NumberOption(GMSH_GET, (yyvsp[(1) - (5)].c), 0, (yyvsp[(3) - (5)].c), d)){
	d += (yyvsp[(4) - (5)].i);
	NumberOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (5)].c), 0, (yyvsp[(3) - (5)].c), d);
      }
      Free((yyvsp[(1) - (5)].c)); Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 109:
#line 990 "Gmsh.y"
    {
      double d = 0.;
      if(NumberOption(GMSH_GET, (yyvsp[(1) - (8)].c), (int)(yyvsp[(3) - (8)].d), (yyvsp[(6) - (8)].c), d)){
	d += (yyvsp[(7) - (8)].i);
	NumberOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (8)].c), (int)(yyvsp[(3) - (8)].d), (yyvsp[(6) - (8)].c), d);
      }
      Free((yyvsp[(1) - (8)].c)); Free((yyvsp[(6) - (8)].c));
    ;}
    break;

  case 110:
#line 1002 "Gmsh.y"
    {
      ColorOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (8)].c), 0, (yyvsp[(5) - (8)].c), (yyvsp[(7) - (8)].u));
      Free((yyvsp[(1) - (8)].c)); Free((yyvsp[(5) - (8)].c));
    ;}
    break;

  case 111:
#line 1007 "Gmsh.y"
    {
      ColorOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (11)].c), (int)(yyvsp[(3) - (11)].d), (yyvsp[(8) - (11)].c), (yyvsp[(10) - (11)].u));
      Free((yyvsp[(1) - (11)].c)); Free((yyvsp[(8) - (11)].c));
    ;}
    break;

  case 112:
#line 1015 "Gmsh.y"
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

  case 113:
#line 1035 "Gmsh.y"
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

  case 114:
#line 1058 "Gmsh.y"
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

  case 115:
#line 1078 "Gmsh.y"
    {
#if defined(HAVE_MESH)
      if(!GModel::current()->getFields()->newField((int)(yyvsp[(3) - (7)].d), (yyvsp[(6) - (7)].c)))
	yymsg(0, "Cannot create field %i of type '%s'", (int)(yyvsp[(3) - (7)].d), (yyvsp[(6) - (7)].c));
#endif
      Free((yyvsp[(6) - (7)].c));
    ;}
    break;

  case 116:
#line 1086 "Gmsh.y"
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

  case 117:
#line 1103 "Gmsh.y"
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

  case 118:
#line 1121 "Gmsh.y"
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

  case 119:
#line 1159 "Gmsh.y"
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

  case 120:
#line 1180 "Gmsh.y"
    {
#if defined(HAVE_PLUGINS)
      try {
	PluginManager::instance()->setPluginOption((yyvsp[(3) - (9)].c), (yyvsp[(6) - (9)].c), (yyvsp[(8) - (9)].d));
      }
      catch (...) {
	yymsg(0, "Unknown option '%s' or plugin '%s'", (yyvsp[(6) - (9)].c), (yyvsp[(3) - (9)].c));
      }
#endif
      Free((yyvsp[(3) - (9)].c)); Free((yyvsp[(6) - (9)].c));
    ;}
    break;

  case 121:
#line 1192 "Gmsh.y"
    {
#if defined(HAVE_PLUGINS)
      try {
	PluginManager::instance()->setPluginOption((yyvsp[(3) - (9)].c), (yyvsp[(6) - (9)].c), (yyvsp[(8) - (9)].c));
      }
      catch (...) {
	yymsg(0, "Unknown option '%s' or plugin '%s'", (yyvsp[(6) - (9)].c), (yyvsp[(3) - (9)].c));
      }
#endif
      Free((yyvsp[(3) - (9)].c)); Free((yyvsp[(6) - (9)].c)); Free((yyvsp[(8) - (9)].c));
    ;}
    break;

  case 125:
#line 1210 "Gmsh.y"
    {
      std::string key((yyvsp[(3) - (3)].c));
      std::vector<double> val(1, 0.);
      if(!gmsh_yysymbols.count(key)){
        gmsh_yysymbols[key].value = val;
      }
      Free((yyvsp[(3) - (3)].c));
    ;}
    break;

  case 126:
#line 1219 "Gmsh.y"
    {
      std::string key((yyvsp[(3) - (5)].c));
      std::vector<double> val(1, (yyvsp[(5) - (5)].d));
      if(!gmsh_yysymbols.count(key)){
        gmsh_yysymbols[key].value = val;
      }
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 127:
#line 1228 "Gmsh.y"
    { init_options(); ;}
    break;

  case 128:
#line 1230 "Gmsh.y"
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

  case 129:
#line 1248 "Gmsh.y"
    { init_options(); ;}
    break;

  case 130:
#line 1250 "Gmsh.y"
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

  case 131:
#line 1266 "Gmsh.y"
    {
      std::string key((yyvsp[(3) - (5)].c)), val((yyvsp[(5) - (5)].c));
      if(!gmsh_yystringsymbols.count(key)){
        gmsh_yystringsymbols[key] = std::vector<std::string>(1, val);
      }
      Free((yyvsp[(3) - (5)].c));
      Free((yyvsp[(5) - (5)].c));
    ;}
    break;

  case 132:
#line 1275 "Gmsh.y"
    { init_options(); ;}
    break;

  case 133:
#line 1277 "Gmsh.y"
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

  case 135:
#line 1291 "Gmsh.y"
    {
      std::string name((yyvsp[(3) - (3)].c));
      Msg::UndefineOnelabParameter(name);
      Free((yyvsp[(3) - (3)].c));
    ;}
    break;

  case 136:
#line 1299 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(doubleXstring));
      doubleXstring v = {(yyvsp[(1) - (3)].d), (yyvsp[(3) - (3)].c)};
      List_Add((yyval.l), &v);
    ;}
    break;

  case 137:
#line 1305 "Gmsh.y"
    {
      doubleXstring v = {(yyvsp[(3) - (5)].d), (yyvsp[(5) - (5)].c)};
      List_Add((yyval.l), &v);
    ;}
    break;

  case 138:
#line 1310 "Gmsh.y"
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

  case 145:
#line 1353 "Gmsh.y"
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

  case 146:
#line 1365 "Gmsh.y"
    {
      floatOptions["Min"].push_back((yyvsp[(2) - (2)].d));
    ;}
    break;

  case 147:
#line 1369 "Gmsh.y"
    {
      floatOptions["Max"].push_back((yyvsp[(2) - (2)].d));
    ;}
    break;

  case 148:
#line 1373 "Gmsh.y"
    {
      floatOptions["Step"].push_back((yyvsp[(2) - (2)].d));
    ;}
    break;

  case 149:
#line 1377 "Gmsh.y"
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

  case 150:
#line 1390 "Gmsh.y"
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

  case 151:
#line 1404 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      std::string val((yyvsp[(2) - (2)].c));
      charOptions[key].push_back(val);
      Free((yyvsp[(1) - (2)].c));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 152:
#line 1412 "Gmsh.y"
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

  case 157:
#line 1437 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      double val = (yyvsp[(2) - (2)].d);
      floatOptions[key].push_back(val);
      Free((yyvsp[(1) - (2)].c));
    ;}
    break;

  case 158:
#line 1445 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      std::string val((yyvsp[(2) - (2)].c));
      charOptions[key].push_back(val);
      Free((yyvsp[(1) - (2)].c));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 159:
#line 1454 "Gmsh.y"
    {
      std::string key("Macro");
      std::string val((yyvsp[(2) - (2)].c));
      charOptions[key].push_back(val);
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 160:
#line 1462 "Gmsh.y"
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

  case 161:
#line 1476 "Gmsh.y"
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

  case 162:
#line 1494 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(1) - (1)].d);
    ;}
    break;

  case 163:
#line 1498 "Gmsh.y"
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

  case 164:
#line 1509 "Gmsh.y"
    {
      (yyval.i) = GModel::current()->setPhysicalName(std::string((yyvsp[(1) - (3)].c)), dim_entity, (yyvsp[(3) - (3)].d));
      Free((yyvsp[(1) - (3)].c));
    ;}
    break;

  case 165:
#line 1517 "Gmsh.y"
    {
      (yyval.l) = 0;
    ;}
    break;

  case 166:
#line 1521 "Gmsh.y"
    {
      (yyval.l) = List_Create(1, 1, sizeof(double));
      double p = (yyvsp[(4) - (5)].d);
      List_Add((yyval.l), &p);
    ;}
    break;

  case 167:
#line 1527 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(4) - (5)].l);
    ;}
    break;

  case 168:
#line 1531 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      double flag = -1;
      List_Add((yyval.l), &flag);
      for(int i = 0; i < List_Nbr((yyvsp[(4) - (5)].l)); i++)
        List_Add((yyval.l), List_Pointer((yyvsp[(4) - (5)].l), i));
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 169:
#line 1542 "Gmsh.y"
    {
      for(int i = 0; i < 4; i++) (yyval.v)[i] = 0.;
    ;}
    break;

  case 170:
#line 1546 "Gmsh.y"
    {
      for(int i = 0; i < 4; i++) (yyval.v)[i] = (yyvsp[(2) - (2)].v)[i];
    ;}
    break;

  case 171:
#line 1552 "Gmsh.y"
    {
      (yyval.d) = 0;
    ;}
    break;

  case 172:
#line 1556 "Gmsh.y"
    {
      (yyval.d) = 1;
    ;}
    break;

  case 173:
#line 1562 "Gmsh.y"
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

  case 174:
#line 1585 "Gmsh.y"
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

  case 175:
#line 1601 "Gmsh.y"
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

  case 176:
#line 1617 "Gmsh.y"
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

  case 177:
#line 1634 "Gmsh.y"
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

  case 178:
#line 1651 "Gmsh.y"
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

  case 179:
#line 1688 "Gmsh.y"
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

  case 180:
#line 1732 "Gmsh.y"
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

  case 181:
#line 1748 "Gmsh.y"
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

  case 182:
#line 1765 "Gmsh.y"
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

  case 183:
#line 1796 "Gmsh.y"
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

  case 184:
#line 1812 "Gmsh.y"
    {
      int num = (int)(yyvsp[(4) - (8)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(7) - (8)].l), tags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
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

  case 185:
#line 1829 "Gmsh.y"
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

  case 186:
#line 1845 "Gmsh.y"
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
          if(constraints.size() >= 3 && constraints[0] < 0){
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
        int sphereCenter = -1;
        if(List_Nbr((yyvsp[(7) - (8)].l)) == 1){
          double d; List_Read((yyvsp[(7) - (8)].l), 0, &d);
          sphereCenter = (int)d;
        }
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

  case 187:
#line 1895 "Gmsh.y"
    {
      yymsg(2, "'Ruled Surface' command is deprecated: use 'Surface' instead");
      int num = (int)(yyvsp[(4) - (9)].d);
      std::vector<int> wires; ListOfDouble2Vector((yyvsp[(7) - (9)].l), wires);
      int sphereCenter = -1;
      if(List_Nbr((yyvsp[(8) - (9)].l)) == 1){
        double d; List_Read((yyvsp[(8) - (9)].l), 0, &d);
        sphereCenter = (int)d;
      }
      bool r = GModel::current()->getGEOInternals()->addSurfaceFilling
        (num, wires, sphereCenter);
      if(!r) yymsg(0, "Could not add surface");
      List_Delete((yyvsp[(7) - (9)].l));
      List_Delete((yyvsp[(8) - (9)].l));
      (yyval.s).Type =  MSH_SURF_REGL;
      (yyval.s).Num = num;
    ;}
    break;

  case 188:
#line 1913 "Gmsh.y"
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

  case 189:
#line 1934 "Gmsh.y"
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

  case 190:
#line 1955 "Gmsh.y"
    {
      myGmshSurface = 0;
      (yyval.s).Type = 0;
      (yyval.s).Num = 0;
    ;}
    break;

  case 191:
#line 1961 "Gmsh.y"
    {
      myGmshSurface = gmshSurface::getSurface((int)(yyvsp[(3) - (4)].d));
      (yyval.s).Type = 0;
      (yyval.s).Num = 0;
    ;}
    break;

  case 192:
#line 1967 "Gmsh.y"
    {
      int num = (int)(yyvsp[(4) - (10)].d);
      myGmshSurface = gmshParametricSurface::NewParametricSurface(num, (yyvsp[(7) - (10)].c), (yyvsp[(8) - (10)].c), (yyvsp[(9) - (10)].c));
      (yyval.s).Type = 0;
      (yyval.s).Num = num;
    ;}
    break;

  case 193:
#line 1974 "Gmsh.y"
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
        else if(gmsh_yyfactory == "Discrete" &&
                GModel::current()->getDiscreteCADInternals()){
          if(param.size() == 4)
            r = GModel::current()->getDiscreteCADInternals()->addSphere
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

  case 194:
#line 2015 "Gmsh.y"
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

  case 195:
#line 2030 "Gmsh.y"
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
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        if(param.size() == 6)
          r = GModel::current()->getDiscreteCADInternals()->addBox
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

  case 196:
#line 2062 "Gmsh.y"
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
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        if(param.size() == 5)
          r = GModel::current()->getDiscreteCADInternals()->addTorus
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

  case 197:
#line 2096 "Gmsh.y"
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
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        if(param.size() == 5)
          r = GModel::current()->getDiscreteCADInternals()->addRectangle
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

  case 198:
#line 2129 "Gmsh.y"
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
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        if(param.size() == 4 || param.size() == 5)
          r = GModel::current()->getDiscreteCADInternals()->addDisk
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

  case 199:
#line 2164 "Gmsh.y"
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
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        if(param.size() == 7)
          r = GModel::current()->getDiscreteCADInternals()->addCylinder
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

  case 200:
#line 2199 "Gmsh.y"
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
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        if(param.size() == 8)
          r = GModel::current()->getDiscreteCADInternals()->addCone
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

  case 201:
#line 2234 "Gmsh.y"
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

  case 202:
#line 2258 "Gmsh.y"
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

  case 203:
#line 2284 "Gmsh.y"
    {
      int num = (int)(yyvsp[(4) - (9)].d);
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(7) - (9)].l), tags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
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

  case 204:
#line 2301 "Gmsh.y"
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

  case 205:
#line 2317 "Gmsh.y"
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

  case 206:
#line 2335 "Gmsh.y"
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

  case 207:
#line 2353 "Gmsh.y"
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

  case 208:
#line 2366 "Gmsh.y"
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

  case 209:
#line 2378 "Gmsh.y"
    {
      dim_entity = (yyvsp[(2) - (2)].i);
    ;}
    break;

  case 210:
#line 2382 "Gmsh.y"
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

  case 211:
#line 2408 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 212:
#line 2410 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 213:
#line 2412 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 214:
#line 2414 "Gmsh.y"
    { (yyval.i) = 3; ;}
    break;

  case 215:
#line 2416 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i) < 0 || (yyval.i) > 3) yymsg(0, "GeoEntity dim out of range [0,3]");
    ;}
    break;

  case 216:
#line 2424 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 217:
#line 2426 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 218:
#line 2428 "Gmsh.y"
    { (yyval.i) = 3; ;}
    break;

  case 219:
#line 2430 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i)<1 || (yyval.i)>3) yymsg(0, "GeoEntity dim out of range [1,3]");
    ;}
    break;

  case 220:
#line 2438 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 221:
#line 2440 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 222:
#line 2442 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i)<1 || (yyval.i)>2) yymsg(0, "GeoEntity dim out of range [1,2]");
    ;}
    break;

  case 223:
#line 2450 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 224:
#line 2452 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 225:
#line 2454 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 226:
#line 2456 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i) < 0 || (yyval.i) > 2) yymsg(0, "GeoEntity dim out of range [0,2]");
    ;}
    break;

  case 227:
#line 2466 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->translate
          (dimTags, (yyvsp[(2) - (5)].v)[0], (yyvsp[(2) - (5)].v)[1], (yyvsp[(2) - (5)].v)[2]);
      }
#if defined(HAVE_DISCRETECAD)
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        r = GModel::current()->getDiscreteCADInternals()->translate(dimTags, (yyvsp[(2) - (5)].v)[0], (yyvsp[(2) - (5)].v)[1], (yyvsp[(2) - (5)].v)[2]);
      }
#endif
      else{
        r = GModel::current()->getGEOInternals()->translate
          (dimTags, (yyvsp[(2) - (5)].v)[0], (yyvsp[(2) - (5)].v)[1], (yyvsp[(2) - (5)].v)[2]);
      }
      if(!r) yymsg(0, "Could not translate shapes");
      (yyval.l) = (yyvsp[(4) - (5)].l);
    ;}
    break;

  case 228:
#line 2488 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(10) - (11)].l), dimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->rotate
          (dimTags, (yyvsp[(5) - (11)].v)[0], (yyvsp[(5) - (11)].v)[1], (yyvsp[(5) - (11)].v)[2], (yyvsp[(3) - (11)].v)[0], (yyvsp[(3) - (11)].v)[1], (yyvsp[(3) - (11)].v)[2], (yyvsp[(7) - (11)].d));
      }
#if defined(HAVE_DISCRETECAD)
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        r = GModel::current()->getDiscreteCADInternals()->rotate
          (dimTags, (yyvsp[(5) - (11)].v)[0], (yyvsp[(5) - (11)].v)[1], (yyvsp[(5) - (11)].v)[2], (yyvsp[(3) - (11)].v)[0], (yyvsp[(3) - (11)].v)[1], (yyvsp[(3) - (11)].v)[2], (yyvsp[(7) - (11)].d));
      }
#endif
      else{
        r = GModel::current()->getGEOInternals()->rotate
          (dimTags, (yyvsp[(5) - (11)].v)[0], (yyvsp[(5) - (11)].v)[1], (yyvsp[(5) - (11)].v)[2], (yyvsp[(3) - (11)].v)[0], (yyvsp[(3) - (11)].v)[1], (yyvsp[(3) - (11)].v)[2], (yyvsp[(7) - (11)].d));
      }
      if(!r) yymsg(0, "Could not rotate shapes");
      (yyval.l) = (yyvsp[(10) - (11)].l);
    ;}
    break;

  case 229:
#line 2511 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->symmetry
          (dimTags, (yyvsp[(2) - (5)].v)[0], (yyvsp[(2) - (5)].v)[1], (yyvsp[(2) - (5)].v)[2], (yyvsp[(2) - (5)].v)[3]);
      }
#if defined(HAVE_DISCRETECAD)
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        r = GModel::current()->getDiscreteCADInternals()->symmetry
          (dimTags, (yyvsp[(2) - (5)].v)[0], (yyvsp[(2) - (5)].v)[1], (yyvsp[(2) - (5)].v)[2], (yyvsp[(2) - (5)].v)[3]);
      }
#endif
      else{
        r = GModel::current()->getGEOInternals()->symmetry
          (dimTags, (yyvsp[(2) - (5)].v)[0], (yyvsp[(2) - (5)].v)[1], (yyvsp[(2) - (5)].v)[2], (yyvsp[(2) - (5)].v)[3]);
      }
      if(!r) yymsg(0, "Could not apply symmetry transform");
      (yyval.l) = (yyvsp[(4) - (5)].l);
    ;}
    break;

  case 230:
#line 2534 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(8) - (9)].l), dimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->dilate
          (dimTags, (yyvsp[(3) - (9)].v)[0], (yyvsp[(3) - (9)].v)[1], (yyvsp[(3) - (9)].v)[2], (yyvsp[(5) - (9)].d), (yyvsp[(5) - (9)].d), (yyvsp[(5) - (9)].d));
      }
#if defined(HAVE_DISCRETECAD)
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        r = GModel::current()->getDiscreteCADInternals()->dilate
          (dimTags, (yyvsp[(3) - (9)].v)[0], (yyvsp[(3) - (9)].v)[1], (yyvsp[(3) - (9)].v)[2], (yyvsp[(5) - (9)].d), (yyvsp[(5) - (9)].d), (yyvsp[(5) - (9)].d));
      }
#endif
      else{
        r = GModel::current()->getGEOInternals()->dilate
          (dimTags, (yyvsp[(3) - (9)].v)[0], (yyvsp[(3) - (9)].v)[1], (yyvsp[(3) - (9)].v)[2], (yyvsp[(5) - (9)].d), (yyvsp[(5) - (9)].d), (yyvsp[(5) - (9)].d));
      }
      if(!r) yymsg(0, "Could not dilate shapes");
      (yyval.l) = (yyvsp[(8) - (9)].l);
    ;}
    break;

  case 231:
#line 2557 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(8) - (9)].l), dimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->dilate
          (dimTags, (yyvsp[(3) - (9)].v)[0], (yyvsp[(3) - (9)].v)[1], (yyvsp[(3) - (9)].v)[2], (yyvsp[(5) - (9)].v)[0], (yyvsp[(5) - (9)].v)[1], (yyvsp[(5) - (9)].v)[2]);
      }
#if defined(HAVE_DISCRETECAD)
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        r = GModel::current()->getDiscreteCADInternals()->dilate
          (dimTags, (yyvsp[(3) - (9)].v)[0], (yyvsp[(3) - (9)].v)[1], (yyvsp[(3) - (9)].v)[2], (yyvsp[(5) - (9)].v)[0], (yyvsp[(5) - (9)].v)[1], (yyvsp[(5) - (9)].v)[2]);
      }
#endif
      else{
        r = GModel::current()->getGEOInternals()->dilate
          (dimTags, (yyvsp[(3) - (9)].v)[0], (yyvsp[(3) - (9)].v)[1], (yyvsp[(3) - (9)].v)[2], (yyvsp[(5) - (9)].v)[0], (yyvsp[(5) - (9)].v)[1], (yyvsp[(5) - (9)].v)[2]);
      }
      if(!r) yymsg(0, "Could not dilate shapes");
      (yyval.l) = (yyvsp[(8) - (9)].l);
    ;}
    break;

  case 232:
#line 2580 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(6) - (7)].l), dimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        std::vector<double> mat;
        ListOfDouble2Vector((yyvsp[(3) - (7)].l), mat);
        r = GModel::current()->getOCCInternals()->affine(dimTags, mat);
      }
#if defined(HAVE_DISCRETECAD)
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        std::vector<double> mat;
        ListOfDouble2Vector((yyvsp[(3) - (7)].l), mat);
        r = GModel::current()->getDiscreteCADInternals()->affineTransform
          (dimTags, mat);
      }
#endif
      else{
        yymsg(0, "Affine transform only available with OpenCASCADE and Discrete "
              "geometry kernels");
      }
      if(!r) yymsg(0, "Could not transform shapes");
      List_Delete((yyvsp[(3) - (7)].l));
      (yyval.l) = (yyvsp[(6) - (7)].l);
    ;}
    break;

  case 233:
#line 2607 "Gmsh.y"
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

  case 234:
#line 2633 "Gmsh.y"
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
#if defined(HAVE_DISCRETECAD)
        else if(gmsh_yyfactory == "Discrete" &&
                GModel::current()->getDiscreteCADInternals()){
          r = GModel::current()->getDiscreteCADInternals()->copy
            (inDimTags, outDimTags);
        }
#endif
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
        if(GModel::current()->getOCCInternals() &&
           GModel::current()->getOCCInternals()->getChanged())
          GModel::current()->getOCCInternals()->synchronize(GModel::current());
        GModel::current()->synchronizeDiscreteCADInternals();
        if(GModel::current()->getGEOInternals()->getChanged())
          GModel::current()->getGEOInternals()->synchronize(GModel::current());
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

  case 235:
#line 2683 "Gmsh.y"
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

  case 236:
#line 2704 "Gmsh.y"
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

  case 237:
#line 2725 "Gmsh.y"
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

  case 238:
#line 2750 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 239:
#line 2751 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 240:
#line 2756 "Gmsh.y"
    {
      (yyval.l) = List_Create(3, 3, sizeof(Shape));
    ;}
    break;

  case 241:
#line 2760 "Gmsh.y"
    {
      List_Add((yyval.l), &(yyvsp[(2) - (2)].s));
    ;}
    break;

  case 242:
#line 2764 "Gmsh.y"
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

  case 243:
#line 2781 "Gmsh.y"
    {
      List_T *tmp = List_Create(10, 10, sizeof(double));
      getElementaryTagsForPhysicalGroups((yyvsp[(3) - (7)].i), (yyvsp[(5) - (7)].l), tmp);
      for(int i = 0; i < List_Nbr(tmp); i++){
	double d;
	List_Read(tmp, i, &d);
 	Shape s;
	s.Num = (int)d; // FIXME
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

  case 244:
#line 2801 "Gmsh.y"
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

  case 245:
#line 2821 "Gmsh.y"
    {
      List_T *tmp = List_Create(10, 10, sizeof(double));
      getParentTags((yyvsp[(3) - (7)].i), (yyvsp[(5) - (7)].l), tmp);
      for(int i = 0; i < List_Nbr(tmp); i++){
	double d;
	List_Read(tmp, i, &d);
 	Shape s;
	s.Num = (int)d; // FIXME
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

  case 246:
#line 2841 "Gmsh.y"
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

  case 247:
#line 2860 "Gmsh.y"
    {
      List_T *tmp = List_Create(10, 10, sizeof(double));
      List_T *tmp2 = List_Create(10, 10, sizeof(double));
      getAllPhysicalTags((yyvsp[(3) - (7)].i), tmp2);
      getElementaryTagsForPhysicalGroups((yyvsp[(3) - (7)].i), tmp2, tmp);
      for(int i = 0; i < List_Nbr(tmp); i++){
	double d;
	List_Read(tmp, i, &d);
 	Shape s;
	s.Num = (int)d; // FIXME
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

  case 248:
#line 2887 "Gmsh.y"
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
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        GModel::current()->getDiscreteCADInternals()->remove(dimTags);
        changed = GModel::current()->getDiscreteCADInternals()->getChanged();
        if(changed) GModel::current()->synchronizeDiscreteCADInternals();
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

  case 249:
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
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        GModel::current()->getDiscreteCADInternals()->remove(dimTags, true);
        changed = GModel::current()->getDiscreteCADInternals()->getChanged();
        if(changed) GModel::current()->synchronizeDiscreteCADInternals();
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

  case 250:
#line 2953 "Gmsh.y"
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

  case 251:
#line 2965 "Gmsh.y"
    {
#if defined(HAVE_MESH)
      GModel::current()->getFields()->deleteField((int)(yyvsp[(4) - (6)].d));
#endif
    ;}
    break;

  case 252:
#line 2971 "Gmsh.y"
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

  case 253:
#line 2986 "Gmsh.y"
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

  case 254:
#line 3017 "Gmsh.y"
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

  case 255:
#line 3029 "Gmsh.y"
    {
      gmsh_yynamespaces.clear();
    ;}
    break;

  case 256:
#line 3038 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      setColor(dimTags, (yyvsp[(2) - (5)].u), false);
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 257:
#line 3045 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(5) - (6)].l), dimTags);
      setColor(dimTags, (yyvsp[(3) - (6)].u), true);
      List_Delete((yyvsp[(5) - (6)].l));
    ;}
    break;

  case 258:
#line 3057 "Gmsh.y"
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

  case 259:
#line 3077 "Gmsh.y"
    {
      setVisibility(-1, 1, false);
    ;}
    break;

  case 260:
#line 3081 "Gmsh.y"
    {
      setVisibility(-1, 1, false);
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 261:
#line 3086 "Gmsh.y"
    {
      setVisibility(-1, 0, false);
    ;}
    break;

  case 262:
#line 3090 "Gmsh.y"
    {
      setVisibility(-1, 0, false);
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 263:
#line 3095 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (4)].l), dimTags);
      setVisibility(dimTags, 1, false);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 264:
#line 3102 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      setVisibility(dimTags, 1, true);
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 265:
#line 3109 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (4)].l), dimTags);
      setVisibility(dimTags, 0, false);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 266:
#line 3116 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      setVisibility(dimTags, 0, true);
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 267:
#line 3128 "Gmsh.y"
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
        if(GModel::current()->getOCCInternals() &&
           GModel::current()->getOCCInternals()->getChanged())
          GModel::current()->getOCCInternals()->synchronize(GModel::current());
        GModel::current()->synchronizeDiscreteCADInternals();
        if(GModel::current()->getGEOInternals()->getChanged())
          GModel::current()->getGEOInternals()->synchronize(GModel::current());
        std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(2) - (3)].c));
	CreateOutputFile(tmp, CTX::instance()->print.fileFormat);
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "Save")){
        if(GModel::current()->getOCCInternals() &&
           GModel::current()->getOCCInternals()->getChanged())
          GModel::current()->getOCCInternals()->synchronize(GModel::current());
        GModel::current()->synchronizeDiscreteCADInternals();
        if(GModel::current()->getGEOInternals()->getChanged())
          GModel::current()->getGEOInternals()->synchronize(GModel::current());
        std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(2) - (3)].c));
	CreateOutputFile(tmp, CTX::instance()->mesh.fileFormat);
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "Merge") || !strcmp((yyvsp[(1) - (3)].c), "MergeWithBoundingBox")){
	// sync CAD internals here, so that if we e.g. import a STEP file, we
        // have the correct entity tags and the numberings don't clash
        if(GModel::current()->getOCCInternals() &&
           GModel::current()->getOCCInternals()->getChanged())
          GModel::current()->getOCCInternals()->synchronize(GModel::current());
        GModel::current()->synchronizeDiscreteCADInternals();
        if(GModel::current()->getGEOInternals()->getChanged())
          GModel::current()->getGEOInternals()->synchronize(GModel::current());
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

  case 268:
#line 3204 "Gmsh.y"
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

  case 269:
#line 3222 "Gmsh.y"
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

  case 270:
#line 3247 "Gmsh.y"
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

  case 271:
#line 3262 "Gmsh.y"
    {
      if(!strcmp((yyvsp[(1) - (3)].c), "Sleep")) {
	SleepInSeconds((yyvsp[(2) - (3)].d));
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "Remesh")) {
	yymsg(0, "Surface remeshing must be reinterfaced");
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "Mesh")) {
        // part of the operation reading the script, which may hold the lock
        if(GModel::current()->getOCCInternals() &&
           GModel::current()->getOCCInternals()->getChanged())
          GModel::current()->getOCCInternals()->synchronize(GModel::current());
        GModel::current()->synchronizeDiscreteCADInternals();
        if(GModel::current()->getGEOInternals()->getChanged())
          GModel::current()->getGEOInternals()->synchronize(GModel::current());
	GModel::current()->mesh((int)(yyvsp[(2) - (3)].d), true);
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "SetOrder")) {
#if defined(HAVE_MESH)
        SetOrderN(GModel::current(), (yyvsp[(2) - (3)].d), CTX::instance()->mesh.secondOrderLinear,
                  CTX::instance()->mesh.secondOrderIncomplete,
                  CTX::instance()->mesh.meshOnlyVisible);
#endif
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "PartitionMesh")) {
        GModel::current()->partitionMesh((yyvsp[(2) - (3)].d));
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "CreateOverlaps")) {
        GModel::current()->createOverlaps((yyvsp[(2) - (3)].d));
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "SetCurrentWindow")) {
#if defined(HAVE_FLTK)
        if(FlGui::available()) FlGui::instance()->setCurrentOpenglWindow((int)(yyvsp[(2) - (3)].d));
#endif
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "SplitCurrentWindowHorizontal")) {
#if defined(HAVE_FLTK)
        if(FlGui::available()) FlGui::instance()->splitCurrentOpenglWindow('h', (yyvsp[(2) - (3)].d));
#endif
      }
      else if(!strcmp((yyvsp[(1) - (3)].c), "SplitCurrentWindowVertical")) {
#if defined(HAVE_FLTK)
        if(FlGui::available()) FlGui::instance()->splitCurrentOpenglWindow('v', (yyvsp[(2) - (3)].d));
#endif
      }
      else {
	yymsg(0, "Unknown command '%s'", (yyvsp[(1) - (3)].c));
      }
      Free((yyvsp[(1) - (3)].c));
    ;}
    break;

  case 272:
#line 3313 "Gmsh.y"
    {
#if defined(HAVE_FLTK)
      if(FlGui::available()) FlGui::instance()->splitCurrentOpenglWindow('u');
#endif
    ;}
    break;

  case 273:
#line 3319 "Gmsh.y"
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

  case 274:
#line 3331 "Gmsh.y"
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

  case 275:
#line 3363 "Gmsh.y"
    {
      Msg::Exit(0, false); // will return 0 only if no meshing error occurred
    ;}
    break;

  case 276:
#line 3367 "Gmsh.y"
    {
      Msg::Exit((int)(yyvsp[(2) - (3)].d), true); // will always return the specified value
    ;}
    break;

  case 277:
#line 3371 "Gmsh.y"
    {
      gmsh_yyerrorstate = 999; // this will be checked when yyparse returns
      YYABORT;
    ;}
    break;

  case 278:
#line 3376 "Gmsh.y"
    {
      // force sync
      if(GModel::current()->getOCCInternals())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      GModel::current()->getGEOInternals()->synchronize(GModel::current());
    ;}
    break;

  case 279:
#line 3384 "Gmsh.y"
    {
      new GModel();
      GModel::current(GModel::list.size() - 1);
    ;}
    break;

  case 280:
#line 3389 "Gmsh.y"
    {
      CTX::instance()->forcedBBox = 0;
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      if(GModel::current()->getGEOInternals()->getChanged())
        GModel::current()->getGEOInternals()->synchronize(GModel::current());
      SetBoundingBox();
    ;}
    break;

  case 281:
#line 3400 "Gmsh.y"
    {
      CTX::instance()->forcedBBox = 1;
      SetBoundingBox((yyvsp[(3) - (15)].d), (yyvsp[(5) - (15)].d), (yyvsp[(7) - (15)].d), (yyvsp[(9) - (15)].d), (yyvsp[(11) - (15)].d), (yyvsp[(13) - (15)].d));
    ;}
    break;

  case 282:
#line 3405 "Gmsh.y"
    {
#if defined(HAVE_OPENGL)
      drawContext::global()->draw(false); // not rate limited
#endif
    ;}
    break;

  case 283:
#line 3411 "Gmsh.y"
    {
#if defined(HAVE_OPENGL)
     CTX::instance()->meshChanged();
     for(std::size_t index = 0; index < PView::list.size(); index++)
       PView::list[index]->setChanged(true);
#endif
    ;}
    break;

  case 284:
#line 3419 "Gmsh.y"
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

  case 285:
#line 3430 "Gmsh.y"
    {
      GModel::current()->makeDiscreteRegionsSimplyConnected();
      GModel::current()->makeDiscreteFacesSimplyConnected();
      GModel::current()->createTopologyFromMesh();
      // Warning: this clears GEO_Internals!
      GModel::current()->exportDiscreteGEOInternals();
    ;}
    break;

  case 286:
#line 3438 "Gmsh.y"
    {
      GModel::current()->classifySurfaces((yyvsp[(3) - (9)].d), (yyvsp[(5) - (9)].d), (yyvsp[(7) - (9)].d), M_PI);
    ;}
    break;

  case 287:
#line 3442 "Gmsh.y"
    {
      GModel::current()->classifySurfaces((yyvsp[(3) - (11)].d), (yyvsp[(5) - (11)].d), (yyvsp[(7) - (11)].d), (yyvsp[(9) - (11)].d));
    ;}
    break;

  case 288:
#line 3446 "Gmsh.y"
    {
      GModel::current()->createGeometryOfDiscreteEntities();
    ;}
    break;

  case 289:
#line 3450 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (4)].l), dimTags);
      GModel::current()->createGeometryOfDiscreteEntities(dimTags);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 290:
#line 3457 "Gmsh.y"
    {
      GModel::current()->renumberMeshVertices();
    ;}
    break;

  case 291:
#line 3461 "Gmsh.y"
    {
      GModel::current()->renumberMeshElements();
    ;}
    break;

  case 292:
#line 3465 "Gmsh.y"
    {
      GModel::current()->createMEdges();
    ;}
    break;

  case 293:
#line 3469 "Gmsh.y"
    {
      GModel::current()->createMFaces();
    ;}
    break;

  case 294:
#line 3473 "Gmsh.y"
    {
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      if(GModel::current()->getGEOInternals()->getChanged())
        GModel::current()->getGEOInternals()->synchronize(GModel::current());
      GModel::current()->refineMesh(CTX::instance()->mesh.secondOrderLinear,
                                    CTX::instance()->mesh.algoSubdivide == 1,
                                    CTX::instance()->mesh.algoSubdivide == 2,
                                    CTX::instance()->mesh.algoSubdivide == 3);
    ;}
    break;

  case 295:
#line 3486 "Gmsh.y"
    {
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      if(GModel::current()->getGEOInternals()->getChanged())
        GModel::current()->getGEOInternals()->synchronize(GModel::current());
      GModel::current()->recombineMesh();
    ;}
    break;

  case 296:
#line 3496 "Gmsh.y"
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

  case 297:
#line 3516 "Gmsh.y"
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

  case 298:
#line 3542 "Gmsh.y"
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

  case 299:
#line 3558 "Gmsh.y"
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

  case 300:
#line 3575 "Gmsh.y"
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

  case 301:
#line 3592 "Gmsh.y"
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

  case 302:
#line 3614 "Gmsh.y"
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

  case 303:
#line 3636 "Gmsh.y"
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

  case 304:
#line 3671 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->createFunction
         (std::string((yyvsp[(2) - (2)].c)), gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Redefinition of function %s", (yyvsp[(2) - (2)].c));
      skip(nullptr, "Return");
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 305:
#line 3679 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->createFunction
         (std::string((yyvsp[(2) - (2)].c)), gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Redefinition of function %s", (yyvsp[(2) - (2)].c));
      skip(nullptr, "Return");
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 306:
#line 3687 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->leaveFunction
         (&gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Error while exiting function");
    ;}
    break;

  case 307:
#line 3693 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->enterFunction
         (std::string((yyvsp[(2) - (3)].c)), &gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Unknown function '%s'", (yyvsp[(2) - (3)].c));
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 308:
#line 3700 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->enterFunction
         (std::string((yyvsp[(2) - (3)].c)), &gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Unknown function '%s'", (yyvsp[(2) - (3)].c));
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 309:
#line 3707 "Gmsh.y"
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

  case 310:
#line 3727 "Gmsh.y"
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

  case 311:
#line 3753 "Gmsh.y"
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

  case 312:
#line 3765 "Gmsh.y"
    {
      ImbricatedTest--;
      if(ImbricatedTest < 0)
        yymsg(1, "Orphan EndIf");
    ;}
    break;

  case 313:
#line 3776 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > inDimTags, outDimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), inDimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->extrude
          (inDimTags, (yyvsp[(2) - (5)].v)[0], (yyvsp[(2) - (5)].v)[1], (yyvsp[(2) - (5)].v)[2], outDimTags);
      }
      else{
        r = GModel::current()->getGEOInternals()->extrude
          (inDimTags, (yyvsp[(2) - (5)].v)[0], (yyvsp[(2) - (5)].v)[1], (yyvsp[(2) - (5)].v)[2], outDimTags);
      }
      if(!r) yymsg(0, "Could not extrude shapes");
      (yyval.l) = (yyvsp[(4) - (5)].l);
      List_Reset((yyval.l));
      VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
    ;}
    break;

  case 314:
#line 3794 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > inDimTags, outDimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(10) - (11)].l), inDimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->revolve
          (inDimTags, (yyvsp[(5) - (11)].v)[0], (yyvsp[(5) - (11)].v)[1], (yyvsp[(5) - (11)].v)[2], (yyvsp[(3) - (11)].v)[0], (yyvsp[(3) - (11)].v)[1], (yyvsp[(3) - (11)].v)[2], (yyvsp[(7) - (11)].d), outDimTags);
      }
      else{
        r = GModel::current()->getGEOInternals()->revolve
          (inDimTags, (yyvsp[(5) - (11)].v)[0], (yyvsp[(5) - (11)].v)[1], (yyvsp[(5) - (11)].v)[2], (yyvsp[(3) - (11)].v)[0], (yyvsp[(3) - (11)].v)[1], (yyvsp[(3) - (11)].v)[2], (yyvsp[(7) - (11)].d), outDimTags);
      }
      if(!r) yymsg(0, "Could not extrude shapes");
      (yyval.l) = (yyvsp[(10) - (11)].l);
      List_Reset((yyval.l));
      VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
    ;}
    break;

  case 315:
#line 3812 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > inDimTags, outDimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(12) - (13)].l), inDimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        yymsg(0, "Twisting extrude not available with OpenCASCADE geometry kernel");
      }
      else{
        r = GModel::current()->getGEOInternals()->twist
          (inDimTags, (yyvsp[(7) - (13)].v)[0], (yyvsp[(7) - (13)].v)[1], (yyvsp[(7) - (13)].v)[2], (yyvsp[(3) - (13)].v)[0], (yyvsp[(3) - (13)].v)[1], (yyvsp[(3) - (13)].v)[2], (yyvsp[(5) - (13)].v)[0], (yyvsp[(5) - (13)].v)[1], (yyvsp[(5) - (13)].v)[2],
           (yyvsp[(9) - (13)].d), outDimTags);
      }
      if(!r) yymsg(0, "Could not extrude shapes");
      (yyval.l) = (yyvsp[(12) - (13)].l);
      List_Reset((yyval.l));
      VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
    ;}
    break;

  case 316:
#line 3830 "Gmsh.y"
    {
      extr.mesh.ExtrudeMesh = extr.mesh.Recombine = false;
      extr.mesh.QuadToTri = NO_QUADTRI;
      extr.mesh.ScaleLast = false;
    ;}
    break;

  case 317:
#line 3836 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > inDimTags, outDimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (7)].l), inDimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->extrude
          (inDimTags, (yyvsp[(2) - (7)].v)[0], (yyvsp[(2) - (7)].v)[1], (yyvsp[(2) - (7)].v)[2], outDimTags, &extr);
      }
      else{
        r = GModel::current()->getGEOInternals()->extrude
          (inDimTags, (yyvsp[(2) - (7)].v)[0], (yyvsp[(2) - (7)].v)[1], (yyvsp[(2) - (7)].v)[2], outDimTags, &extr);
      }
      if(!r) yymsg(0, "Could not extrude shapes");
      (yyval.l) = (yyvsp[(4) - (7)].l);
      List_Reset((yyval.l));
      VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
    ;}
    break;

  case 318:
#line 3854 "Gmsh.y"
    {
      extr.mesh.ExtrudeMesh = extr.mesh.Recombine = false;
      extr.mesh.QuadToTri = NO_QUADTRI;
      extr.mesh.ScaleLast = false;
    ;}
    break;

  case 319:
#line 3860 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > inDimTags, outDimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(10) - (13)].l), inDimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        r = GModel::current()->getOCCInternals()->revolve
          (inDimTags, (yyvsp[(5) - (13)].v)[0], (yyvsp[(5) - (13)].v)[1], (yyvsp[(5) - (13)].v)[2], (yyvsp[(3) - (13)].v)[0], (yyvsp[(3) - (13)].v)[1], (yyvsp[(3) - (13)].v)[2], (yyvsp[(7) - (13)].d), outDimTags,
           &extr);
      }
      else{
        r = GModel::current()->getGEOInternals()->revolve
          (inDimTags, (yyvsp[(5) - (13)].v)[0], (yyvsp[(5) - (13)].v)[1], (yyvsp[(5) - (13)].v)[2], (yyvsp[(3) - (13)].v)[0], (yyvsp[(3) - (13)].v)[1], (yyvsp[(3) - (13)].v)[2], (yyvsp[(7) - (13)].d), outDimTags,
           &extr);
      }
      if(!r) yymsg(0, "Could not extrude shapes");
      (yyval.l) = (yyvsp[(10) - (13)].l);
      List_Reset((yyval.l));
      VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
    ;}
    break;

  case 320:
#line 3880 "Gmsh.y"
    {
      extr.mesh.ExtrudeMesh = extr.mesh.Recombine = false;
      extr.mesh.QuadToTri = NO_QUADTRI;
      extr.mesh.ScaleLast = false;
    ;}
    break;

  case 321:
#line 3886 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > inDimTags, outDimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(12) - (15)].l), inDimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        yymsg(0, "Twisting extrude not available with OpenCASCADE geometry kernel");
      }
      else{
        r = GModel::current()->getGEOInternals()->twist
          (inDimTags, (yyvsp[(7) - (15)].v)[0], (yyvsp[(7) - (15)].v)[1], (yyvsp[(7) - (15)].v)[2], (yyvsp[(3) - (15)].v)[0], (yyvsp[(3) - (15)].v)[1], (yyvsp[(3) - (15)].v)[2], (yyvsp[(5) - (15)].v)[0], (yyvsp[(5) - (15)].v)[1], (yyvsp[(5) - (15)].v)[2],
           (yyvsp[(9) - (15)].d),  outDimTags, &extr);
      }
      if(!r) yymsg(0, "Could not extrude shapes");
      (yyval.l) = (yyvsp[(12) - (15)].l);
      List_Reset((yyval.l));
      VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
    ;}
    break;

  case 322:
#line 3904 "Gmsh.y"
    {
      extr.mesh.ExtrudeMesh = extr.mesh.Recombine = false;
      extr.mesh.QuadToTri = NO_QUADTRI;
      extr.mesh.ScaleLast = false;
    ;}
    break;

  case 323:
#line 3910 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > inDimTags, outDimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (6)].l), inDimTags);
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        yymsg(0, "Boundary layer extrusion not available with OpenCASCADE geometry kernel");
      }
      else{
        r = GModel::current()->getGEOInternals()->boundaryLayer
          (inDimTags, outDimTags, &extr);
      }
      if(!r) yymsg(0, "Could not extrude shapes");
      (yyval.l) = (yyvsp[(3) - (6)].l);
      List_Reset((yyval.l));
      VectorOfPairs2ListOfShapes(outDimTags, (yyval.l));
    ;}
    break;

  case 324:
#line 3927 "Gmsh.y"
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

  case 325:
#line 3943 "Gmsh.y"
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

  case 326:
#line 3960 "Gmsh.y"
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

  case 327:
#line 3978 "Gmsh.y"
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
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        std::vector<int> regions, edges;
        ListOfDouble2Vector((yyvsp[(3) - (10)].l), regions); ListOfDouble2Vector((yyvsp[(6) - (10)].l), edges);
        std::vector<double> radii;
        ListOfDouble2Vector((yyvsp[(9) - (10)].l), radii);
        std::vector<std::pair<int, int> > outDimTags;
        r = GModel::current()->getDiscreteCADInternals()->fillet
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

  case 328:
#line 4015 "Gmsh.y"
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

  case 329:
#line 4042 "Gmsh.y"
    {
    ;}
    break;

  case 330:
#line 4045 "Gmsh.y"
    {
    ;}
    break;

  case 331:
#line 4051 "Gmsh.y"
    {
      int n = (int)fabs((yyvsp[(3) - (5)].d));
      if(n){ // we accept n==0 to easily disable layers
        extr.mesh.ExtrudeMesh = true;
        extr.mesh.NbLayer = 1;
        extr.mesh.NbElmLayer.clear();
        extr.mesh.hLayer.clear();
        extr.mesh.NbElmLayer.push_back((int)fabs((yyvsp[(3) - (5)].d)));
        extr.mesh.hLayer.push_back(1.);
      }
    ;}
    break;

  case 332:
#line 4063 "Gmsh.y"
    {
      extr.mesh.ExtrudeMesh = true;
      extr.mesh.NbLayer = List_Nbr((yyvsp[(3) - (7)].l));
      if(List_Nbr((yyvsp[(3) - (7)].l)) == List_Nbr((yyvsp[(5) - (7)].l))){
	extr.mesh.NbElmLayer.clear();
	extr.mesh.hLayer.clear();
	for(int i = 0; i < List_Nbr((yyvsp[(3) - (7)].l)); i++){
	  double d;
	  List_Read((yyvsp[(3) - (7)].l), i, &d);
	  extr.mesh.NbElmLayer.push_back((d > 0) ? (int)d : 1);
	  List_Read((yyvsp[(5) - (7)].l), i, &d);
	  extr.mesh.hLayer.push_back(d);
	}
      }
      else
	yymsg(0, "Wrong layer definition {%d, %d}", List_Nbr((yyvsp[(3) - (7)].l)), List_Nbr((yyvsp[(5) - (7)].l)));
      List_Delete((yyvsp[(3) - (7)].l));
      List_Delete((yyvsp[(5) - (7)].l));
    ;}
    break;

  case 333:
#line 4083 "Gmsh.y"
    {
      extr.mesh.ScaleLast = true;
    ;}
    break;

  case 334:
#line 4087 "Gmsh.y"
    {
      extr.mesh.Recombine = true;
    ;}
    break;

  case 335:
#line 4091 "Gmsh.y"
    {
      extr.mesh.Recombine = (yyvsp[(2) - (3)].d) ? true : false;
    ;}
    break;

  case 336:
#line 4095 "Gmsh.y"
    {
      extr.mesh.QuadToTri = QUADTRI_ADDVERTS_1;
    ;}
    break;

  case 337:
#line 4099 "Gmsh.y"
    {
      extr.mesh.QuadToTri = QUADTRI_ADDVERTS_1_RECOMB;
    ;}
    break;

  case 338:
#line 4103 "Gmsh.y"
    {
      extr.mesh.QuadToTri = QUADTRI_NOVERTS_1;
    ;}
    break;

  case 339:
#line 4107 "Gmsh.y"
    {
      extr.mesh.QuadToTri = QUADTRI_NOVERTS_1_RECOMB;
    ;}
    break;

  case 340:
#line 4111 "Gmsh.y"
    {
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(6) - (9)].l), tags);
      int num = (int)(yyvsp[(3) - (9)].d);
      GModel::current()->getGEOInternals()->addDiscreteSurface(num);
      extr.mesh.Holes[num].first = (yyvsp[(8) - (9)].d);
      extr.mesh.Holes[num].second = tags;
      List_Delete((yyvsp[(6) - (9)].l));
    ;}
    break;

  case 341:
#line 4120 "Gmsh.y"
    {
      if(!strcmp((yyvsp[(2) - (6)].c), "Index"))
        extr.mesh.BoundaryLayerIndex = (yyvsp[(4) - (6)].d);
      else if(!strcmp((yyvsp[(2) - (6)].c), "View"))
        extr.mesh.ViewIndex = (yyvsp[(4) - (6)].d);
      Free((yyvsp[(2) - (6)].c));
    ;}
    break;

  case 342:
#line 4132 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Union; ;}
    break;

  case 343:
#line 4133 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Intersection; ;}
    break;

  case 344:
#line 4134 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Difference; ;}
    break;

  case 345:
#line 4135 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Section; ;}
    break;

  case 346:
#line 4136 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Fragments; ;}
    break;

  case 347:
#line 4140 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 348:
#line 4141 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 349:
#line 4142 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 350:
#line 4143 "Gmsh.y"
    { (yyval.i) = (yyvsp[(2) - (3)].d) ? 1 : 0; ;}
    break;

  case 351:
#line 4144 "Gmsh.y"
    { (yyval.i) = (yyvsp[(3) - (4)].d) ? 2 : 0; ;}
    break;

  case 352:
#line 4149 "Gmsh.y"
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
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        std::vector<std::pair<int, int > > object, tool, out;
        std::vector<std::vector<std::pair<int, int > > > outMap;
        ListOfShapes2VectorOfPairs((yyvsp[(3) - (9)].l), object);
        ListOfShapes2VectorOfPairs((yyvsp[(7) - (9)].l), tool);
        if((yyvsp[(1) - (9)].i) == OCC_Internals::Fragments)
          r = GModel::current()->getDiscreteCADInternals()->booleanFragments
            (object, tool, out, outMap, -1, (yyvsp[(4) - (9)].i), (yyvsp[(8) - (9)].i));
        else if((yyvsp[(1) - (9)].i) > OCC_Internals::Difference)
          yymsg(0, "BooleanSection not available with the Discrete geometry "
                "kernel");
        else
          r = GModel::current()->getDiscreteCADInternals()->booleanOperation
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

  case 353:
#line 4191 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      bool r = true;
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()){
        std::vector<std::pair<int, int> > out;
        std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(3) - (4)].c));
        GModel::current()->getOCCInternals()->importShapes(tmp, true, out);
        VectorOfPairs2ListOfShapes(out, (yyval.l));
      }
#if defined(HAVE_DISCRETECAD)
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        std::vector<std::pair<int, int> > out;
        std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(3) - (4)].c));
        r = GModel::current()->getDiscreteCADInternals()->importTriangulations
          (tmp, out);
        VectorOfPairs2ListOfShapes(out, (yyval.l));
      }
#endif
      else{
        yymsg(0, "ShapeFromFile only available with OpenCASCADE and Discrete "
              "geometry kernels");
      }
      if(!r) yymsg(0, "Could import shape");
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 354:
#line 4218 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteClassify((yyvsp[(3) - (7)].l), (yyvsp[(6) - (7)].d), M_PI, (yyval.l));
      List_Delete((yyvsp[(3) - (7)].l));
    ;}
    break;

  case 355:
#line 4224 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteClassify((yyvsp[(3) - (9)].l), (yyvsp[(6) - (9)].d), (yyvsp[(8) - (9)].d), (yyval.l));
      List_Delete((yyvsp[(3) - (9)].l));
    ;}
    break;

  case 356:
#line 4230 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteShapeFromFile((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].d), M_PI, -1., (yyval.l));
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 357:
#line 4236 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteShapeFromFile((yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].d), (yyvsp[(7) - (8)].d), -1., (yyval.l));
      Free((yyvsp[(3) - (8)].c));
    ;}
    break;

  case 358:
#line 4242 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteShapeFromFile((yyvsp[(3) - (10)].c), (yyvsp[(5) - (10)].d), (yyvsp[(7) - (10)].d), (yyvsp[(9) - (10)].d), (yyval.l));
      Free((yyvsp[(3) - (10)].c));
    ;}
    break;

  case 359:
#line 4252 "Gmsh.y"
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
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()){
        std::vector<std::pair<int, int> > object, tool, out;
        std::vector<std::vector<std::pair<int, int > > > outMap;
        ListOfShapes2VectorOfPairs((yyvsp[(7) - (14)].l), object);
        ListOfShapes2VectorOfPairs((yyvsp[(11) - (14)].l), tool);
        if((yyvsp[(1) - (14)].i) == OCC_Internals::Fragments)
          r = GModel::current()->getDiscreteCADInternals()->booleanFragments
            (object, tool, out, outMap, (int)(yyvsp[(3) - (14)].d), (yyvsp[(8) - (14)].i), (yyvsp[(12) - (14)].i));
        else if((yyvsp[(1) - (14)].i) > OCC_Internals::Difference)
          yymsg(0, "BooleanSection not available with the Discrete geometry "
                "kernel");
        else
          r = GModel::current()->getDiscreteCADInternals()->booleanOperation
            ((yyvsp[(1) - (14)].i), object, tool, out, outMap, (int)(yyvsp[(3) - (14)].d), (yyvsp[(8) - (14)].i), (yyvsp[(12) - (14)].i));
      }
#endif
      if(!r) yymsg(0, "Could not apply boolean operator");
      List_Delete((yyvsp[(7) - (14)].l));
      List_Delete((yyvsp[(11) - (14)].l));
    ;}
    break;

  case 360:
#line 4291 "Gmsh.y"
    {
      (yyval.v)[0] = (yyval.v)[1] = 1.;
    ;}
    break;

  case 361:
#line 4295 "Gmsh.y"
    {
      if(!strcmp((yyvsp[(2) - (3)].c), "Progression") || !strcmp((yyvsp[(2) - (3)].c), "Power"))
        (yyval.v)[0] = 1.;
      else if(!strcmp((yyvsp[(2) - (3)].c), "Bump"))
        (yyval.v)[0] = 2.;
      else if(!strcmp((yyvsp[(2) - (3)].c), "Beta"))
        (yyval.v)[0] = 3.;
      else if(!strcmp((yyvsp[(2) - (3)].c), "Progression_HWall"))
        (yyval.v)[0] = 5.;
      else if(!strcmp((yyvsp[(2) - (3)].c), "Bump_HWall"))
        (yyval.v)[0] = 6.;
      else if(!strcmp((yyvsp[(2) - (3)].c), "Beta_HWall"))
        (yyval.v)[0] = 7.;
      else if(!strcmp((yyvsp[(2) - (3)].c), "Beta_Symmetrical"))
        (yyval.v)[0] = 8.;
      else if(!strcmp((yyvsp[(2) - (3)].c), "Beta_Symmetrical_HWall"))
        (yyval.v)[0] = 9.;
      else{
        yymsg(0, "Unknown transfinite mesh type");
        (yyval.v)[0] = 1.;
      }
      (yyval.v)[1] = (yyvsp[(3) - (3)].d);
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 362:
#line 4322 "Gmsh.y"
    {
      (yyval.i) = -1; // left
    ;}
    break;

  case 363:
#line 4326 "Gmsh.y"
    {
      if(!strcmp((yyvsp[(1) - (1)].c), "Right"))
        (yyval.i) = 1;
      else if(!strcmp((yyvsp[(1) - (1)].c), "Left"))
	(yyval.i) = -1;
      else if(!strcmp((yyvsp[(1) - (1)].c), "AlternateRight"))
	(yyval.i) = 2;
      else if(!strcmp((yyvsp[(1) - (1)].c), "AlternateLeft"))
	(yyval.i) = -2;
      else // "Alternate" -> "Alternate Right"
	(yyval.i) = 2;
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 364:
#line 4342 "Gmsh.y"
    {
     (yyval.l) = List_Create(1, 1, sizeof(double));
   ;}
    break;

  case 365:
#line 4346 "Gmsh.y"
    {
     (yyval.l) = (yyvsp[(2) - (2)].l);
   ;}
    break;

  case 366:
#line 4351 "Gmsh.y"
    {
      (yyval.i) = 45;
    ;}
    break;

  case 367:
#line 4355 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(2) - (2)].d);
    ;}
    break;

  case 368:
#line 4361 "Gmsh.y"
    {
      (yyval.l) = List_Create(1, 1, sizeof(double));
    ;}
    break;

  case 369:
#line 4365 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (2)].l);
    ;}
    break;

  case 370:
#line 4372 "Gmsh.y"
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

  case 371:
#line 4395 "Gmsh.y"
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

  case 372:
#line 4414 "Gmsh.y"
    {
      // transfinite constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      int type = (int)(yyvsp[(6) - (7)].v)[0];
      double coef = (yyvsp[(6) - (7)].v)[1];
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
          for(int sig = -1; sig <= 1; sig += 2){
            GModel::current()->getGEOInternals()->setTransfiniteLine
              (sig * j, npoints, type * gmsh_sign(d), coef);
            GEdge *ge = GModel::current()->getEdgeByTag(sig * j);
            if(ge){
              ge->meshAttributes.method = MESH_TRANSFINITE;
              ge->meshAttributes.nbPointsTransfinite = npoints;
              ge->meshAttributes.typeTransfinite = type * gmsh_sign(d);
              ge->meshAttributes.coeffTransfinite = coef;
            }
          }
        }
        List_Delete((yyvsp[(3) - (7)].l));
      }
    ;}
    break;

  case 373:
#line 4456 "Gmsh.y"
    {
      // transfinite constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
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
          GModel::current()->getGEOInternals()->setTransfiniteSurface(tag, (yyvsp[(5) - (6)].i), corners);
          GFace *gf = GModel::current()->getFaceByTag(tag);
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

  case 374:
#line 4502 "Gmsh.y"
    {
      // transfinite constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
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
          GModel::current()->getGEOInternals()->setTransfiniteVolume(tag, corners);
          GRegion *gr = GModel::current()->getRegionByTag(tag);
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

  case 375:
#line 4543 "Gmsh.y"
    {
      // transfinite constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      if(!(yyvsp[(2) - (3)].l)){
        GModel::current()->getGEOInternals()->setTransfiniteVolumeQuadTri(0);
        for(GModel::riter it = GModel::current()->firstRegion();
            it != GModel::current()->lastRegion(); it++)
          (*it)->meshAttributes.QuadTri = TRANSFINITE_QUADTRI_1;
      }
      else{
        for(int i = 0; i < List_Nbr((yyvsp[(2) - (3)].l)); i++){
          double d;
          List_Read((yyvsp[(2) - (3)].l), i, &d);
          int tag = (int)d;
          GModel::current()->getGEOInternals()->setTransfiniteVolumeQuadTri(tag);
          GRegion *gr = GModel::current()->getRegionByTag(tag);
          if(gr) gr->meshAttributes.QuadTri = TRANSFINITE_QUADTRI_1;
        }
        List_Delete((yyvsp[(2) - (3)].l));
      }
    ;}
    break;

  case 376:
#line 4569 "Gmsh.y"
    {
      int dim = (int)(yyvsp[(2) - (8)].i);
      int tag = (int)(yyvsp[(4) - (8)].d);
      int new_tag = (int)(yyvsp[(6) - (8)].d);
      GModel::current()->changeEntityTag(dim, tag, new_tag);
    ;}
    break;

  case 377:
#line 4576 "Gmsh.y"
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

  case 378:
#line 4587 "Gmsh.y"
    {
      // mesh algorithm constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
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

  case 379:
#line 4605 "Gmsh.y"
    {
      // mesh size from boundary onstraints are stored in GEO internals in
      // addition to GModel, as they can be copied around during GEO operations
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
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

  case 380:
#line 4623 "Gmsh.y"
    {
      // recombine constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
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

  case 381:
#line 4654 "Gmsh.y"
    {
      // recombine constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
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

  case 382:
#line 4681 "Gmsh.y"
    {
      // smoothing constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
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

  case 383:
#line 4709 "Gmsh.y"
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

  case 384:
#line 4741 "Gmsh.y"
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

  case 385:
#line 4769 "Gmsh.y"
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

  case 386:
#line 4795 "Gmsh.y"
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

  case 387:
#line 4821 "Gmsh.y"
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

  case 388:
#line 4847 "Gmsh.y"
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

  case 389:
#line 4873 "Gmsh.y"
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

  case 390:
#line 4894 "Gmsh.y"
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

  case 391:
#line 4906 "Gmsh.y"
    {
      // reverse mesh constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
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

  case 392:
#line 4955 "Gmsh.y"
    {
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      if(GModel::current()->getGEOInternals()->getChanged())
        GModel::current()->getGEOInternals()->synchronize(GModel::current());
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

  case 393:
#line 5010 "Gmsh.y"
    {
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      if(GModel::current()->getGEOInternals()->getChanged())
        GModel::current()->getGEOInternals()->synchronize(GModel::current());
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
        double d;
        List_Read((yyvsp[(3) - (4)].l), i, &d);
        GRegion *gr = GModel::current()->getRegionByTag((int)d);
        if(gr) gr->setOutwardOrientationMeshConstraint();
      }
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 394:
#line 5026 "Gmsh.y"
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

  case 395:
#line 5038 "Gmsh.y"
    {
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(3) - (4)].l), tags);
      GModel::current()->getGEOInternals()->setCompoundMesh((yyvsp[(2) - (4)].i), tags);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 396:
#line 5044 "Gmsh.y"
    {
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(3) - (6)].l), tags);
      tags.push_back(- (int) (yyvsp[(5) - (6)].d));
      GModel::current()->getGEOInternals()->setCompoundMesh((yyvsp[(2) - (6)].i), tags);
      List_Delete((yyvsp[(3) - (6)].l));
    ;}
    break;

  case 397:
#line 5056 "Gmsh.y"
    {
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals())
        GModel::current()->getOCCInternals()->removeAllDuplicates();
      else
        GModel::current()->getGEOInternals()->removeAllDuplicates();
    ;}
    break;

  case 398:
#line 5063 "Gmsh.y"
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

  case 399:
#line 5078 "Gmsh.y"
    {
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(4) - (6)].l), tags);
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals())
        GModel::current()->getOCCInternals()->mergeVertices(tags);
      else
        GModel::current()->getGEOInternals()->mergeVertices(tags);
      List_Delete((yyvsp[(4) - (6)].l));
    ;}
    break;

  case 400:
#line 5087 "Gmsh.y"
    {
#if defined(HAVE_DISCRETECAD)
      if(gmsh_yyfactory == "Discrete" &&
         GModel::current()->getDiscreteCADInternals()) {
        std::vector<std::pair<int, int> > in;
        ListOfShapes2VectorOfPairs((yyvsp[(3) - (8)].l), in);
        std::vector<int> surfaces;
        for(auto &p : in) {
          if(p.first == 2) surfaces.push_back(p.second);
          else yymsg(0, "HealShapes only heals surfaces with the Discrete "
                     "geometry kernel");
        }
        if(!GModel::current()->getDiscreteCADInternals()->heal(surfaces, (yyvsp[(6) - (8)].d)))
          yymsg(0, "Could not heal shapes");
      }
      else
#endif
        yymsg(0, "HealShapes with a tolerance only available with Discrete "
              "geometry kernel");
      List_Delete((yyvsp[(3) - (8)].l));
    ;}
    break;

  case 401:
#line 5109 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > in, out;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (5)].l), in);
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()) {
        GModel::current()->getOCCInternals()->healShapes
          (in, out, CTX::instance()->geom.tolerance,
           CTX::instance()->geom.occFixDegenerated,
           CTX::instance()->geom.occFixSmallEdges,
           CTX::instance()->geom.occFixSmallFaces,
           CTX::instance()->geom.occSewFaces,
           CTX::instance()->geom.occMakeSolids);
      }
#if defined(HAVE_DISCRETECAD)
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()) {
        std::vector<int> surfaces;
        for(auto &p : in) {
          if(p.first == 2) surfaces.push_back(p.second);
          else yymsg(0, "HealShapes only heals surfaces with the Discrete "
                     "geometry kernel");
        }
        if(!GModel::current()->getDiscreteCADInternals()->heal(surfaces, -1.))
          yymsg(0, "Could not heal shapes");
      }
#endif
      else {
        yymsg(0, "HealShapes only available with OpenCASCADE and Discrete "
              "geometry kernels");
      }
      List_Delete((yyvsp[(3) - (5)].l));
    ;}
    break;

  case 402:
#line 5141 "Gmsh.y"
    {
      DiscreteRecognize((yyvsp[(3) - (5)].l), -1.);
      List_Delete((yyvsp[(3) - (5)].l));
    ;}
    break;

  case 403:
#line 5146 "Gmsh.y"
    {
      DiscreteRecognize((yyvsp[(3) - (8)].l), (yyvsp[(6) - (8)].d));
      List_Delete((yyvsp[(3) - (8)].l));
    ;}
    break;

  case 404:
#line 5151 "Gmsh.y"
    {
      DiscreteFilter((yyvsp[(3) - (8)].l), (yyvsp[(6) - (8)].c), nullptr);
      List_Delete((yyvsp[(3) - (8)].l));
      Free((yyvsp[(6) - (8)].c));
    ;}
    break;

  case 405:
#line 5158 "Gmsh.y"
    {
      DiscreteFilter((yyvsp[(3) - (10)].l), (yyvsp[(6) - (10)].c), (yyvsp[(8) - (10)].l));
      List_Delete((yyvsp[(3) - (10)].l));
      Free((yyvsp[(6) - (10)].c));
      List_Delete((yyvsp[(8) - (10)].l));
    ;}
    break;

  case 406:
#line 5165 "Gmsh.y"
    {
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals()) {
        std::vector<std::pair<int, int> > in, out;
        GModel::current()->getOCCInternals()->healShapes
          (in, out, CTX::instance()->geom.tolerance,
           CTX::instance()->geom.occFixDegenerated,
           CTX::instance()->geom.occFixSmallEdges,
           CTX::instance()->geom.occFixSmallFaces,
           CTX::instance()->geom.occSewFaces,
           CTX::instance()->geom.occMakeSolids);
      }
#if defined(HAVE_DISCRETECAD)
      else if(gmsh_yyfactory == "Discrete" &&
              GModel::current()->getDiscreteCADInternals()) {
        if(!GModel::current()->getDiscreteCADInternals()->heal
           (std::vector<int>(), -1.))
          yymsg(0, "Could not heal shapes");
      }
#endif
      else {
        yymsg(0, "HealShapes only available with OpenCASCADE geometry kernel");
      }
    ;}
    break;

  case 407:
#line 5193 "Gmsh.y"
    { (yyval.c) = (char*)"Homology"; ;}
    break;

  case 408:
#line 5194 "Gmsh.y"
    { (yyval.c) = (char*)"Cohomology"; ;}
    break;

  case 409:
#line 5195 "Gmsh.y"
    { (yyval.c) = (char*)"Betti"; ;}
    break;

  case 410:
#line 5200 "Gmsh.y"
    {
      std::vector<int> domain, subdomain, dim;
      for(int i = 0; i < 4; i++) dim.push_back(i);
      GModel::current()->addHomologyRequest((yyvsp[(1) - (2)].c), domain, subdomain, dim);
    ;}
    break;

  case 411:
#line 5206 "Gmsh.y"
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

  case 412:
#line 5218 "Gmsh.y"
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

  case 413:
#line 5236 "Gmsh.y"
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

  case 414:
#line 5263 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (1)].d);           ;}
    break;

  case 415:
#line 5264 "Gmsh.y"
    { (yyval.d) = (yyvsp[(2) - (3)].d);           ;}
    break;

  case 416:
#line 5265 "Gmsh.y"
    { (yyval.d) = -(yyvsp[(2) - (2)].d);          ;}
    break;

  case 417:
#line 5266 "Gmsh.y"
    { (yyval.d) = (yyvsp[(2) - (2)].d);           ;}
    break;

  case 418:
#line 5267 "Gmsh.y"
    { (yyval.d) = !(yyvsp[(2) - (2)].d);          ;}
    break;

  case 419:
#line 5268 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) - (yyvsp[(3) - (3)].d);      ;}
    break;

  case 420:
#line 5269 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) + (yyvsp[(3) - (3)].d);      ;}
    break;

  case 421:
#line 5270 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) * (yyvsp[(3) - (3)].d);      ;}
    break;

  case 422:
#line 5272 "Gmsh.y"
    {
      if(!(yyvsp[(3) - (3)].d))
	yymsg(0, "Division by zero in '%g / %g'", (yyvsp[(1) - (3)].d), (yyvsp[(3) - (3)].d));
      else
	(yyval.d) = (yyvsp[(1) - (3)].d) / (yyvsp[(3) - (3)].d);
    ;}
    break;

  case 423:
#line 5278 "Gmsh.y"
    { (yyval.d) = (int)(yyvsp[(1) - (3)].d) | (int)(yyvsp[(3) - (3)].d); ;}
    break;

  case 424:
#line 5279 "Gmsh.y"
    { (yyval.d) = (int)(yyvsp[(1) - (3)].d) & (int)(yyvsp[(3) - (3)].d); ;}
    break;

  case 425:
#line 5280 "Gmsh.y"
    { (yyval.d) = (int)(yyvsp[(1) - (3)].d) % (int)(yyvsp[(3) - (3)].d); ;}
    break;

  case 426:
#line 5281 "Gmsh.y"
    { (yyval.d) = pow((yyvsp[(1) - (3)].d), (yyvsp[(3) - (3)].d));  ;}
    break;

  case 427:
#line 5282 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) < (yyvsp[(3) - (3)].d);      ;}
    break;

  case 428:
#line 5283 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) > (yyvsp[(3) - (3)].d);      ;}
    break;

  case 429:
#line 5284 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) <= (yyvsp[(3) - (3)].d);     ;}
    break;

  case 430:
#line 5285 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) >= (yyvsp[(3) - (3)].d);     ;}
    break;

  case 431:
#line 5286 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) == (yyvsp[(3) - (3)].d);     ;}
    break;

  case 432:
#line 5287 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) != (yyvsp[(3) - (3)].d);     ;}
    break;

  case 433:
#line 5288 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) && (yyvsp[(3) - (3)].d);     ;}
    break;

  case 434:
#line 5289 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) || (yyvsp[(3) - (3)].d);     ;}
    break;

  case 435:
#line 5290 "Gmsh.y"
    { (yyval.d) = ((int)(yyvsp[(1) - (3)].d) >> (int)(yyvsp[(3) - (3)].d)); ;}
    break;

  case 436:
#line 5291 "Gmsh.y"
    { (yyval.d) = ((int)(yyvsp[(1) - (3)].d) << (int)(yyvsp[(3) - (3)].d)); ;}
    break;

  case 437:
#line 5292 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (5)].d) ? (yyvsp[(3) - (5)].d) : (yyvsp[(5) - (5)].d); ;}
    break;

  case 438:
#line 5293 "Gmsh.y"
    { (yyval.d) = ((yyvsp[(3) - (4)].d) < 0) ? 0 : 1; ;}
    break;

  case 439:
#line 5294 "Gmsh.y"
    { (yyval.d) = exp((yyvsp[(3) - (4)].d));      ;}
    break;

  case 440:
#line 5295 "Gmsh.y"
    { (yyval.d) = log((yyvsp[(3) - (4)].d));      ;}
    break;

  case 441:
#line 5296 "Gmsh.y"
    { (yyval.d) = log10((yyvsp[(3) - (4)].d));    ;}
    break;

  case 442:
#line 5297 "Gmsh.y"
    { (yyval.d) = sqrt((yyvsp[(3) - (4)].d));     ;}
    break;

  case 443:
#line 5298 "Gmsh.y"
    { (yyval.d) = sin((yyvsp[(3) - (4)].d));      ;}
    break;

  case 444:
#line 5299 "Gmsh.y"
    { (yyval.d) = asin((yyvsp[(3) - (4)].d));     ;}
    break;

  case 445:
#line 5300 "Gmsh.y"
    { (yyval.d) = cos((yyvsp[(3) - (4)].d));      ;}
    break;

  case 446:
#line 5301 "Gmsh.y"
    { (yyval.d) = acos((yyvsp[(3) - (4)].d));     ;}
    break;

  case 447:
#line 5302 "Gmsh.y"
    { (yyval.d) = tan((yyvsp[(3) - (4)].d));      ;}
    break;

  case 448:
#line 5303 "Gmsh.y"
    { (yyval.d) = atan((yyvsp[(3) - (4)].d));     ;}
    break;

  case 449:
#line 5304 "Gmsh.y"
    { (yyval.d) = atan2((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d));;}
    break;

  case 450:
#line 5305 "Gmsh.y"
    { (yyval.d) = sinh((yyvsp[(3) - (4)].d));     ;}
    break;

  case 451:
#line 5306 "Gmsh.y"
    { (yyval.d) = cosh((yyvsp[(3) - (4)].d));     ;}
    break;

  case 452:
#line 5307 "Gmsh.y"
    { (yyval.d) = tanh((yyvsp[(3) - (4)].d));     ;}
    break;

  case 453:
#line 5308 "Gmsh.y"
    { (yyval.d) = fabs((yyvsp[(3) - (4)].d));     ;}
    break;

  case 454:
#line 5309 "Gmsh.y"
    { (yyval.d) = std::abs((yyvsp[(3) - (4)].d)); ;}
    break;

  case 455:
#line 5310 "Gmsh.y"
    { (yyval.d) = floor((yyvsp[(3) - (4)].d));    ;}
    break;

  case 456:
#line 5311 "Gmsh.y"
    { (yyval.d) = ceil((yyvsp[(3) - (4)].d));     ;}
    break;

  case 457:
#line 5312 "Gmsh.y"
    { (yyval.d) = floor((yyvsp[(3) - (4)].d) + 0.5); ;}
    break;

  case 458:
#line 5313 "Gmsh.y"
    { (yyval.d) = fmod((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 459:
#line 5314 "Gmsh.y"
    { (yyval.d) = fmod((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 460:
#line 5315 "Gmsh.y"
    { (yyval.d) = sqrt((yyvsp[(3) - (6)].d) * (yyvsp[(3) - (6)].d) + (yyvsp[(5) - (6)].d) * (yyvsp[(5) - (6)].d)); ;}
    break;

  case 461:
#line 5316 "Gmsh.y"
    { (yyval.d) = (yyvsp[(3) - (4)].d) * (double)rand() / (double)RAND_MAX; ;}
    break;

  case 462:
#line 5317 "Gmsh.y"
    { (yyval.d) = std::max((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 463:
#line 5318 "Gmsh.y"
    { (yyval.d) = std::min((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 464:
#line 5327 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (1)].d); ;}
    break;

  case 465:
#line 5328 "Gmsh.y"
    { (yyval.d) = 3.141592653589793; ;}
    break;

  case 466:
#line 5329 "Gmsh.y"
    { (yyval.d) = (double)ImbricatedTest; ;}
    break;

  case 467:
#line 5330 "Gmsh.y"
    { (yyval.d) = Msg::GetCommRank(); ;}
    break;

  case 468:
#line 5331 "Gmsh.y"
    { (yyval.d) = Msg::GetCommSize(); ;}
    break;

  case 469:
#line 5332 "Gmsh.y"
    { (yyval.d) = GetGmshMajorVersion(); ;}
    break;

  case 470:
#line 5333 "Gmsh.y"
    { (yyval.d) = GetGmshMinorVersion(); ;}
    break;

  case 471:
#line 5334 "Gmsh.y"
    { (yyval.d) = GetGmshPatchVersion(); ;}
    break;

  case 472:
#line 5335 "Gmsh.y"
    { (yyval.d) = Cpu(); ;}
    break;

  case 473:
#line 5336 "Gmsh.y"
    { (yyval.d) = GetMemoryUsage()/1024./1024.; ;}
    break;

  case 474:
#line 5337 "Gmsh.y"
    { (yyval.d) = TotalRam(); ;}
    break;

  case 475:
#line 5342 "Gmsh.y"
    { init_options(); ;}
    break;

  case 476:
#line 5344 "Gmsh.y"
    {
      std::vector<double> val(1, (yyvsp[(3) - (6)].d));
      Msg::ExchangeOnelabParameter("", val, floatOptions, charOptions);
      (yyval.d) = val[0];
    ;}
    break;

  case 477:
#line 5350 "Gmsh.y"
    {
      (yyval.d) = (yyvsp[(1) - (1)].d);
    ;}
    break;

  case 478:
#line 5354 "Gmsh.y"
    {
      (yyval.d) = Msg::GetOnelabNumber((yyvsp[(3) - (4)].c));
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 479:
#line 5359 "Gmsh.y"
    {
      (yyval.d) = Msg::GetOnelabNumber((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].d));
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 480:
#line 5364 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(1) - (1)].c2).char1, (yyvsp[(1) - (1)].c2).char2);
    ;}
    break;

  case 481:
#line 5369 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float(nullptr, (yyvsp[(1) - (4)].c), 2, (int)(yyvsp[(3) - (4)].d));
    ;}
    break;

  case 482:
#line 5374 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float(nullptr, (yyvsp[(1) - (4)].c), 2, (int)(yyvsp[(3) - (4)].d));
    ;}
    break;

  case 483:
#line 5378 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(3) - (4)].c2).char1, (yyvsp[(3) - (4)].c2).char2, 1, 0, 0., 1);
    ;}
    break;

  case 484:
#line 5382 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(3) - (6)].c2).char1, (yyvsp[(3) - (6)].c2).char2, (yyvsp[(5) - (6)].c), 0, 0., 1);
    ;}
    break;

  case 485:
#line 5386 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(3) - (5)].c2).char1, (yyvsp[(3) - (5)].c2).char2, 1, 0, (yyvsp[(4) - (5)].d), 2);
    ;}
    break;

  case 486:
#line 5390 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(3) - (7)].c2).char1, (yyvsp[(3) - (7)].c2).char2, (yyvsp[(5) - (7)].c), 0, (yyvsp[(6) - (7)].d), 2);
    ;}
    break;

  case 487:
#line 5394 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(3) - (8)].c2).char1, (yyvsp[(3) - (8)].c2).char2, 2, (int)(yyvsp[(5) - (8)].d), (yyvsp[(7) - (8)].d), 2);
    ;}
    break;

  case 488:
#line 5398 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(3) - (10)].c2).char1, (yyvsp[(3) - (10)].c2).char2, (yyvsp[(5) - (10)].c), (int)(yyvsp[(7) - (10)].d), (yyvsp[(9) - (10)].d), 2);
    ;}
    break;

  case 489:
#line 5402 "Gmsh.y"
    {
      std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(3) - (4)].c));
      (yyval.d) = !StatFile(tmp);
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 490:
#line 5408 "Gmsh.y"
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

  case 491:
#line 5423 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float_getDim((yyvsp[(2) - (6)].c2).char1, (yyvsp[(2) - (6)].c2).char2, (yyvsp[(4) - (6)].c));
    ;}
    break;

  case 492:
#line 5427 "Gmsh.y"
    {
      std::string struct_namespace((yyvsp[(3) - (4)].c));
      (yyval.d) = (double)gmsh_yynamespaces[struct_namespace].size();
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 493:
#line 5433 "Gmsh.y"
    {
      std::string struct_namespace(std::string(""));
      (yyval.d) = (double)gmsh_yynamespaces[struct_namespace].size();
    ;}
    break;

  case 494:
#line 5438 "Gmsh.y"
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

  case 495:
#line 5457 "Gmsh.y"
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

  case 496:
#line 5477 "Gmsh.y"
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

  case 497:
#line 5498 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float(nullptr, (yyvsp[(1) - (3)].c), (yyvsp[(3) - (3)].c));
    ;}
    break;

  case 498:
#line 5502 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c), (yyvsp[(5) - (5)].c));
    ;}
    break;

  case 499:
#line 5506 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float(nullptr, (yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].c), (int)(yyvsp[(5) - (6)].d));
    ;}
    break;

  case 500:
#line 5510 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(1) - (8)].c), (yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].c), (int)(yyvsp[(7) - (8)].d));
    ;}
    break;

  case 501:
#line 5514 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float(nullptr, (yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].c), (int)(yyvsp[(5) - (6)].d));
    ;}
    break;

  case 502:
#line 5518 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(1) - (8)].c), (yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].c), (int)(yyvsp[(7) - (8)].d));
    ;}
    break;

  case 503:
#line 5522 "Gmsh.y"
    {
      NumberOption(GMSH_GET, (yyvsp[(1) - (6)].c), (int)(yyvsp[(3) - (6)].d), (yyvsp[(6) - (6)].c), (yyval.d));
      Free((yyvsp[(1) - (6)].c)); Free((yyvsp[(6) - (6)].c));
    ;}
    break;

  case 504:
#line 5527 "Gmsh.y"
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

  case 505:
#line 5537 "Gmsh.y"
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

  case 506:
#line 5547 "Gmsh.y"
    {
      (yyval.d) = Msg::GetValue((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].d));
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 507:
#line 5552 "Gmsh.y"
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

  case 508:
#line 5563 "Gmsh.y"
    {
      std::string s((yyvsp[(3) - (6)].c)), substr((yyvsp[(5) - (6)].c));
      if(s.find(substr) != std::string::npos)
        (yyval.d) = 1.;
      else
        (yyval.d) = 0.;
      Free((yyvsp[(3) - (6)].c)); Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 509:
#line 5572 "Gmsh.y"
    {
      (yyval.d) = strlen((yyvsp[(3) - (4)].c));
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 510:
#line 5577 "Gmsh.y"
    {
      (yyval.d) = strcmp((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].c));
      Free((yyvsp[(3) - (6)].c)); Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 511:
#line 5582 "Gmsh.y"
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

  case 512:
#line 5609 "Gmsh.y"
    { (yyval.d) = 0.; ;}
    break;

  case 513:
#line 5611 "Gmsh.y"
    { (yyval.d) = (yyvsp[(2) - (2)].d);;}
    break;

  case 514:
#line 5616 "Gmsh.y"
    { (yyval.c) = nullptr; ;}
    break;

  case 515:
#line 5618 "Gmsh.y"
    { (yyval.c) = (yyvsp[(2) - (2)].c);;}
    break;

  case 516:
#line 5623 "Gmsh.y"
    {
      std::string struct_namespace((yyvsp[(2) - (3)].c2).char1? (yyvsp[(2) - (3)].c2).char1 : std::string("")),
        struct_name((yyvsp[(2) - (3)].c2).char2);
      init_options
        (gmsh_yynamespaces.getMember_ValMax(struct_namespace, struct_name));
    ;}
    break;

  case 517:
#line 5630 "Gmsh.y"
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

  case 518:
#line 5646 "Gmsh.y"
    { (yyval.c2).char1 = nullptr; (yyval.c2).char2 = (yyvsp[(1) - (1)].c); ;}
    break;

  case 519:
#line 5648 "Gmsh.y"
    { (yyval.c2).char1 = (yyvsp[(1) - (3)].c); (yyval.c2).char2 = (yyvsp[(3) - (3)].c); ;}
    break;

  case 520:
#line 5653 "Gmsh.y"
    { (yyval.i) = 99; ;}
    break;

  case 521:
#line 5655 "Gmsh.y"
    { (yyval.i) = (int)(yyvsp[(2) - (2)].d); ;}
    break;

  case 522:
#line 5660 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 523:
#line 5662 "Gmsh.y"
    { (yyval.i) = (yyvsp[(2) - (3)].i); ;}
    break;

  case 524:
#line 5667 "Gmsh.y"
    {
      memcpy((yyval.v), (yyvsp[(1) - (1)].v), 5 * sizeof(double));
    ;}
    break;

  case 525:
#line 5671 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = -(yyvsp[(2) - (2)].v)[i];
    ;}
    break;

  case 526:
#line 5675 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = (yyvsp[(2) - (2)].v)[i];
    ;}
    break;

  case 527:
#line 5679 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = (yyvsp[(1) - (3)].v)[i] - (yyvsp[(3) - (3)].v)[i];
    ;}
    break;

  case 528:
#line 5683 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = (yyvsp[(1) - (3)].v)[i] + (yyvsp[(3) - (3)].v)[i];
    ;}
    break;

  case 529:
#line 5690 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (11)].d);  (yyval.v)[1] = (yyvsp[(4) - (11)].d);  (yyval.v)[2] = (yyvsp[(6) - (11)].d);  (yyval.v)[3] = (yyvsp[(8) - (11)].d); (yyval.v)[4] = (yyvsp[(10) - (11)].d);
    ;}
    break;

  case 530:
#line 5694 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (9)].d);  (yyval.v)[1] = (yyvsp[(4) - (9)].d);  (yyval.v)[2] = (yyvsp[(6) - (9)].d);  (yyval.v)[3] = (yyvsp[(8) - (9)].d); (yyval.v)[4] = 1.0;
    ;}
    break;

  case 531:
#line 5698 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (7)].d);  (yyval.v)[1] = (yyvsp[(4) - (7)].d);  (yyval.v)[2] = (yyvsp[(6) - (7)].d);  (yyval.v)[3] = 0.0; (yyval.v)[4] = 1.0;
    ;}
    break;

  case 532:
#line 5702 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (7)].d);  (yyval.v)[1] = (yyvsp[(4) - (7)].d);  (yyval.v)[2] = (yyvsp[(6) - (7)].d);  (yyval.v)[3] = 0.0; (yyval.v)[4] = 1.0;
    ;}
    break;

  case 533:
#line 5709 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(List_T*));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].l)));
    ;}
    break;

  case 534:
#line 5714 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].l)));
    ;}
    break;

  case 535:
#line 5721 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].d)));
    ;}
    break;

  case 536:
#line 5726 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(1) - (1)].l);
    ;}
    break;

  case 537:
#line 5730 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
    ;}
    break;

  case 538:
#line 5734 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (3)].l);
    ;}
    break;

  case 539:
#line 5738 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) = - (*pd);
      }
    ;}
    break;

  case 540:
#line 5746 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(4) - (5)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) *= (yyvsp[(1) - (5)].d);
      }
    ;}
    break;

  case 541:
#line 5757 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
    ;}
    break;

  case 542:
#line 5761 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (3)].l);
    ;}
    break;

  case 543:
#line 5765 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) = - (*pd);
      }
    ;}
    break;

  case 544:
#line 5776 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(1) - (1)].l);
    ;}
    break;

  case 545:
#line 5780 "Gmsh.y"
    {
      (yyval.l) = 0;
    ;}
    break;

  case 546:
#line 5784 "Gmsh.y"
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

  case 547:
#line 5798 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (2)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) = - (*pd);
      }
    ;}
    break;

  case 548:
#line 5806 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (3)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) *= (yyvsp[(1) - (3)].d);
      }
    ;}
    break;

  case 549:
#line 5814 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      for(double d = (yyvsp[(1) - (3)].d); ((yyvsp[(1) - (3)].d) < (yyvsp[(3) - (3)].d)) ? (d <= (yyvsp[(3) - (3)].d)) : (d >= (yyvsp[(3) - (3)].d));
          ((yyvsp[(1) - (3)].d) < (yyvsp[(3) - (3)].d)) ? (d += 1.) : (d -= 1.))
	List_Add((yyval.l), &d);
    ;}
    break;

  case 550:
#line 5821 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      if(!(yyvsp[(5) - (5)].d)){  //|| ($1 < $3 && $5 < 0) || ($1 > $3 && $5 > 0)
        yymsg(0, "Wrong increment in '%g:%g:%g'", (yyvsp[(1) - (5)].d), (yyvsp[(3) - (5)].d), (yyvsp[(5) - (5)].d));
      }
      else
	for(double d = (yyvsp[(1) - (5)].d); ((yyvsp[(5) - (5)].d) > 0) ? (d <= (yyvsp[(3) - (5)].d)) : (d >= (yyvsp[(3) - (5)].d)); d += (yyvsp[(5) - (5)].d))
	  List_Add((yyval.l), &d);
   ;}
    break;

  case 551:
#line 5831 "Gmsh.y"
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

  case 552:
#line 5854 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags(0, (yyval.l));
    ;}
    break;

  case 553:
#line 5859 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags(0, (yyval.l));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 554:
#line 5865 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags((yyvsp[(1) - (4)].i), (yyval.l));
    ;}
    break;

  case 555:
#line 5870 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags((yyvsp[(1) - (2)].i), (yyval.l));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 556:
#line 5876 "Gmsh.y"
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

  case 557:
#line 5887 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getElementaryTagsForPhysicalNames((yyvsp[(2) - (5)].i), (yyvsp[(4) - (5)].l), (yyval.l));
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 558:
#line 5893 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getParentTags((yyvsp[(2) - (3)].i), (yyvsp[(3) - (3)].l), (yyval.l));
      List_Delete((yyvsp[(3) - (3)].l));
    ;}
    break;

  case 559:
#line 5899 "Gmsh.y"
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

  case 560:
#line 5913 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getBoundingBox((yyvsp[(2) - (5)].i), (yyvsp[(4) - (5)].l), (yyval.l));
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 561:
#line 5919 "Gmsh.y"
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

  case 562:
#line 5931 "Gmsh.y"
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

  case 563:
#line 5945 "Gmsh.y"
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

  case 564:
#line 5958 "Gmsh.y"
    {
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      if(GModel::current()->getGEOInternals()->getChanged())
        GModel::current()->getGEOInternals()->synchronize(GModel::current());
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

  case 565:
#line 5989 "Gmsh.y"
    {
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      if(GModel::current()->getGEOInternals()->getChanged())
        GModel::current()->getGEOInternals()->synchronize(GModel::current());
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

  case 566:
#line 6013 "Gmsh.y"
    {
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      if(GModel::current()->getGEOInternals()->getChanged())
        GModel::current()->getGEOInternals()->synchronize(GModel::current());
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

  case 567:
#line 6034 "Gmsh.y"
    {
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      if(GModel::current()->getGEOInternals()->getChanged())
        GModel::current()->getGEOInternals()->synchronize(GModel::current());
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

  case 568:
#line 6054 "Gmsh.y"
    {
      if(GModel::current()->getOCCInternals() &&
         GModel::current()->getOCCInternals()->getChanged())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      if(GModel::current()->getGEOInternals()->getChanged())
        GModel::current()->getGEOInternals()->synchronize(GModel::current());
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

  case 569:
#line 6075 "Gmsh.y"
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

  case 570:
#line 6092 "Gmsh.y"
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

  case 571:
#line 6102 "Gmsh.y"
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

  case 572:
#line 6112 "Gmsh.y"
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

  case 573:
#line 6122 "Gmsh.y"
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

  case 574:
#line 6134 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfFloat(nullptr, (yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c));
    ;}
    break;

  case 575:
#line 6138 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfFloat((yyvsp[(1) - (7)].c), (yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].c));
    ;}
    break;

  case 576:
#line 6143 "Gmsh.y"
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

  case 577:
#line 6155 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
    ;}
    break;

  case 578:
#line 6159 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
    ;}
    break;

  case 579:
#line 6163 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(4) - (6)].l);
    ;}
    break;

  case 580:
#line 6167 "Gmsh.y"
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

  case 581:
#line 6185 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(double));
      for(int i = 0; i < (int)(yyvsp[(7) - (8)].d); i++) {
	double d = (yyvsp[(3) - (8)].d) + ((yyvsp[(5) - (8)].d)-(yyvsp[(3) - (8)].d))*(double)i/((yyvsp[(7) - (8)].d)-1);
	List_Add((yyval.l), &d);
      }
    ;}
    break;

  case 582:
#line 6193 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(double));
      for(int i = 0; i < (int)(yyvsp[(7) - (8)].d); i++) {
	double d = pow(10,(yyvsp[(3) - (8)].d) + ((yyvsp[(5) - (8)].d)-(yyvsp[(3) - (8)].d))*(double)i/((yyvsp[(7) - (8)].d)-1));
	List_Add((yyval.l), &d);
      }
    ;}
    break;

  case 583:
#line 6201 "Gmsh.y"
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

  case 584:
#line 6230 "Gmsh.y"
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

  case 585:
#line 6240 "Gmsh.y"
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

  case 586:
#line 6256 "Gmsh.y"
    {
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
        double *d = (double*)List_Pointer((yyvsp[(3) - (4)].l), i);
        *d = std::abs(*d);
      }
      (yyval.l) = (yyvsp[(3) - (4)].l);
    ;}
    break;

  case 587:
#line 6267 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].d)));
    ;}
    break;

  case 588:
#line 6272 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(1) - (1)].l);
    ;}
    break;

  case 589:
#line 6276 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].d)));
    ;}
    break;

  case 590:
#line 6280 "Gmsh.y"
    {
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (3)].l)); i++){
	double d;
	List_Read((yyvsp[(3) - (3)].l), i, &d);
	List_Add((yyval.l), &d);
      }
      List_Delete((yyvsp[(3) - (3)].l));
    ;}
    break;

  case 591:
#line 6292 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(char*));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].c)));
    ;}
    break;

  case 592:
#line 6297 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].c)));
    ;}
    break;

  case 593:
#line 6304 "Gmsh.y"
    {
      (yyval.u) = CTX::instance()->packColor((int)(yyvsp[(2) - (9)].d), (int)(yyvsp[(4) - (9)].d), (int)(yyvsp[(6) - (9)].d), (int)(yyvsp[(8) - (9)].d));
    ;}
    break;

  case 594:
#line 6308 "Gmsh.y"
    {
      (yyval.u) = CTX::instance()->packColor((int)(yyvsp[(2) - (7)].d), (int)(yyvsp[(4) - (7)].d), (int)(yyvsp[(6) - (7)].d), 255);
    ;}
    break;

  case 595:
#line 6320 "Gmsh.y"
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

  case 596:
#line 6337 "Gmsh.y"
    {
      unsigned int val = 0;
      ColorOption(GMSH_GET, (yyvsp[(1) - (5)].c), 0, (yyvsp[(5) - (5)].c), val);
      (yyval.u) = val;
      Free((yyvsp[(1) - (5)].c)); Free((yyvsp[(5) - (5)].c));
    ;}
    break;

  case 597:
#line 6347 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (3)].l);
    ;}
    break;

  case 598:
#line 6351 "Gmsh.y"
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

  case 599:
#line 6366 "Gmsh.y"
    {
      (yyval.l) = List_Create(256, 10, sizeof(unsigned int));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].u)));
    ;}
    break;

  case 600:
#line 6371 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].u)));
    ;}
    break;

  case 601:
#line 6378 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(1) - (1)].c);
    ;}
    break;

  case 602:
#line 6382 "Gmsh.y"
    {
      // No need to extend to Struct_FullName (a Tag is not a String)
      (yyval.c) = treat_Struct_FullName_String(nullptr, (yyvsp[(1) - (1)].c));
    ;}
    break;

  case 603:
#line 6387 "Gmsh.y"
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

  case 604:
#line 6401 "Gmsh.y"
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

  case 605:
#line 6415 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String(nullptr, (yyvsp[(1) - (3)].c), (yyvsp[(3) - (3)].c));
    ;}
    break;

  case 606:
#line 6419 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String((yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c), (yyvsp[(5) - (5)].c));
    ;}
    break;

  case 607:
#line 6423 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String(nullptr, (yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].c), (int)(yyvsp[(5) - (6)].d));
    ;}
    break;

  case 608:
#line 6427 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String((yyvsp[(1) - (8)].c), (yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].c), (int)(yyvsp[(7) - (8)].d));
    ;}
    break;

  case 609:
#line 6431 "Gmsh.y"
    {
      std::string out;
      StringOption(GMSH_GET, (yyvsp[(1) - (6)].c), (int)(yyvsp[(3) - (6)].d), (yyvsp[(6) - (6)].c), out);
      (yyval.c) = (char*)Malloc((out.size() + 1) * sizeof(char));
      strcpy((yyval.c), out.c_str());
      Free((yyvsp[(1) - (6)].c)); Free((yyvsp[(6) - (6)].c));
    ;}
    break;

  case 610:
#line 6439 "Gmsh.y"
    {
      std::string name = GModel::current()->getElementaryName((yyvsp[(1) - (4)].i), (int)(yyvsp[(3) - (4)].d));
      (yyval.c) = (char*)Malloc((name.size() + 1) * sizeof(char));
      strcpy((yyval.c), name.c_str());
    ;}
    break;

  case 611:
#line 6445 "Gmsh.y"
    {
      std::string name = GModel::current()->getPhysicalName((yyvsp[(2) - (5)].i), (int)(yyvsp[(4) - (5)].d));
      (yyval.c) = (char*)Malloc((name.size() + 1) * sizeof(char));
      strcpy((yyval.c), name.c_str());
    ;}
    break;

  case 612:
#line 6454 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(1) - (1)].c);
    ;}
    break;

  case 613:
#line 6458 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 614:
#line 6462 "Gmsh.y"
    {
      (yyval.c) = (char *)Malloc(32 * sizeof(char));
      time_t now;
      time(&now);
      strcpy((yyval.c), ctime(&now));
      (yyval.c)[strlen((yyval.c)) - 1] = '\0';
    ;}
    break;

  case 615:
#line 6470 "Gmsh.y"
    {
      std::string exe = Msg::GetExecutableName();
      (yyval.c) = (char *)Malloc(exe.size() + 1);
      strcpy((yyval.c), exe.c_str());
    ;}
    break;

  case 616:
#line 6476 "Gmsh.y"
    {
      std::string action = Msg::GetOnelabAction();
      (yyval.c) = (char *)Malloc(action.size() + 1);
      strcpy((yyval.c), action.c_str());
    ;}
    break;

  case 617:
#line 6482 "Gmsh.y"
    {
      (yyval.c) = strsave((char*)"Gmsh");
    ;}
    break;

  case 618:
#line 6486 "Gmsh.y"
    {
      std::string env = GetEnvironmentVar((yyvsp[(3) - (4)].c));
      (yyval.c) = (char *)Malloc((env.size() + 1) * sizeof(char));
      strcpy((yyval.c), env.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 619:
#line 6493 "Gmsh.y"
    {
      std::string s = Msg::GetString((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].c));
      (yyval.c) = (char *)Malloc((s.size() + 1) * sizeof(char));
      strcpy((yyval.c), s.c_str());
      Free((yyvsp[(3) - (6)].c));
      Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 620:
#line 6501 "Gmsh.y"
    {
      std::string s = Msg::GetOnelabString((yyvsp[(3) - (4)].c));
      (yyval.c) = (char *)Malloc((s.size() + 1) * sizeof(char));
      strcpy((yyval.c), s.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 621:
#line 6508 "Gmsh.y"
    {
      std::string s = Msg::GetOnelabString((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].c));
      (yyval.c) = (char *)Malloc((s.size() + 1) * sizeof(char));
      strcpy((yyval.c), s.c_str());
      Free((yyvsp[(3) - (6)].c));
      Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 622:
#line 6517 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_String(nullptr, (yyvsp[(3) - (5)].c2).char2, 1, 0, (yyvsp[(4) - (5)].c), 2);
    ;}
    break;

  case 623:
#line 6521 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String((yyvsp[(3) - (7)].c2).char1, (yyvsp[(3) - (7)].c2).char2, (yyvsp[(5) - (7)].c), 0, (yyvsp[(6) - (7)].c), 2);
    ;}
    break;

  case 624:
#line 6525 "Gmsh.y"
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

  case 625:
#line 6540 "Gmsh.y"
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

  case 626:
#line 6554 "Gmsh.y"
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

  case 627:
#line 6568 "Gmsh.y"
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

  case 628:
#line 6580 "Gmsh.y"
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

  case 629:
#line 6596 "Gmsh.y"
    {
      int i = 0;
      while ((yyvsp[(3) - (4)].c)[i]) {
        (yyvsp[(3) - (4)].c)[i] = toupper((yyvsp[(3) - (4)].c)[i]);
        i++;
      }
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 630:
#line 6605 "Gmsh.y"
    {
      int i = 0;
      while ((yyvsp[(3) - (4)].c)[i]) {
        (yyvsp[(3) - (4)].c)[i] = tolower((yyvsp[(3) - (4)].c)[i]);
        i++;
      }
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 631:
#line 6614 "Gmsh.y"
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

  case 632:
#line 6624 "Gmsh.y"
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

  case 633:
#line 6635 "Gmsh.y"
    {
      std::string in = (yyvsp[(3) - (8)].c);
      std::string out = in.substr((int)(yyvsp[(5) - (8)].d), (int)(yyvsp[(7) - (8)].d));
      (yyval.c) = (char *)Malloc((out.size() + 1) * sizeof(char));
      strcpy((yyval.c), out.c_str());
      Free((yyvsp[(3) - (8)].c));
    ;}
    break;

  case 634:
#line 6643 "Gmsh.y"
    {
      std::string in = (yyvsp[(3) - (6)].c);
      std::string out = in.substr((int)(yyvsp[(5) - (6)].d), std::string::npos);
      (yyval.c) = (char *)Malloc((out.size() + 1) * sizeof(char));
      strcpy((yyval.c), out.c_str());
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 635:
#line 6651 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 636:
#line 6655 "Gmsh.y"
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

  case 637:
#line 6673 "Gmsh.y"
    {
      std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(3) - (4)].c));
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 638:
#line 6680 "Gmsh.y"
    {
      std::string tmp = SplitFileName(GetAbsolutePath(gmsh_yyname))[0];
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
    ;}
    break;

  case 639:
#line 6686 "Gmsh.y"
    {
      std::string tmp = GetFileNameWithoutPath(gmsh_yyname);
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
    ;}
    break;

  case 640:
#line 6692 "Gmsh.y"
    {
      std::string tmp = SplitFileName((yyvsp[(3) - (4)].c))[0];
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 641:
#line 6699 "Gmsh.y"
    {
      std::string tmp = GetAbsolutePath((yyvsp[(3) - (4)].c));
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 642:
#line 6706 "Gmsh.y"
    { init_options(); ;}
    break;

  case 643:
#line 6708 "Gmsh.y"
    {
      std::string val((yyvsp[(3) - (6)].c));
      Msg::ExchangeOnelabParameter("", val, floatOptions, charOptions);
      (yyval.c) = (char*)Malloc((val.size() + 1) * sizeof(char));
      strcpy((yyval.c), val.c_str());
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 644:
#line 6716 "Gmsh.y"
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

  case 645:
#line 6740 "Gmsh.y"
    { struct_namespace = std::string(""); (yyval.d) = (yyvsp[(2) - (2)].d); ;}
    break;

  case 646:
#line 6742 "Gmsh.y"
    { struct_namespace = (yyvsp[(1) - (4)].c); Free((yyvsp[(1) - (4)].c)); (yyval.d) = (yyvsp[(4) - (4)].d); ;}
    break;

  case 647:
#line 6748 "Gmsh.y"
    { (yyval.l) = (yyvsp[(3) - (4)].l); ;}
    break;

  case 648:
#line 6753 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 649:
#line 6755 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 650:
#line 6760 "Gmsh.y"
    { (yyval.l) = (yyvsp[(2) - (3)].l); ;}
    break;

  case 651:
#line 6765 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(char*));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].c)));
    ;}
    break;

  case 652:
#line 6770 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 653:
#line 6772 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].c)));
    ;}
    break;

  case 654:
#line 6776 "Gmsh.y"
    {
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (3)].l)); i++){
	char* c;
	List_Read((yyvsp[(3) - (3)].l), i, &c);
	List_Add((yyval.l), &c);
      }
      List_Delete((yyvsp[(3) - (3)].l));
    ;}
    break;

  case 655:
#line 6788 "Gmsh.y"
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

  case 656:
#line 6802 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfString(nullptr, (yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c));
    ;}
    break;

  case 657:
#line 6806 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfString((yyvsp[(1) - (7)].c), (yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].c));
    ;}
    break;

  case 658:
#line 6813 "Gmsh.y"
    {
      char tmpstr[256];
      sprintf(tmpstr, "_%d", (int)(yyvsp[(4) - (5)].d));
      (yyval.c) = (char *)Malloc((strlen((yyvsp[(1) - (5)].c))+strlen(tmpstr) + 1) * sizeof(char));
      strcpy((yyval.c), (yyvsp[(1) - (5)].c)); strcat((yyval.c), tmpstr);
      Free((yyvsp[(1) - (5)].c));
    ;}
    break;

  case 659:
#line 6821 "Gmsh.y"
    {
      char tmpstr[256];
      sprintf(tmpstr, "_%d", (int)(yyvsp[(4) - (5)].d));
      (yyval.c) = (char *)Malloc((strlen((yyvsp[(1) - (5)].c))+strlen(tmpstr) + 1) * sizeof(char)) ;
      strcpy((yyval.c), (yyvsp[(1) - (5)].c)) ; strcat((yyval.c), tmpstr) ;
      Free((yyvsp[(1) - (5)].c));
    ;}
    break;

  case 660:
#line 6829 "Gmsh.y"
    {
      char tmpstr[256];
      sprintf(tmpstr, "_%d", (int)(yyvsp[(7) - (8)].d));
      (yyval.c) = (char *)Malloc((strlen((yyvsp[(3) - (8)].c))+strlen(tmpstr) + 1) * sizeof(char));
      strcpy((yyval.c), (yyvsp[(3) - (8)].c)); strcat((yyval.c), tmpstr);
      Free((yyvsp[(3) - (8)].c));
    ;}
    break;

  case 661:
#line 6840 "Gmsh.y"
    { (yyval.c) = (yyvsp[(1) - (1)].c); ;}
    break;

  case 662:
#line 6842 "Gmsh.y"
    { (yyval.c) = (yyvsp[(1) - (1)].c); ;}
    break;

  case 663:
#line 6845 "Gmsh.y"
    { (yyval.c) = (yyvsp[(3) - (4)].c); ;}
    break;


/* Line 1267 of yacc.c.  */
#line 15294 "Gmsh.tab.cpp"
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


#line 6848 "Gmsh.y"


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
  if(gmsh_yyfactory == "Discrete" &&
     GModel::current()->getDiscreteCADInternals()){
    std::vector<std::pair<int, int> > out;
    std::string tmp = FixRelativePath(gmsh_yyname, fileName);
    if(!GModel::current()->getDiscreteCADInternals()->importShapes
       (tmp, angle, curveAngle, tolerance, out))
      yymsg(0, "Could not import shape");
    VectorOfPairs2ListOfShapes(out, shapes);
    return;
  }
#endif
  yymsg(0, "ShapeFromFile with angles only available with Discrete geometry "
        "kernel");
}

// the raw surfaces of the discrete CAD modeler (all of them if the list is
// empty) replaced by their faces, split where the normals turn by more than
// angle, curves split where they turn by more than curveAngle
void DiscreteClassify(List_T *list, double angle, double curveAngle,
                      List_T *shapes)
{
#if defined(HAVE_DISCRETECAD)
  if(gmsh_yyfactory == "Discrete" &&
     GModel::current()->getDiscreteCADInternals()){
    std::vector<std::pair<int, int> > in, out;
    ListOfShapes2VectorOfPairs(list, in);
    std::vector<int> surfaces;
    for(auto &p : in) {
      if(p.first == 2) surfaces.push_back(p.second);
      else yymsg(0, "ClassifySurfaces only classifies surfaces");
    }
    if(!GModel::current()->getDiscreteCADInternals()->classify
       (surfaces, angle, curveAngle, out))
      yymsg(0, "Could not classify surfaces");
    VectorOfPairs2ListOfShapes(out, shapes);
    return;
  }
#endif
  yymsg(0, "ClassifySurfaces of shapes only available with Discrete geometry "
        "kernel");
}

// the classified surfaces of the discrete CAD modeler given, and those of the
// volumes given (all of them if the list is empty), built again on the planes,
// spheres, cylinders, cones and tori within tolerance, made exact
void DiscreteRecognize(List_T *list, double tolerance)
{
#if defined(HAVE_DISCRETECAD)
  if(gmsh_yyfactory == "Discrete" &&
     GModel::current()->getDiscreteCADInternals()) {
    std::vector<std::pair<int, int> > in, out;
    ListOfShapes2VectorOfPairs(list, in);
    if(!GModel::current()->getDiscreteCADInternals()->recognize
       (in, tolerance, out))
      yymsg(0, "Could not recognize shapes");
    return;
  }
#endif
  yymsg(0, "RecognizeShapes only available with Discrete geometry kernel");
}

void DiscreteFilter(List_T *list, const char *name, List_T *parameters)
{
#if defined(HAVE_DISCRETECAD)
  if(gmsh_yyfactory == "Discrete" &&
     GModel::current()->getDiscreteCADInternals()) {
    std::vector<std::pair<int, int> > in, out;
    ListOfShapes2VectorOfPairs(list, in);
    std::vector<int> surfaces;
    for(auto &p : in) {
      if(p.first == 2) surfaces.push_back(p.second);
      else yymsg(0, "FilterShapes only filters surfaces");
    }
    std::vector<double> values;
    for(int i = 0; parameters && i < List_Nbr(parameters); i++) {
      double v;
      List_Read(parameters, i, &v);
      values.push_back(v);
    }
    if(!GModel::current()->getDiscreteCADInternals()->filter
       (surfaces, name, values, out))
      yymsg(0, "Could not filter shapes");
    return;
  }
#endif
  yymsg(0, "FilterShapes only available with Discrete geometry kernel");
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
  if(GModel::current()->getOCCInternals() &&
     GModel::current()->getOCCInternals()->getChanged())
    GModel::current()->getOCCInternals()->synchronize(GModel::current());
  GModel::current()->synchronizeDiscreteCADInternals();
  if(GModel::current()->getGEOInternals()->getChanged())
    GModel::current()->getGEOInternals()->synchronize(GModel::current());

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
  if(GModel::current()->getOCCInternals() &&
     GModel::current()->getOCCInternals()->getChanged())
    GModel::current()->getOCCInternals()->synchronize(GModel::current());
  GModel::current()->synchronizeDiscreteCADInternals();
  if(GModel::current()->getGEOInternals()->getChanged())
    GModel::current()->getGEOInternals()->synchronize(GModel::current());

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
  if(GModel::current()->getOCCInternals() &&
     GModel::current()->getOCCInternals()->getChanged())
    GModel::current()->getOCCInternals()->synchronize(GModel::current());
  GModel::current()->synchronizeDiscreteCADInternals();
  if(GModel::current()->getGEOInternals()->getChanged())
    GModel::current()->getGEOInternals()->synchronize(GModel::current());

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
  if(GModel::current()->getOCCInternals() &&
     GModel::current()->getOCCInternals()->getChanged())
    GModel::current()->getOCCInternals()->synchronize(GModel::current());
  GModel::current()->synchronizeDiscreteCADInternals();
  if(GModel::current()->getGEOInternals()->getChanged())
    GModel::current()->getGEOInternals()->synchronize(GModel::current());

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
  if(GModel::current()->getOCCInternals() &&
     GModel::current()->getOCCInternals()->getChanged())
    GModel::current()->getOCCInternals()->synchronize(GModel::current());
  GModel::current()->synchronizeDiscreteCADInternals();
  if(GModel::current()->getGEOInternals()->getChanged())
    GModel::current()->getGEOInternals()->synchronize(GModel::current());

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
  if(GModel::current()->getOCCInternals() &&
     GModel::current()->getOCCInternals()->getChanged())
    GModel::current()->getOCCInternals()->synchronize(GModel::current());
  GModel::current()->synchronizeDiscreteCADInternals();
  if(GModel::current()->getGEOInternals()->getChanged())
    GModel::current()->getGEOInternals()->synchronize(GModel::current());

  std::vector<GEntity*> entities;
  GModel::current()->getEntities(entities, dim);
  for(std::size_t i = 0; i < entities.size(); i++){
    double tag = entities[i]->tag();
    List_Add(out, &tag);
  }
}

void getAllPhysicalTags(int dim, List_T *out)
{
  if(GModel::current()->getOCCInternals() &&
     GModel::current()->getOCCInternals()->getChanged())
    GModel::current()->getOCCInternals()->synchronize(GModel::current());
  GModel::current()->synchronizeDiscreteCADInternals();
  if(GModel::current()->getGEOInternals()->getChanged())
    GModel::current()->getGEOInternals()->synchronize(GModel::current());

  std::map<int, std::vector<GEntity*> > groups;
  GModel::current()->getPhysicalGroups(dim, groups);
  for(auto it = groups.begin(); it != groups.end(); it++){
    double d = it->first;
    List_Add(out, &d);
  }
}

void getElementaryTagsForPhysicalGroups(int dim, List_T *in, List_T *out)
{
  if(GModel::current()->getOCCInternals() &&
     GModel::current()->getOCCInternals()->getChanged())
    GModel::current()->getOCCInternals()->synchronize(GModel::current());
  GModel::current()->synchronizeDiscreteCADInternals();
  if(GModel::current()->getGEOInternals()->getChanged())
    GModel::current()->getGEOInternals()->synchronize(GModel::current());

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
  if(GModel::current()->getOCCInternals() &&
     GModel::current()->getOCCInternals()->getChanged())
    GModel::current()->getOCCInternals()->synchronize(GModel::current());
  GModel::current()->synchronizeDiscreteCADInternals();
  if(GModel::current()->getGEOInternals()->getChanged())
    GModel::current()->getGEOInternals()->synchronize(GModel::current());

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
  if(GModel::current()->getOCCInternals() &&
     GModel::current()->getOCCInternals()->getChanged())
    GModel::current()->getOCCInternals()->synchronize(GModel::current());
  GModel::current()->synchronizeDiscreteCADInternals();
  if(GModel::current()->getGEOInternals()->getChanged())
    GModel::current()->getGEOInternals()->synchronize(GModel::current());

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
  if(GModel::current()->getOCCInternals() &&
     GModel::current()->getOCCInternals()->getChanged())
    GModel::current()->getOCCInternals()->synchronize(GModel::current());
  GModel::current()->synchronizeDiscreteCADInternals();
  if(GModel::current()->getGEOInternals()->getChanged())
    GModel::current()->getGEOInternals()->synchronize(GModel::current());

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
  if(GModel::current()->getOCCInternals() &&
     GModel::current()->getOCCInternals()->getChanged())
    GModel::current()->getOCCInternals()->synchronize(GModel::current());
  GModel::current()->synchronizeDiscreteCADInternals();
  if(GModel::current()->getGEOInternals()->getChanged())
    GModel::current()->getGEOInternals()->synchronize(GModel::current());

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
  if(GModel::current()->getOCCInternals() &&
     GModel::current()->getOCCInternals()->getChanged())
    GModel::current()->getOCCInternals()->synchronize(GModel::current());
  GModel::current()->synchronizeDiscreteCADInternals();
  if(GModel::current()->getGEOInternals()->getChanged())
    GModel::current()->getGEOInternals()->synchronize(GModel::current());

  std::vector<GEntity*> entities;
  GModel::current()->getEntities(entities, dim);
  for(std::size_t i = 0; i < entities.size(); i++){
    entities[i]->setVisibility(visible);
  }
}

void setVisibility(const std::vector<std::pair<int, int> > &dimTags,
                   int visible, bool recursive)
{
  if(GModel::current()->getOCCInternals() &&
     GModel::current()->getOCCInternals()->getChanged())
    GModel::current()->getOCCInternals()->synchronize(GModel::current());
  GModel::current()->synchronizeDiscreteCADInternals();
  if(GModel::current()->getGEOInternals()->getChanged())
    GModel::current()->getGEOInternals()->synchronize(GModel::current());

  for(std::size_t i = 0; i < dimTags.size(); i++){
    GEntity *ge = GModel::current()->getEntityByTag
      (dimTags[i].first, std::abs(dimTags[i].second));
    if(ge) ge->setVisibility(visible, recursive);
  }
}

void setColor(const std::vector<std::pair<int, int> > &dimTags,
              unsigned int val, bool recursive)
{
  if(GModel::current()->getOCCInternals() &&
     GModel::current()->getOCCInternals()->getChanged())
    GModel::current()->getOCCInternals()->synchronize(GModel::current());
  GModel::current()->synchronizeDiscreteCADInternals();
  if(GModel::current()->getGEOInternals()->getChanged())
    GModel::current()->getGEOInternals()->synchronize(GModel::current());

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
  std::string out_tmp; // PD: we should avoid that -> StringOption() to be changed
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

