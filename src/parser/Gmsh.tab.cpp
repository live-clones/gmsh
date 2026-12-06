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
     tPLUSPLUS = 509,
     NOUSING = 510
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
#define NOUSING 510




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
#line 219 "Gmsh.y"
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
#line 843 "Gmsh.tab.cpp"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif



/* Copy the second part of user declarations.  */


/* Line 216 of yacc.c.  */
#line 856 "Gmsh.tab.cpp"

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
#define YYLAST   18677

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  278
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  116
/* YYNRULES -- Number of rules.  */
#define YYNRULES  668
/* YYNRULES -- Number of states.  */
#define YYNSTATES  2324

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   510

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint16 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,   262,     2,   274,     2,   259,   261,     2,
     267,   268,   257,   255,   277,   256,   273,   258,     2,     2,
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
     246,   247,   248,   251,   252,   253,   254,   263,   264,   265,
     276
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
    1687,  1688,  1704,  1705,  1713,  1723,  1733,  1736,  1740,  1751,
    1765,  1766,  1772,  1778,  1780,  1783,  1789,  1797,  1800,  1803,
    1807,  1810,  1814,  1817,  1821,  1831,  1838,  1840,  1842,  1844,
    1846,  1848,  1849,  1852,  1856,  1860,  1865,  1875,  1880,  1888,
    1898,  1905,  1914,  1925,  1940,  1941,  1945,  1946,  1948,  1949,
    1952,  1953,  1956,  1957,  1960,  1966,  1973,  1981,  1988,  1994,
    2001,  2005,  2014,  2021,  2030,  2039,  2045,  2050,  2057,  2069,
    2081,  2100,  2119,  2132,  2145,  2158,  2169,  2174,  2179,  2184,
    2189,  2194,  2201,  2204,  2208,  2215,  2224,  2230,  2236,  2245,
    2254,  2265,  2268,  2270,  2272,  2274,  2277,  2283,  2291,  2302,
    2304,  2308,  2311,  2314,  2317,  2321,  2325,  2329,  2333,  2337,
    2341,  2345,  2349,  2353,  2357,  2361,  2365,  2369,  2373,  2377,
    2381,  2385,  2389,  2395,  2400,  2405,  2410,  2415,  2420,  2425,
    2430,  2435,  2440,  2445,  2450,  2457,  2462,  2467,  2472,  2477,
    2482,  2487,  2492,  2497,  2504,  2511,  2518,  2523,  2530,  2537,
    2539,  2541,  2543,  2545,  2547,  2549,  2551,  2553,  2555,  2557,
    2559,  2560,  2567,  2569,  2574,  2581,  2583,  2588,  2593,  2598,
    2605,  2611,  2619,  2628,  2639,  2644,  2649,  2656,  2661,  2665,
    2668,  2674,  2680,  2684,  2690,  2697,  2706,  2713,  2722,  2729,
    2734,  2742,  2749,  2756,  2763,  2768,  2775,  2780,  2781,  2784,
    2785,  2788,  2789,  2797,  2799,  2803,  2805,  2808,  2809,  2813,
    2815,  2818,  2821,  2825,  2829,  2841,  2851,  2859,  2867,  2869,
    2873,  2875,  2877,  2880,  2884,  2889,  2895,  2898,  2902,  2907,
    2909,  2913,  2915,  2918,  2922,  2926,  2932,  2937,  2942,  2945,
    2950,  2953,  2957,  2963,  2967,  2972,  2978,  2984,  2990,  2996,
    3003,  3015,  3027,  3037,  3048,  3054,  3056,  3058,  3060,  3064,
    3070,  3078,  3083,  3088,  3093,  3100,  3107,  3116,  3125,  3130,
    3145,  3150,  3155,  3157,  3159,  3163,  3167,  3169,  3173,  3183,
    3191,  3193,  3199,  3203,  3210,  3212,  3216,  3218,  3220,  3225,
    3230,  3234,  3240,  3247,  3256,  3263,  3268,  3274,  3276,  3281,
    3283,  3285,  3287,  3289,  3294,  3301,  3306,  3313,  3319,  3327,
    3332,  3337,  3342,  3351,  3356,  3361,  3366,  3371,  3380,  3389,
    3396,  3401,  3408,  3413,  3415,  3417,  3422,  3427,  3428,  3435,
    3440,  3443,  3448,  3453,  3455,  3457,  3461,  3463,  3465,  3469,
    3473,  3477,  3483,  3491,  3497,  3503,  3512,  3514,  3516
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int16 yyrhs[] =
{
     279,     0,    -1,   280,    -1,     1,     6,    -1,    -1,   280,
     281,    -1,   283,    -1,   284,    -1,   305,    -1,   137,   267,
     383,   268,     6,    -1,   324,    -1,   330,    -1,   330,     6,
      -1,   333,    -1,   333,     6,    -1,   334,    -1,   335,    -1,
     336,    -1,   336,     6,    -1,   340,    -1,   340,     6,    -1,
     350,    -1,   350,     6,    -1,   351,    -1,   357,    -1,   358,
      -1,   339,    -1,   338,    -1,   337,    -1,   360,    -1,   250,
      -1,   251,    -1,    47,   267,   383,   268,     6,    -1,    49,
     267,   383,   268,     6,    -1,    48,   267,   383,   268,     6,
      -1,    47,   267,   383,   268,   282,   383,     6,    -1,    47,
     267,   383,   277,   378,   268,     6,    -1,    49,   267,   383,
     277,   378,   268,     6,    -1,    48,   267,   383,   277,   378,
     268,     6,    -1,    47,   267,   383,   277,   378,   268,   282,
     383,     6,    -1,   393,   383,   271,   285,   272,     6,    -1,
     183,     4,   269,   361,   270,     6,    -1,   184,     4,   269,
     361,   270,     6,    -1,   185,     4,   269,   361,   277,   361,
     270,     6,    -1,    -1,   285,   288,    -1,   285,   292,    -1,
     285,   295,    -1,   285,   297,    -1,   285,   298,    -1,   285,
     339,    -1,   361,    -1,   286,   277,   361,    -1,   361,    -1,
     287,   277,   361,    -1,    -1,    -1,     4,   289,   267,   286,
     268,   290,   271,   287,   272,     6,    -1,   383,    -1,   291,
     277,   383,    -1,    -1,   190,   267,   361,   277,   361,   277,
     361,   268,   293,   271,   291,   272,     6,    -1,   383,    -1,
     294,   277,   383,    -1,    -1,   191,   267,   361,   277,   361,
     277,   361,   277,   361,   268,   296,   271,   294,   272,     6,
      -1,   192,   271,   373,   272,   271,   373,   272,     6,    -1,
     192,   271,   373,   272,   271,   373,   272,   271,   373,   272,
     271,   373,   272,     6,    -1,    -1,   193,   299,   271,   287,
     272,     6,    -1,     7,    -1,   243,    -1,   242,    -1,   241,
      -1,   240,    -1,   265,    -1,   264,    -1,   267,    -1,   269,
      -1,   268,    -1,   270,    -1,     4,    -1,    37,    -1,    38,
      -1,    26,    -1,   114,    -1,   115,    -1,    94,   269,   307,
     270,     6,    -1,    95,   269,   311,   270,     6,    -1,   366,
       6,    -1,   102,   302,   384,   277,   361,   303,     6,    -1,
     104,   302,   384,   277,   384,   303,     6,    -1,   393,   300,
     374,     6,    -1,   393,   301,     6,    -1,   393,   302,   303,
     300,   374,     6,    -1,   393,   302,   271,   378,   272,   303,
     300,   374,     6,    -1,   393,   269,   361,   270,   300,   361,
       6,    -1,   393,   269,   361,   270,   301,     6,    -1,   393,
     267,   361,   268,   300,   361,     6,    -1,   393,   267,   361,
     268,   301,     6,    -1,   393,     7,   384,     6,    -1,   393,
     302,   303,     7,    50,   302,   303,     6,    -1,   393,   302,
     303,     7,    50,   302,   388,   303,     6,    -1,   393,   302,
     303,   243,    50,   302,   388,   303,     6,    -1,   393,   273,
     304,     7,   384,     6,    -1,   393,   269,   361,   270,   273,
     304,     7,   384,     6,    -1,   393,   273,   304,   300,   361,
       6,    -1,   393,   269,   361,   270,   273,   304,   300,   361,
       6,    -1,   393,   273,   304,   301,     6,    -1,   393,   269,
     361,   270,   273,   304,   301,     6,    -1,   393,   273,   200,
     273,   304,     7,   380,     6,    -1,   393,   269,   361,   270,
     273,   200,   273,   304,     7,   380,     6,    -1,   393,   273,
     201,     7,   381,     6,    -1,   393,   269,   361,   270,   273,
     201,     7,   381,     6,    -1,   393,   211,     7,   374,     6,
      -1,   211,   269,   361,   270,     7,   304,     6,    -1,   211,
     269,   361,   270,   273,   304,     7,   361,     6,    -1,   211,
     269,   361,   270,   273,   304,     7,   384,     6,    -1,   211,
     269,   361,   270,   273,   304,     7,   375,     6,    -1,   211,
     269,   361,   270,   273,   304,     6,    -1,   150,   267,     4,
     268,   273,   304,     7,   374,     6,    -1,   150,   267,     4,
     268,   273,   304,     7,   384,     6,    -1,    -1,   277,    -1,
      -1,   307,   306,   393,    -1,   307,   306,   393,     7,   361,
      -1,    -1,   307,   306,   393,     7,   271,   374,   308,   313,
     272,    -1,    -1,   307,   306,   393,   302,   303,     7,   271,
     374,   309,   313,   272,    -1,   307,   306,   393,     7,   384,
      -1,    -1,   307,   306,   393,     7,   271,   384,   310,   317,
     272,    -1,    -1,   311,   306,   383,    -1,   361,     7,   384,
      -1,   312,   277,   361,     7,   384,    -1,   377,     7,   393,
     267,   268,    -1,    -1,   277,   315,    -1,    -1,   315,    -1,
     316,    -1,   315,   277,   316,    -1,     4,   374,    -1,    37,
     361,    -1,    38,   361,    -1,    26,   361,    -1,     4,    -1,
       4,   271,   312,   272,    -1,     4,   384,    -1,     4,   387,
      -1,    -1,   277,   318,    -1,   319,    -1,   318,   277,   319,
      -1,     4,   361,    -1,     4,   384,    -1,   215,   384,    -1,
       4,   389,    -1,     4,   387,    -1,   361,    -1,   384,    -1,
     384,   277,   361,    -1,    -1,   203,   109,   271,   361,   272,
      -1,   149,   105,   271,   378,   272,    -1,   149,   124,   271,
     378,   272,    -1,    -1,   142,   371,    -1,    -1,   149,   153,
      -1,   105,   267,   361,   268,     7,   371,     6,    -1,   108,
     267,   361,   268,     7,   374,     6,    -1,   112,   267,   361,
     268,     7,   374,     6,    -1,   146,   112,   267,   361,   268,
       7,   374,   149,   361,     6,    -1,   146,   195,   267,   361,
     268,     7,   374,   149,   361,     6,    -1,   106,   267,   361,
     268,     7,   374,   322,     6,    -1,   107,   267,   361,   268,
       7,   374,   322,     6,    -1,   195,   267,   361,   268,     7,
     374,     6,    -1,   196,   267,   361,   268,     7,   374,     6,
      -1,   197,   267,   361,   268,     7,   374,   199,   374,   198,
     361,     6,    -1,   123,   267,   361,   268,     7,   374,     6,
      -1,   108,     4,   267,   361,   268,     7,   374,     6,    -1,
     142,   111,   267,   361,   268,     7,   374,     6,    -1,   111,
     267,   361,   268,     7,   374,   321,     6,    -1,   143,   111,
     267,   361,   268,     7,   374,   321,     6,    -1,   195,   111,
     267,   361,   268,     7,   374,     6,    -1,   196,   111,   267,
     361,   268,     7,   374,     6,    -1,    13,    14,     6,    -1,
      14,   111,   361,     6,    -1,   129,   111,   267,   361,   268,
       7,     5,     5,     5,     6,    -1,   109,   267,   361,   268,
       7,   374,     6,    -1,   110,   267,   361,   268,     7,   374,
       6,    -1,   114,   267,   361,   268,     7,   374,     6,    -1,
     117,   267,   361,   268,     7,   374,     6,    -1,   121,   267,
     361,   268,     7,   374,     6,    -1,   122,   267,   361,   268,
       7,   374,     6,    -1,   115,   267,   361,   268,     7,   374,
       6,    -1,   116,   267,   361,   268,     7,   374,     6,    -1,
     139,   267,   361,   268,     7,   374,     6,    -1,   166,   267,
     361,   268,     7,   374,     6,    -1,   111,     4,   267,   361,
     268,     7,   374,   323,     6,    -1,   113,   267,   361,   268,
       7,   374,     6,    -1,   138,   267,   361,   268,     7,   374,
       6,    -1,   143,   138,   267,   361,   268,     7,   374,     6,
      -1,   146,   327,   267,   361,   268,     7,   374,     6,    -1,
     146,   327,   267,   361,   268,     7,   374,     4,   271,   373,
     272,     6,    -1,    -1,   145,   326,   325,   267,   320,   268,
     300,   374,     6,    -1,   105,    -1,   108,    -1,   111,    -1,
     113,    -1,   124,   271,   361,   272,    -1,   108,    -1,   111,
      -1,   113,    -1,   124,   271,   361,   272,    -1,   108,    -1,
     111,    -1,   124,   271,   361,   272,    -1,   105,    -1,   108,
      -1,   111,    -1,   124,   271,   361,   272,    -1,   155,   371,
     271,   331,   272,    -1,   154,   271,   371,   277,   371,   277,
     361,   272,   271,   331,   272,    -1,   156,   371,   271,   331,
     272,    -1,   157,   271,   371,   277,   361,   272,   271,   331,
     272,    -1,   157,   271,   371,   277,   371,   272,   271,   331,
     272,    -1,   159,   271,   378,   272,   271,   331,   272,    -1,
     160,   271,   378,   272,   271,   331,   272,    -1,     4,   271,
     331,   272,    -1,   175,   108,   271,   378,   272,   111,   271,
     361,   272,    -1,   169,   108,   271,   361,   272,   105,   271,
     378,   272,     6,    -1,   169,   108,   267,   361,   268,   271,
     378,   272,     6,    -1,   332,    -1,   330,    -1,    -1,   332,
     324,    -1,   332,   326,   271,   378,   272,     6,    -1,   332,
     145,   326,   271,   378,   272,     6,    -1,   332,   145,   326,
     271,   379,   272,     6,    -1,   332,   148,   326,   271,   378,
     272,     6,    -1,   332,   326,   271,     8,   272,     6,    -1,
     332,   145,   326,   271,     8,   272,     6,    -1,   170,   271,
     332,   272,    -1,   152,   170,   271,   332,   272,    -1,   170,
       4,   271,   332,   272,    -1,   170,   211,   269,   361,   270,
       6,    -1,   170,     4,   269,   361,   270,     6,    -1,   170,
     393,     6,    -1,   170,     4,     4,     6,    -1,   170,    97,
       6,    -1,   200,   380,   271,   332,   272,    -1,   152,   200,
     380,   271,   332,   272,    -1,   236,   361,   271,   332,   272,
      -1,   216,   271,     8,   272,    -1,   216,     5,     6,    -1,
     217,   271,     8,   272,    -1,   217,     5,     6,    -1,   216,
     271,   332,   272,    -1,   152,   216,   271,   332,   272,    -1,
     217,   271,   332,   272,    -1,   152,   217,   271,   332,   272,
      -1,   393,   384,     6,    -1,    81,   267,   390,   268,     6,
      -1,   393,   393,   269,   361,   270,   383,     6,    -1,   393,
     393,   393,   269,   361,   270,     6,    -1,   393,   361,     6,
      -1,   239,     6,    -1,   150,   267,     4,   268,   273,     4,
       6,    -1,   194,     4,     6,    -1,   209,     6,    -1,   209,
     361,     6,    -1,   210,     6,    -1,    75,     6,    -1,    76,
       6,    -1,    68,     6,    -1,    68,   271,   361,   277,   361,
     277,   361,   277,   361,   277,   361,   277,   361,   272,     6,
      -1,    69,     6,    -1,    70,     6,    -1,    86,   271,   361,
     277,   361,   272,     6,    -1,    86,     6,    -1,    88,   271,
     361,   277,   361,   277,   361,   272,     6,    -1,    88,   271,
     361,   277,   361,   277,   361,   277,   361,   272,     6,    -1,
      87,     6,    -1,    87,   271,   332,   272,    -1,    89,     6,
      -1,    90,     6,    -1,    91,     6,    -1,    92,     6,    -1,
     131,     6,    -1,   132,     6,    -1,   134,   271,   378,   272,
       6,    -1,   134,   271,   378,   272,   271,   331,   272,     6,
      -1,   214,   267,   271,   378,   272,   277,   384,   277,   384,
     268,     6,    -1,   202,   267,   361,     8,   361,   268,    -1,
     202,   267,   361,     8,   361,     8,   361,   268,    -1,   202,
       4,   203,   271,   361,     8,   361,   272,    -1,   202,     4,
     203,   271,   361,     8,   361,     8,   361,   272,    -1,   204,
      -1,   215,     4,    -1,   215,   384,    -1,   212,    -1,   213,
     393,     6,    -1,   213,   384,     6,    -1,   205,   267,   361,
     268,    -1,   206,   267,   361,   268,    -1,   207,    -1,   208,
      -1,   158,   371,   271,   332,   272,    -1,   158,   271,   371,
     277,   371,   277,   361,   272,   271,   332,   272,    -1,   158,
     271,   371,   277,   371,   277,   371,   277,   361,   272,   271,
     332,   272,    -1,    -1,   158,   371,   271,   332,   341,   346,
     272,    -1,    -1,   158,   271,   371,   277,   371,   277,   361,
     272,   271,   332,   342,   346,   272,    -1,    -1,   158,   271,
     371,   277,   371,   277,   371,   277,   361,   272,   271,   332,
     343,   346,   272,    -1,    -1,   158,   271,   332,   344,   346,
     272,   345,    -1,   158,   271,   332,   272,   149,   125,   271,
     361,   272,    -1,   158,   271,   332,   272,   149,   123,   271,
     361,   272,    -1,   138,   374,    -1,   143,   138,   374,    -1,
     140,   271,   378,   272,   271,   378,   272,   271,   378,   272,
      -1,   141,   271,   378,   272,   271,   378,   272,   271,   378,
     272,   271,   378,   272,    -1,    -1,   149,   123,   271,   361,
     272,    -1,   149,   125,   271,   361,   272,    -1,   347,    -1,
     346,   347,    -1,   180,   271,   361,   272,     6,    -1,   180,
     271,   374,   277,   374,   272,     6,    -1,   181,     6,    -1,
     167,     6,    -1,   167,   361,     6,    -1,   186,     6,    -1,
     186,   188,     6,    -1,   187,     6,    -1,   187,   188,     6,
      -1,   182,   267,   361,   268,     7,   374,   149,   361,     6,
      -1,   149,     4,   269,   361,   270,     6,    -1,   161,    -1,
     162,    -1,   163,    -1,   164,    -1,   165,    -1,    -1,   170,
       6,    -1,   152,   170,     6,    -1,   170,   361,     6,    -1,
     152,   170,   361,     6,    -1,   348,   271,   332,   349,   272,
     271,   332,   349,   272,    -1,   120,   267,   383,   268,    -1,
      88,   271,   332,   272,   271,   361,   272,    -1,    88,   271,
     332,   272,   271,   361,   277,   361,   272,    -1,   120,   267,
     383,   277,   361,   268,    -1,   120,   267,   383,   277,   361,
     277,   361,   268,    -1,   120,   267,   383,   277,   361,   277,
     361,   277,   361,   268,    -1,   348,   267,   361,   268,     7,
     271,   332,   349,   272,   271,   332,   349,   272,     6,    -1,
      -1,   149,     4,   361,    -1,    -1,     4,    -1,    -1,     7,
     374,    -1,    -1,     7,   361,    -1,    -1,   159,   374,    -1,
     178,   376,     7,   361,     6,    -1,   127,   128,   376,     7,
     361,     6,    -1,   144,   108,   376,     7,   361,   352,     6,
      -1,   144,   111,   376,   354,   353,     6,    -1,   144,   113,
     376,   354,     6,    -1,   144,   271,   332,   272,   354,     6,
      -1,   189,   376,     6,    -1,   103,   326,   267,   361,   277,
     361,   268,     6,    -1,   224,   326,   267,   361,   268,     6,
      -1,   176,   111,   271,   378,   272,     7,   361,     6,    -1,
     179,   111,   271,   378,   272,     7,   361,     6,    -1,   167,
     111,   376,   355,     6,    -1,   167,   113,   376,     6,    -1,
     168,   111,   376,     7,   361,     6,    -1,   147,   108,   271,
     378,   272,     7,   271,   378,   272,   356,     6,    -1,   147,
     111,   271,   378,   272,     7,   271,   378,   272,   356,     6,
      -1,   147,   108,   271,   378,   272,     7,   271,   378,   272,
     154,   271,   371,   277,   371,   277,   361,   272,     6,    -1,
     147,   111,   271,   378,   272,     7,   271,   378,   272,   154,
     271,   371,   277,   371,   277,   361,   272,     6,    -1,   147,
     108,   271,   378,   272,     7,   271,   378,   272,   155,   371,
       6,    -1,   147,   111,   271,   378,   272,     7,   271,   378,
     272,   155,   371,     6,    -1,   147,   111,   361,   271,   378,
     272,     7,   361,   271,   378,   272,     6,    -1,   326,   271,
     378,   272,   203,   326,   271,   361,   272,     6,    -1,   177,
     328,   376,     6,    -1,   135,   329,   376,     6,    -1,   136,
     113,   374,     6,    -1,   151,   108,   374,     6,    -1,   146,
     327,   374,     6,    -1,   146,   327,   374,   176,   361,     6,
      -1,   171,     6,    -1,   171,     4,     6,    -1,   171,   105,
     271,   378,   272,     6,    -1,   172,   271,   332,   272,   271,
     361,   272,     6,    -1,   172,   271,   332,   272,     6,    -1,
     173,   271,   332,   272,     6,    -1,   173,   271,   332,   272,
     271,   361,   272,     6,    -1,   174,   271,   332,   272,   271,
     383,   272,     6,    -1,   174,   271,   332,   272,   271,   383,
     277,   378,   272,     6,    -1,   172,     6,    -1,   225,    -1,
     226,    -1,   227,    -1,   359,     6,    -1,   359,   271,   374,
     272,     6,    -1,   359,   271,   374,   277,   374,   272,     6,
      -1,   359,   267,   374,   268,   271,   374,   277,   374,   272,
       6,    -1,   362,    -1,   267,   361,   268,    -1,   256,   361,
      -1,   255,   361,    -1,   262,   361,    -1,   361,   256,   361,
      -1,   361,   255,   361,    -1,   361,   257,   361,    -1,   361,
     258,   361,    -1,   361,   260,   361,    -1,   361,   261,   361,
      -1,   361,   259,   361,    -1,   361,   266,   361,    -1,   361,
     249,   361,    -1,   361,   250,   361,    -1,   361,   254,   361,
      -1,   361,   253,   361,    -1,   361,   248,   361,    -1,   361,
     247,   361,    -1,   361,   246,   361,    -1,   361,   245,   361,
      -1,   361,   251,   361,    -1,   361,   252,   361,    -1,   361,
     244,   361,     8,   361,    -1,    26,   302,   361,   303,    -1,
      16,   302,   361,   303,    -1,    17,   302,   361,   303,    -1,
      18,   302,   361,   303,    -1,    19,   302,   361,   303,    -1,
      20,   302,   361,   303,    -1,    21,   302,   361,   303,    -1,
      22,   302,   361,   303,    -1,    23,   302,   361,   303,    -1,
      24,   302,   361,   303,    -1,    27,   302,   361,   303,    -1,
      28,   302,   361,   277,   361,   303,    -1,    29,   302,   361,
     303,    -1,    30,   302,   361,   303,    -1,    31,   302,   361,
     303,    -1,    32,   302,   361,   303,    -1,    33,   302,   361,
     303,    -1,    34,   302,   361,   303,    -1,    35,   302,   361,
     303,    -1,    36,   302,   361,   303,    -1,    39,   302,   361,
     277,   361,   303,    -1,    40,   302,   361,   277,   361,   303,
      -1,    41,   302,   361,   277,   361,   303,    -1,    25,   302,
     361,   303,    -1,    38,   302,   361,   277,   361,   303,    -1,
      37,   302,   361,   277,   361,   303,    -1,     3,    -1,    10,
      -1,    15,    -1,    11,    -1,    12,    -1,   232,    -1,   233,
      -1,   234,    -1,    83,    -1,    84,    -1,    85,    -1,    -1,
      96,   302,   361,   363,   313,   303,    -1,   366,    -1,   222,
     302,   383,   303,    -1,   222,   302,   383,   277,   361,   303,
      -1,   368,    -1,   393,   269,   361,   270,    -1,   393,   267,
     361,   268,    -1,   228,   267,   368,   268,    -1,   228,   267,
     368,   273,   304,   268,    -1,   230,   267,   368,   364,   268,
      -1,   230,   267,   368,   273,   304,   364,   268,    -1,   230,
     267,   368,   302,   361,   303,   364,   268,    -1,   230,   267,
     368,   273,   304,   302,   361,   303,   364,   268,    -1,   229,
     267,   384,   268,    -1,   274,   393,   302,   303,    -1,   274,
     368,   273,   304,   302,   303,    -1,    99,   302,   393,   303,
      -1,    99,   302,   303,    -1,   393,   301,    -1,   393,   269,
     361,   270,   301,    -1,   393,   267,   361,   268,   301,    -1,
     393,   273,   304,    -1,   393,     9,   393,   273,   304,    -1,
     393,   273,   304,   267,   361,   268,    -1,   393,     9,   393,
     273,   304,   267,   361,   268,    -1,   393,   273,   304,   269,
     361,   270,    -1,   393,     9,   393,   273,   304,   269,   361,
     270,    -1,   393,   269,   361,   270,   273,   304,    -1,   393,
     273,   304,   301,    -1,   393,   269,   361,   270,   273,   304,
     301,    -1,   218,   267,   383,   277,   361,   268,    -1,    60,
     267,   374,   277,   374,   268,    -1,    61,   302,   383,   277,
     383,   303,    -1,    59,   302,   383,   303,    -1,    62,   302,
     383,   277,   383,   303,    -1,    67,   267,   390,   268,    -1,
      -1,   277,   361,    -1,    -1,   277,   383,    -1,    -1,    97,
     368,   370,   367,   269,   314,   270,    -1,   393,    -1,   393,
       9,   393,    -1,   100,    -1,   100,   361,    -1,    -1,   267,
     369,   268,    -1,   372,    -1,   256,   371,    -1,   255,   371,
      -1,   371,   256,   371,    -1,   371,   255,   371,    -1,   271,
     361,   277,   361,   277,   361,   277,   361,   277,   361,   272,
      -1,   271,   361,   277,   361,   277,   361,   277,   361,   272,
      -1,   271,   361,   277,   361,   277,   361,   272,    -1,   267,
     361,   277,   361,   277,   361,   268,    -1,   374,    -1,   373,
     277,   374,    -1,   361,    -1,   377,    -1,   271,   272,    -1,
     271,   378,   272,    -1,   256,   271,   378,   272,    -1,   361,
     257,   271,   378,   272,    -1,   271,   272,    -1,   271,   378,
     272,    -1,   256,   271,   378,   272,    -1,   374,    -1,   271,
       8,   272,    -1,     5,    -1,   256,   377,    -1,   361,   257,
     377,    -1,   361,     8,   361,    -1,   361,     8,   361,     8,
     361,    -1,   105,   271,   361,   272,    -1,   105,   271,     8,
     272,    -1,   105,     5,    -1,   327,   271,     8,   272,    -1,
     327,     5,    -1,   145,   326,   376,    -1,   145,   326,   271,
     379,   272,    -1,   148,   326,   374,    -1,   326,   203,    68,
     374,    -1,    68,   326,   271,   378,   272,    -1,    77,   327,
     271,   361,   272,    -1,    78,   327,   271,   361,   272,    -1,
      79,   327,   271,   361,   272,    -1,   129,    68,   328,   271,
     361,   272,    -1,   125,   111,   271,   361,   272,   129,   271,
     361,   277,   361,   272,    -1,   126,   111,   271,   361,   272,
     129,   271,   361,   277,   361,   272,    -1,   126,   108,   271,
     361,   272,   129,   271,   361,   272,    -1,   129,   105,   271,
     361,   272,   203,   111,   271,   361,   272,    -1,   200,   327,
     271,   361,   272,    -1,   330,    -1,   340,    -1,   350,    -1,
     393,   302,   303,    -1,   393,   273,   304,   302,   303,    -1,
     393,     9,   393,   273,   304,   302,   303,    -1,    42,   269,
     393,   270,    -1,    42,   269,   377,   270,    -1,    42,   267,
     377,   268,    -1,    42,   302,   271,   378,   272,   303,    -1,
     393,   302,   271,   378,   272,   303,    -1,    43,   302,   361,
     277,   361,   277,   361,   303,    -1,    44,   302,   361,   277,
     361,   277,   361,   303,    -1,    45,   302,   383,   303,    -1,
      46,   302,   361,   277,   361,   277,   361,   277,   361,   277,
     361,   277,   361,   303,    -1,   223,   302,   377,   303,    -1,
      33,   302,   377,   303,    -1,   361,    -1,   377,    -1,   378,
     277,   361,    -1,   378,   277,   377,    -1,   384,    -1,   379,
     277,   384,    -1,   271,   361,   277,   361,   277,   361,   277,
     361,   272,    -1,   271,   361,   277,   361,   277,   361,   272,
      -1,   393,    -1,     4,   273,   200,   273,     4,    -1,   271,
     382,   272,    -1,   393,   269,   361,   270,   273,   201,    -1,
     380,    -1,   382,   277,   380,    -1,   384,    -1,   393,    -1,
     393,   269,   361,   270,    -1,   393,   267,   361,   268,    -1,
     393,   273,   304,    -1,   393,     9,   393,   273,   304,    -1,
     393,   273,   304,   267,   361,   268,    -1,   393,     9,   393,
     273,   304,   267,   361,   268,    -1,   393,   269,   361,   270,
     273,     4,    -1,   326,   271,   361,   272,    -1,   145,   326,
     271,   361,   272,    -1,     5,    -1,   237,   269,   393,   270,
      -1,    71,    -1,   235,    -1,    80,    -1,    82,    -1,   220,
     267,   383,   268,    -1,   219,   267,   383,   277,   383,   268,
      -1,   221,   302,   383,   303,    -1,   221,   302,   383,   277,
     383,   303,    -1,   231,   267,   368,   365,   268,    -1,   231,
     267,   368,   273,   304,   365,   268,    -1,    52,   302,   390,
     303,    -1,    53,   267,   383,   268,    -1,    54,   267,   383,
     268,    -1,    55,   267,   383,   277,   383,   277,   383,   268,
      -1,    50,   302,   390,   303,    -1,    64,   302,   383,   303,
      -1,    65,   302,   383,   303,    -1,    66,   302,   383,   303,
      -1,    63,   302,   361,   277,   383,   277,   383,   303,    -1,
      58,   302,   383,   277,   361,   277,   361,   303,    -1,    58,
     302,   383,   277,   361,   303,    -1,    51,   302,   383,   303,
      -1,    51,   302,   383,   277,   378,   303,    -1,    72,   302,
     383,   303,    -1,    73,    -1,    74,    -1,    57,   302,   383,
     303,    -1,    56,   302,   383,   303,    -1,    -1,   101,   302,
     384,   385,   317,   303,    -1,    98,   302,   386,   303,    -1,
     274,   361,    -1,   393,     9,   274,   361,    -1,    50,   302,
     389,   303,    -1,   390,    -1,   389,    -1,   271,   390,   272,
      -1,   383,    -1,   391,    -1,   390,   277,   383,    -1,   390,
     277,   391,    -1,   393,   267,   268,    -1,   393,   273,   304,
     267,   268,    -1,   393,     9,   393,   273,   304,   267,   268,
      -1,     4,   275,   271,   361,   272,    -1,   392,   275,   271,
     361,   272,    -1,   238,   269,   383,   270,   275,   271,   361,
     272,    -1,     4,    -1,   392,    -1,   238,   269,   383,   270,
      -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   329,   329,   330,   335,   337,   341,   342,   343,   344,
     375,   379,   380,   381,   382,   383,   384,   387,   388,   389,
     390,   391,   392,   393,   394,   395,   396,   397,   398,   399,
     403,   407,   414,   419,   424,   429,   443,   456,   469,   482,
     510,   524,   537,   550,   569,   574,   575,   576,   577,   578,
     579,   583,   585,   590,   592,   598,   617,   597,   630,   635,
     644,   643,   656,   661,   670,   669,   682,   699,   722,   721,
     739,   740,   741,   742,   743,   747,   748,   754,   754,   756,
     756,   761,   762,   763,   764,   765,   766,   772,   773,   774,
     775,   780,   786,   847,   862,   890,   899,   904,   912,   917,
     925,   934,   939,   951,   968,   974,   983,  1001,  1019,  1028,
    1040,  1045,  1053,  1073,  1096,  1116,  1124,  1141,  1159,  1197,
    1218,  1240,  1254,  1254,  1256,  1258,  1267,  1277,  1276,  1297,
    1296,  1314,  1324,  1323,  1337,  1339,  1347,  1353,  1358,  1385,
    1387,  1390,  1392,  1396,  1397,  1401,  1413,  1417,  1421,  1425,
    1438,  1452,  1460,  1473,  1475,  1479,  1480,  1485,  1493,  1502,
    1510,  1524,  1542,  1546,  1557,  1566,  1569,  1577,  1581,  1593,
    1596,  1603,  1606,  1612,  1635,  1651,  1667,  1684,  1701,  1738,
    1782,  1798,  1814,  1846,  1862,  1883,  1899,  1949,  1963,  1984,
    2005,  2011,  2017,  2024,  2064,  2079,  2110,  2143,  2175,  2209,
    2243,  2277,  2301,  2327,  2347,  2363,  2381,  2399,  2411,  2425,
    2424,  2454,  2456,  2458,  2460,  2462,  2470,  2472,  2474,  2476,
    2484,  2486,  2488,  2496,  2498,  2500,  2502,  2512,  2534,  2557,
    2580,  2603,  2626,  2653,  2679,  2724,  2745,  2766,  2792,  2793,
    2798,  2801,  2805,  2822,  2842,  2862,  2882,  2901,  2928,  2960,
    2992,  3004,  3010,  3025,  3056,  3068,  3077,  3084,  3096,  3116,
    3120,  3125,  3129,  3134,  3141,  3148,  3155,  3167,  3228,  3246,
    3271,  3286,  3325,  3329,  3341,  3373,  3377,  3381,  3386,  3394,
    3399,  3405,  3410,  3416,  3424,  3435,  3443,  3447,  3451,  3455,
    3462,  3466,  3470,  3474,  3478,  3486,  3491,  3511,  3537,  3553,
    3570,  3587,  3609,  3631,  3666,  3674,  3682,  3688,  3695,  3702,
    3722,  3748,  3760,  3771,  3789,  3807,  3826,  3825,  3850,  3849,
    3876,  3875,  3900,  3899,  3955,  3971,  3987,  4004,  4021,  4057,
    4086,  4090,  4094,  4101,  4104,  4110,  4122,  4142,  4146,  4150,
    4154,  4158,  4162,  4166,  4170,  4179,  4192,  4193,  4194,  4195,
    4196,  4200,  4201,  4202,  4203,  4204,  4207,  4249,  4276,  4282,
    4288,  4294,  4300,  4309,  4349,  4352,  4365,  4368,  4385,  4388,
    4394,  4397,  4404,  4407,  4414,  4437,  4456,  4499,  4544,  4584,
    4604,  4627,  4634,  4645,  4660,  4675,  4703,  4727,  4751,  4783,
    4811,  4837,  4863,  4889,  4915,  4937,  4949,  4995,  5045,  5056,
    5068,  5074,  5086,  5093,  5108,  5117,  5139,  5172,  5177,  5182,
    5188,  5196,  5226,  5227,  5228,  5232,  5238,  5250,  5268,  5296,
    5297,  5298,  5299,  5300,  5301,  5302,  5303,  5304,  5311,  5312,
    5313,  5314,  5315,  5316,  5317,  5318,  5319,  5320,  5321,  5322,
    5323,  5324,  5325,  5326,  5327,  5328,  5329,  5330,  5331,  5332,
    5333,  5334,  5335,  5336,  5337,  5338,  5339,  5340,  5341,  5342,
    5343,  5344,  5345,  5346,  5347,  5348,  5349,  5350,  5351,  5360,
    5361,  5362,  5363,  5364,  5365,  5366,  5367,  5368,  5369,  5370,
    5375,  5374,  5382,  5386,  5391,  5396,  5400,  5404,  5408,  5412,
    5416,  5420,  5424,  5428,  5432,  5438,  5453,  5457,  5463,  5468,
    5487,  5507,  5528,  5532,  5536,  5540,  5544,  5548,  5552,  5557,
    5567,  5577,  5582,  5593,  5602,  5607,  5612,  5640,  5641,  5647,
    5648,  5654,  5653,  5676,  5678,  5683,  5685,  5691,  5692,  5697,
    5701,  5705,  5709,  5713,  5720,  5724,  5728,  5732,  5739,  5744,
    5751,  5756,  5760,  5764,  5768,  5776,  5787,  5791,  5795,  5806,
    5810,  5814,  5828,  5836,  5844,  5851,  5861,  5884,  5889,  5895,
    5900,  5906,  5917,  5923,  5929,  5943,  5949,  5961,  5975,  5988,
    6014,  6033,  6049,  6064,  6080,  6097,  6107,  6117,  6127,  6139,
    6143,  6148,  6160,  6164,  6168,  6172,  6190,  6198,  6206,  6235,
    6245,  6261,  6272,  6277,  6281,  6285,  6297,  6302,  6309,  6313,
    6325,  6342,  6352,  6356,  6371,  6376,  6383,  6387,  6392,  6406,
    6420,  6424,  6428,  6432,  6436,  6444,  6450,  6459,  6463,  6467,
    6475,  6481,  6487,  6491,  6498,  6506,  6513,  6522,  6526,  6530,
    6545,  6559,  6573,  6585,  6601,  6610,  6619,  6629,  6640,  6648,
    6656,  6660,  6678,  6685,  6691,  6697,  6704,  6712,  6711,  6721,
    6745,  6747,  6753,  6758,  6760,  6765,  6770,  6775,  6777,  6781,
    6793,  6807,  6811,  6818,  6826,  6834,  6845,  6847,  6850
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
  "'#'", "'~'", "NOUSING", "','", "$accept", "All", "GeoFormatItems",
  "GeoFormatItem", "SendToFile", "Printf", "View", "Views",
  "ElementCoords", "ElementValues", "Element", "@1", "@2", "Text2DValues",
  "Text2D", "@3", "Text3DValues", "Text3D", "@4", "InterpolationMatrix",
  "Time", "@5", "NumericAffectation", "NumericIncrement", "LP", "RP",
  "tSTRING_Reserved", "Affectation", "Comma", "DefineConstants", "@6",
  "@7", "@8", "UndefineConstants", "Enumeration",
  "FloatParameterOptionsOrNone", "FloatParameterOptionsOrNone_NoComma",
  "FloatParameterOptions", "FloatParameterOption",
  "CharParameterOptionsOrNone", "CharParameterOptions",
  "CharParameterOption", "PhysicalId_per_dim_entity", "SurfaceConstraints",
  "CircleOptions", "LoopOptions", "Shape", "@9", "GeoEntity",
  "GeoEntity123", "GeoEntity12", "GeoEntity012", "Transform",
  "MultipleShape", "ListOfShapes", "Delete", "Colorify", "SetPartition",
  "Visibility", "Command", "Slide", "Loop", "Extrude", "@10", "@11", "@12",
  "@13", "ExtrudeUsing", "ExtrudeParameters", "ExtrudeParameter",
  "BooleanOperator", "BooleanOption", "Boolean", "BooleanShape",
  "TransfiniteType", "TransfiniteArrangement", "TransfiniteCorners",
  "RecombineAngle", "PeriodicTransform", "Constraints", "Coherence",
  "HomologyCommand", "Homology", "FExpr", "FExpr_Single", "@14",
  "GetForced_Default", "GetForcedStr_Default", "DefineStruct", "@15",
  "Struct_FullName", "Append", "AppendOrNot", "VExpr", "VExpr_Single",
  "RecursiveListOfListOfDouble", "ListOfDouble", "ListOfDoubleWithBraces",
  "ListOfDoubleOrAll", "FExpr_Multi", "RecursiveListOfDouble",
  "ListOfPhysicalNames", "ColorExpr", "ListOfColor",
  "RecursiveListOfColor", "StringExprVar", "StringExpr", "@16",
  "NameStruct_Arg", "Str_BracedRecursiveListOfStringExprVar",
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
      93,   123,   125,    46,    35,   126,   510,    44
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint16 yyr1[] =
{
       0,   278,   279,   279,   280,   280,   281,   281,   281,   281,
     281,   281,   281,   281,   281,   281,   281,   281,   281,   281,
     281,   281,   281,   281,   281,   281,   281,   281,   281,   281,
     282,   282,   283,   283,   283,   283,   283,   283,   283,   283,
     284,   284,   284,   284,   285,   285,   285,   285,   285,   285,
     285,   286,   286,   287,   287,   289,   290,   288,   291,   291,
     293,   292,   294,   294,   296,   295,   297,   297,   299,   298,
     300,   300,   300,   300,   300,   301,   301,   302,   302,   303,
     303,   304,   304,   304,   304,   304,   304,   305,   305,   305,
     305,   305,   305,   305,   305,   305,   305,   305,   305,   305,
     305,   305,   305,   305,   305,   305,   305,   305,   305,   305,
     305,   305,   305,   305,   305,   305,   305,   305,   305,   305,
     305,   305,   306,   306,   307,   307,   307,   308,   307,   309,
     307,   307,   310,   307,   311,   311,   312,   312,   312,   313,
     313,   314,   314,   315,   315,   316,   316,   316,   316,   316,
     316,   316,   316,   317,   317,   318,   318,   319,   319,   319,
     319,   319,   320,   320,   320,   321,   321,   321,   321,   322,
     322,   323,   323,   324,   324,   324,   324,   324,   324,   324,
     324,   324,   324,   324,   324,   324,   324,   324,   324,   324,
     324,   324,   324,   324,   324,   324,   324,   324,   324,   324,
     324,   324,   324,   324,   324,   324,   324,   324,   324,   325,
     324,   326,   326,   326,   326,   326,   327,   327,   327,   327,
     328,   328,   328,   329,   329,   329,   329,   330,   330,   330,
     330,   330,   330,   330,   330,   330,   330,   330,   331,   331,
     332,   332,   332,   332,   332,   332,   332,   332,   333,   333,
     333,   333,   333,   333,   333,   333,   334,   334,   335,   336,
     336,   336,   336,   336,   336,   336,   336,   337,   337,   337,
     337,   337,   337,   337,   337,   337,   337,   337,   337,   337,
     337,   337,   337,   337,   337,   337,   337,   337,   337,   337,
     337,   337,   337,   337,   337,   337,   337,   337,   338,   339,
     339,   339,   339,   339,   339,   339,   339,   339,   339,   339,
     339,   339,   339,   340,   340,   340,   341,   340,   342,   340,
     343,   340,   344,   340,   340,   340,   340,   340,   340,   340,
     345,   345,   345,   346,   346,   347,   347,   347,   347,   347,
     347,   347,   347,   347,   347,   347,   348,   348,   348,   348,
     348,   349,   349,   349,   349,   349,   350,   350,   350,   350,
     350,   350,   350,   351,   352,   352,   353,   353,   354,   354,
     355,   355,   356,   356,   357,   357,   357,   357,   357,   357,
     357,   357,   357,   357,   357,   357,   357,   357,   357,   357,
     357,   357,   357,   357,   357,   357,   357,   357,   357,   357,
     357,   357,   358,   358,   358,   358,   358,   358,   358,   358,
     358,   358,   359,   359,   359,   360,   360,   360,   360,   361,
     361,   361,   361,   361,   361,   361,   361,   361,   361,   361,
     361,   361,   361,   361,   361,   361,   361,   361,   361,   361,
     361,   361,   361,   361,   361,   361,   361,   361,   361,   361,
     361,   361,   361,   361,   361,   361,   361,   361,   361,   361,
     361,   361,   361,   361,   361,   361,   361,   361,   361,   362,
     362,   362,   362,   362,   362,   362,   362,   362,   362,   362,
     363,   362,   362,   362,   362,   362,   362,   362,   362,   362,
     362,   362,   362,   362,   362,   362,   362,   362,   362,   362,
     362,   362,   362,   362,   362,   362,   362,   362,   362,   362,
     362,   362,   362,   362,   362,   362,   362,   364,   364,   365,
     365,   367,   366,   368,   368,   369,   369,   370,   370,   371,
     371,   371,   371,   371,   372,   372,   372,   372,   373,   373,
     374,   374,   374,   374,   374,   374,   375,   375,   375,   376,
     376,   376,   377,   377,   377,   377,   377,   377,   377,   377,
     377,   377,   377,   377,   377,   377,   377,   377,   377,   377,
     377,   377,   377,   377,   377,   377,   377,   377,   377,   377,
     377,   377,   377,   377,   377,   377,   377,   377,   377,   377,
     377,   377,   378,   378,   378,   378,   379,   379,   380,   380,
     380,   380,   381,   381,   382,   382,   383,   383,   383,   383,
     383,   383,   383,   383,   383,   383,   383,   384,   384,   384,
     384,   384,   384,   384,   384,   384,   384,   384,   384,   384,
     384,   384,   384,   384,   384,   384,   384,   384,   384,   384,
     384,   384,   384,   384,   384,   384,   384,   385,   384,   384,
     386,   386,   387,   388,   388,   389,   390,   390,   390,   390,
     391,   391,   391,   392,   392,   392,   393,   393,   393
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
       0,    15,     0,     7,     9,     9,     2,     3,    10,    13,
       0,     5,     5,     1,     2,     5,     7,     2,     2,     3,
       2,     3,     2,     3,     9,     6,     1,     1,     1,     1,
       1,     0,     2,     3,     3,     4,     9,     4,     7,     9,
       6,     8,    10,    14,     0,     3,     0,     1,     0,     2,
       0,     2,     0,     2,     5,     6,     7,     6,     5,     6,
       3,     8,     6,     8,     8,     5,     4,     6,    11,    11,
      18,    18,    12,    12,    12,    10,     4,     4,     4,     4,
       4,     6,     2,     3,     6,     8,     5,     5,     8,     8,
      10,     2,     1,     1,     1,     2,     5,     7,    10,     1,
       3,     2,     2,     2,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     5,     4,     4,     4,     4,     4,     4,     4,
       4,     4,     4,     4,     6,     4,     4,     4,     4,     4,
       4,     4,     4,     6,     6,     6,     4,     6,     6,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       0,     6,     1,     4,     6,     1,     4,     4,     4,     6,
       5,     7,     8,    10,     4,     4,     6,     4,     3,     2,
       5,     5,     3,     5,     6,     8,     6,     8,     6,     4,
       7,     6,     6,     6,     4,     6,     4,     0,     2,     0,
       2,     0,     7,     1,     3,     1,     2,     0,     3,     1,
       2,     2,     3,     3,    11,     9,     7,     7,     1,     3,
       1,     1,     2,     3,     4,     5,     2,     3,     4,     1,
       3,     1,     2,     3,     3,     5,     4,     4,     2,     4,
       2,     3,     5,     3,     4,     5,     5,     5,     5,     6,
      11,    11,     9,    10,     5,     1,     1,     1,     3,     5,
       7,     4,     4,     4,     6,     6,     8,     8,     4,    14,
       4,     4,     1,     1,     3,     3,     1,     3,     9,     7,
       1,     5,     3,     6,     1,     3,     1,     1,     4,     4,
       3,     5,     6,     8,     6,     4,     5,     1,     4,     1,
       1,     1,     1,     4,     6,     4,     6,     5,     7,     4,
       4,     4,     8,     4,     4,     4,     4,     8,     8,     6,
       4,     6,     4,     1,     1,     4,     4,     0,     6,     4,
       2,     4,     4,     1,     1,     3,     1,     1,     3,     3,
       3,     5,     7,     5,     5,     8,     1,     1,     4
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       0,     0,     0,     2,     3,     1,   666,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   211,     0,     0,   212,     0,     0,   213,     0,   214,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   346,   347,   348,
     349,   350,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   303,     0,     0,   311,
     312,     0,     0,     0,   306,     0,     0,     0,     0,     0,
       0,   412,   413,   414,     0,     0,     0,     5,     6,     7,
       8,    10,     0,    11,    13,    15,    16,    17,    28,    27,
      26,    19,     0,    21,    23,    24,    25,     0,    29,     0,
     667,     0,   240,     0,     0,     0,     0,     0,     0,   280,
       0,   282,   283,   278,   279,     0,   285,     0,   288,   240,
     240,   290,   291,   292,   293,   124,   134,   666,   527,   523,
      77,    78,     0,   211,   212,   213,   214,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,   295,     0,   223,   224,   225,     0,     0,     0,
       0,   469,   470,   472,   473,   471,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   477,   478,   479,     0,
       0,     0,   211,   216,   217,   218,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   474,   475,   476,     0,     0,     0,     0,     0,     0,
       0,     0,   575,   576,     0,   577,   540,   419,   482,   485,
     326,   541,   523,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   240,   209,   216,   217,     0,   218,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   529,     0,     0,   240,     0,
       0,     0,     0,     0,     0,     0,     0,   666,     0,     0,
     240,     0,     0,   402,     0,   411,   240,   240,   240,     0,
       0,   220,   221,     0,     0,   551,     0,     0,   549,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   666,     0,     0,   600,     0,     0,     0,     0,   275,
       0,     0,     0,   523,   277,     0,   617,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     619,     0,   643,   644,   621,   622,     0,     0,     0,     0,
       0,     0,   620,     0,     0,     0,     0,   304,   305,     0,
     240,     0,   240,     0,     0,     0,   272,     0,    12,    14,
      18,    20,     0,   240,    22,   415,     0,     0,    89,     0,
      70,     0,     0,    74,    73,    72,    71,    76,    75,    77,
      78,     0,     0,     0,     0,     0,     0,     0,   606,   523,
       0,   239,     0,   238,     0,   190,     0,     0,   606,   607,
       0,     0,     0,   656,     0,   657,   607,     0,     0,     0,
       0,   122,   122,     0,   521,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   592,   593,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    77,    78,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   240,     0,     0,   558,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   422,     0,   421,   552,   423,     0,   542,     0,
       0,   523,     0,   560,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    77,    78,     0,   499,
       0,     0,     0,     0,     0,     0,     0,   327,     0,   368,
     368,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   240,     0,   240,   240,     0,   531,   530,
       0,     0,     0,     0,   240,   240,     0,     0,     0,     0,
     322,     0,   240,     0,     0,     0,   370,     0,     0,     0,
       0,     0,     0,   240,   255,     0,     0,   253,   403,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   380,   274,     0,     0,     0,     0,
       0,     0,     0,   240,     0,     0,     0,     0,     0,   421,
     276,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   308,   307,
       0,   260,     0,     0,   262,     0,     0,     0,   240,     0,
       0,     0,   351,     0,     0,     0,     0,     0,     0,     0,
       0,    81,    84,    82,    83,    85,    86,     0,     0,     0,
       0,    93,    79,    80,     0,     0,     0,   271,    44,   267,
       0,     0,     0,     0,     0,   234,     0,     0,     0,     0,
       0,   241,     0,     0,   191,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   289,     0,     0,     0,   123,     0,     0,     0,
     525,     0,     0,   524,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   357,     0,     0,     0,     0,   215,     0,     0,
       0,     0,     0,     0,   397,   398,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   523,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   480,   498,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   561,   563,     0,     0,     0,     0,
       0,     0,   517,     0,   420,   543,     0,     0,     0,     0,
     554,     0,   439,   438,   437,   436,   432,   433,   440,   441,
     435,   434,   425,   424,     0,   426,   553,   427,   430,   428,
     429,   431,   524,     0,     0,   502,     0,   578,     0,     0,
       0,     0,     0,     0,     0,     0,   366,     0,   368,     0,
       0,     0,     0,     0,   400,     0,     0,     0,     0,     0,
     399,     0,   240,     0,     0,     0,     0,     0,   533,   532,
       0,     0,     0,     0,     0,     0,     0,   316,     0,     0,
       0,     0,     0,   386,     0,     0,     0,   254,     0,     0,
       0,   248,     0,     0,     0,     0,     0,     0,     0,   396,
     420,   550,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   309,   310,     0,
     426,   524,   502,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   647,     0,     0,     0,   519,     0,     0,   259,   263,
     261,   265,     0,     0,   668,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   100,     0,     0,   420,     0,     0,
       0,    70,     0,     0,    92,     0,    70,    71,     0,     0,
       0,   524,     0,     0,   502,     0,     0,     0,   209,     0,
       0,     0,   663,    32,    30,    31,     0,     0,     0,     0,
       0,   610,    34,     0,    33,     0,     0,   268,   658,   659,
       0,   660,   610,     0,     0,     0,    87,   125,    88,   135,
     526,   528,   141,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   296,   240,   594,
     595,   226,     9,   444,   445,   446,   447,   448,   449,   450,
     451,   452,   466,   443,   453,     0,   455,   456,   457,   458,
     459,   591,   460,   461,   462,     0,     0,     0,     0,     0,
     583,   582,   581,     0,     0,     0,   588,     0,   514,     0,
       0,     0,   516,     0,     0,     0,     0,   139,   497,   557,
     556,   219,     0,     0,     0,     0,     0,     0,   596,     0,
       0,     0,   483,   590,   488,     0,   494,     0,     0,     0,
       0,   544,     0,     0,   495,   564,   559,     0,     0,     0,
       0,   487,   486,    77,    78,   509,     0,     0,     0,     0,
       0,     0,     0,   420,   364,   369,   367,     0,   378,     0,
       0,   162,   163,     0,   219,     0,   420,     0,     0,     0,
       0,     0,   249,     0,   264,   266,     0,     0,     0,   227,
     229,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   333,     0,   313,     0,   240,   240,     0,   371,
     385,     0,     0,     0,     0,   250,     0,     0,   406,     0,
     407,     0,     0,     0,     0,   222,   374,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   256,     0,
       0,     0,     0,     0,     0,     0,   633,     0,   640,   629,
     630,   631,     0,   646,   645,     0,     0,   634,   635,   636,
     642,   650,   649,     0,   153,     0,   623,     0,   625,     0,
       0,     0,   618,     0,     0,   258,     0,     0,     0,     0,
     352,     0,     0,     0,   416,     0,   664,     0,   114,    70,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   108,     0,     0,     0,     0,   615,    55,     0,     0,
       0,    68,     0,    45,    46,    47,    48,    49,    50,     0,
     487,   486,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   609,   608,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   149,     0,     0,
       0,     0,   142,   143,     0,     0,     0,     0,   169,   169,
       0,     0,     0,     0,     0,   165,     0,     0,     0,     0,
       0,     0,   360,     0,     0,     0,     0,   375,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   565,   566,   567,   568,     0,     0,     0,
       0,     0,     0,     0,   562,     0,   574,     0,     0,     0,
     517,   518,     0,   490,     0,     0,   555,   442,   545,   503,
     501,     0,   500,     0,     0,   579,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   377,   379,     0,     0,     0,
       0,     0,   401,     0,     0,     0,    81,     0,   257,     0,
       0,     0,     0,     0,     0,     0,     0,   338,     0,     0,
     337,     0,   340,     0,   342,     0,   330,   334,     0,     0,
       0,     0,     0,   387,     0,     0,   252,   251,   404,     0,
       0,     0,     0,     0,     0,    41,    42,     0,     0,     0,
       0,     0,     0,   601,     0,     0,     0,   299,   503,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     519,   520,   627,     0,   382,     0,     0,   240,   353,     0,
     354,   240,     0,     0,   616,     0,    99,     0,     0,     0,
       0,    97,     0,   604,     0,   112,     0,   104,   106,     0,
       0,     0,    94,     0,     0,     0,     0,     0,    40,   503,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    35,    36,     0,   611,     0,     0,    38,
      37,     0,   611,   661,   284,   358,     0,     0,     0,   126,
     131,     0,     0,     0,   145,   151,   152,   148,   146,   147,
     522,     0,    90,     0,    91,   173,     0,     0,     0,     0,
     174,   193,   194,   171,     0,     0,     0,   175,   204,   195,
     199,   200,   196,     0,   197,   198,   183,     0,     0,   454,
     468,   467,   463,   464,   465,   584,     0,     0,     0,   512,
     513,   515,   140,   481,     0,     0,     0,   569,     0,   597,
     511,   484,   489,     0,     0,   517,   205,   496,    77,    78,
       0,   508,   504,   506,   585,   201,     0,     0,     0,   165,
       0,     0,   376,     0,   164,     0,     0,     0,     0,     0,
       0,   273,     0,     0,     0,     0,   240,   240,     0,     0,
       0,   339,   540,     0,     0,   341,   343,     0,   323,     0,
       0,   317,   232,   233,   202,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   180,     0,   181,     0,
       0,     0,     0,     0,     0,   115,   119,     0,   641,     0,
       0,   639,     0,   651,     0,     0,   154,   155,   648,   624,
     626,     0,     0,     0,     0,   351,   355,   351,     0,   417,
      98,     0,     0,    70,     0,     0,    96,     0,   602,     0,
       0,     0,     0,     0,     0,   654,   653,     0,     0,     0,
       0,     0,   538,     0,     0,    81,   269,   504,   270,     0,
       0,     0,     0,     0,     0,   246,   242,     0,     0,   614,
     612,     0,     0,     0,     0,     0,   127,   132,     0,     0,
       0,   592,   593,   144,   381,   170,   178,   179,   184,     0,
       0,     0,     0,     0,   186,   361,     0,     0,   297,     0,
       0,     0,     0,     0,     0,     0,     0,   491,     0,     0,
       0,   580,   510,     0,     0,   185,     0,   206,   365,     0,
       0,     0,     0,   207,     0,     0,     0,     0,     0,     0,
     537,   536,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   405,   408,   409,
       0,     0,   383,   384,    43,   188,   189,     0,   599,     0,
       0,   301,   300,     0,     0,     0,     0,     0,     0,     0,
       0,   157,   158,   161,   160,   159,     0,   628,     0,   665,
       0,     0,     0,     0,     0,     0,     0,     0,   109,   110,
     605,     0,     0,     0,   101,     0,     0,     0,    51,     0,
       0,     0,     0,     0,    53,     0,   247,   243,   244,   245,
      39,     0,     0,   662,   359,   286,     0,   139,   153,     0,
       0,   150,     0,     0,     0,   172,   203,     0,     0,     0,
       0,     0,   586,   587,     0,     0,     0,     0,     0,   517,
     492,   505,   507,     0,     0,   187,   210,     0,     0,     0,
     372,   372,     0,   120,   121,   240,     0,   230,   231,   325,
     324,     0,   335,     0,     0,     0,     0,   240,     0,   237,
       0,     0,   235,     0,     0,     0,     0,   546,     0,   116,
     118,   117,   632,   638,   637,   156,     0,     0,     0,   356,
       0,     0,   113,   105,   107,     0,    95,   655,   102,   103,
      56,     0,     0,     0,     0,   539,     0,     0,   505,   613,
       0,     0,     0,     0,   129,   652,     0,   136,     0,     0,
       0,     0,   362,   192,     0,     0,   572,     0,     0,     0,
     328,     0,   176,   177,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   535,     0,   345,     0,     0,     0,
       0,   318,     0,   236,   410,     0,   598,   302,     0,   547,
       0,   395,   240,   418,     0,   603,     0,    52,     0,     0,
       0,    69,    54,     0,   287,   128,   133,   139,     0,     0,
     167,   168,   166,     0,     0,     0,   573,   493,     0,     0,
       0,     0,   373,   388,     0,     0,   389,     0,   228,     0,
     336,     0,   331,   332,   314,     0,   240,   182,   548,   298,
     351,   111,     0,     0,     0,     0,     0,     0,   137,   138,
       0,   570,   571,     0,   208,     0,   392,     0,   393,   394,
     534,     0,     0,   320,     0,     0,    60,     0,    66,     0,
       0,   130,     0,   329,     0,     0,   344,   319,   315,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     363,    57,     0,    64,     0,   281,   589,     0,     0,   321,
       0,    58,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    61,    59,     0,    62,     0,   390,   391,     0,
       0,    67,    65,    63
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     2,     3,   127,  1136,   128,   129,  1120,  2027,  2033,
    1433,  1663,  2196,  2300,  1434,  2282,  2314,  1435,  2302,  1436,
    1437,  1667,   472,   639,   640,  1210,  1771,   130,   837,   501,
    2047,  2207,  2048,   502,  1910,  1518,  1471,  1472,  1473,  1627,
    1846,  1847,  1290,  1726,  1717,  1920,   811,   652,   300,   301,
     374,   218,   302,   482,   483,   134,   135,   136,   137,   138,
     139,   140,   303,  1325,  2235,  2279,  1015,  1808,  1321,  1322,
     304,  1099,   305,   144,  1554,  1287,   986,  1022,  2168,   145,
     146,   147,   148,   306,   307,  1237,  1260,  1391,   308,   842,
     309,   841,   504,   668,   345,  1881,   378,  1996,   379,   311,
     609,  1247,   393,  1417,  1654,   493,   488,  1384,  1079,  1706,
    1874,  1875,  1064,   495,   150,   403
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -2051
static const yytype_int16 yypact[] =
{
   14088,    50,    87, 14303, -2051, -2051,   -96,    24,   -42,  -143,
    -132,   -94,    36,   203,   232,   351,   379,    96,    38,    51,
     129,   425,   437,   468,   519,   188,   241,    21,   182,   436,
     182,   264,   339,   361,    77,   383,   428,    78,   435,   439,
     456,   466,   512,   513,   532,   542,   553,   556,   527,   664,
     799,   876,   911,   679,   450,   807,   668,  7764,   675,   693,
     703,   820,   -53,   -58,   436,   409,   611,   686,   848,   -34,
     719,   356,   356,   726,   374,   743,   747, -2051, -2051, -2051,
   -2051, -2051,   760,   531,   924,   928,    18,    69,    54,   766,
     767,   932,   930,    76,  6969,   931,  1039,  1041,  1042,  6969,
    1043,   -76,   -70,   781,    23,    82, -2051,   782,   783, -2051,
   -2051,  5291,  1045,   786, -2051, 14497,   785, 14552,    13,    27,
     436, -2051, -2051, -2051, 12894,   787,  1053, -2051, -2051, -2051,
   -2051, -2051,   789,  1055,  1056, -2051, -2051,  1057, -2051, -2051,
   -2051,  1058,   297,  1060, -2051, -2051, -2051,    43, -2051,  1061,
     793,  6702,    39,   798,  1064, 12894,  6804,  6804,  6804, -2051,
   12894, -2051, -2051, -2051, -2051,  6804, -2051, 12894, -2051, -2051,
   12894, -2051, -2051, -2051, -2051, -2051, -2051,   796,   805,  1065,
   -2051, -2051,  3203, -2051, -2051, -2051, -2051,   806,  3203, 12894,
   12894, 12894,   808, 12894, 12894, 12894,   809, 12894, 12894, 12894,
   12894, 12894, 12894, 12894,  6804, 12894, 12894, 12894, 12894,  6969,
     810, -2051, -2051, 10144, -2051, -2051, -2051,   812,  6969,  8029,
    6804, -2051, -2051, -2051, -2051, -2051,   182,   182,   182,   182,
     182,   182,   182,   182,   182,   182,   182,   182,   182,   182,
     182,   182,   182,   182,   182,   182,   182,   182,   182,   182,
     182,   182,   403,   182,   182,   182,   182,   182,   811,   182,
     182,   813,   436,     3,     3,     3, -2051, -2051, -2051,   815,
     182,   182,    28,   878,   881,   884,   817,   968,   700,   -16,
    8029,   951,   436,   436,     3,   823,   182,   182,   824,   825,
     826, -2051, -2051, -2051, 12894,  8294, 12894, 12894,  8559,    21,
     891,    29, -2051, -2051,   827, -2051,  4067, -2051, -2051, -2051,
   -2051, -2051,   159, 12894, 10144, 10144,   828,   829,  8824,  6969,
    6969,  6969, -2051, -2051, -2051, -2051,   833, -2051,   831,   836,
    9089,   834, 11127,  1100,  8029,   837,    23,   838,   839,   356,
     356,   356, 12894, 12894,   -24, -2051,   268,   356, 11217,   326,
   10144, 10144, 12894,  6969,  6969,  6969,   332,    16,  1105,   843,
   -2051,  1107,  1108, -2051,   845, -2051, -2051, -2051, -2051,   846,
     847, -2051, -2051,   849,  6969, -2051, 12894,  7234, -2051,  1112,
     850,   853,   854,   855,  1119,  1120,   860, 12894,   862, 12894,
   12894,   543, 12894,   861, -2051,   933, 12894, 12894, 12894, -2051,
     182, 12894,  1629,   183, -2051, 12894, -2051,   182,   182,   182,
     864,   870,   871,   182,   182,   182,   182,   182,   182,   182,
   -2051,   182, -2051, -2051, -2051, -2051,   182,   182,   872,   873,
     182,   874, -2051,   877,  1136,  1137,   879, -2051, -2051,  1141,
    1143,  1142,  1144,   882, 16422,  6804, -2051, 10144, -2051, -2051,
   -2051, -2051, 12894, -2051, -2051, -2051,  8029,  8029, -2051,   883,
    3203,   436,  1146, -2051, -2051, -2051, -2051, -2051, -2051, 12894,
   12894,   401,  8029,  1149,   389,   885,  2025,   886,  1152,    70,
     888, -2051,   889, 14689, 12894, -2051,  2160,  -159, -2051,   121,
    -121,   -56,  7961, -2051,   -19, -2051,   134,  8226,  2914,  4468,
    8491,  -206,   160,  1063, -2051,    21,   893, 12894,   901, 16911,
   16936, 16961, 12894, 16986, 17011, 17036, 12894, 17061, 17086, 17111,
   17136, 17161, 17186, 17211,    92, 17236, 17261, 17286,  5648,  1153,
   12894, 10144,  4182, -2051,  -175, 12894,  1160,  1176,   915, 12894,
   12894, 12894, 12894, 12894, 12894, 12894, 12894, 12894, 12894, 12894,
   12894, 12894, 12894, 12894, 12894, 12894, 10144, 12894, 12894, 12894,
   12894, 12894, 12894, 12894, 12894, 10144, 10144,   913, 12894, 12894,
    6804, 12894,  6804,  8029,  6804,  6804,  6804,   914,   918,   929,
     936, -2051, 12894,    68, -2051, 11482, 12894,   937,   938,   939,
      76,   944,  8029,  7499,  8029,   946,  6804,  6804, 10144,    21,
    3203,    21,   935, 10144,   935, -2051,   935, 17311, -2051,   -49,
     926,   108,  1134, -2051,  1210, 12894, 12894, 12894, 12894, 12894,
   12894, 12894, 12894, 12894, 12894, 12894, 12894, 12894, 12894,  9354,
   12894, 12894, 12894, 12894, 12894,    21, 12894, 12894,    66, -2051,
     525, 17336,   -17,   195, 12894, 12894, 12894, -2051,  1212,  1214,
    1214, 11182,   956, 12894, 12894, 12894, 12894,    31, 10144, 10144,
   16450,   957,  1218, -2051,   958, -2051, -2051,  -209, -2051, -2051,
    8756,  9021,   356,   356,    39,    39,  -118, 11217, 11217, 12894,
   11537,   -91, -2051,   255,   273, 17361,  1223,  1225,  1226, 12894,
   12894,  1228, 12894, -2051, -2051, 12894, 11969, -2051, -2051, 10144,
   12244, 12594, 12859, 10144, 10144, 12894,  1229, 17386,   964, 12894,
   10144, 12894, 12894, 12894, -2051, -2051, 12894, 17411, 12894, 17436,
   17461,  1037,  9286, -2051,   969,  4681, 17486, 17511, 12894,   935,
   -2051, 12894,    21, 12894, 12894,    66, 16506,  6804,  6804,  6804,
    6804,  6804,  6804,  6804,  6804,  6804, 12894,  6804,  6804,  6804,
    6804,    19,  3203,  6804,  6804,  6804,    21,    21, -2051, -2051,
   10144, -2051,   967, 12923, -2051,   970, 13064, 12894, -2051,   973,
     333, 17536, 14553,   976,   391, 12894,  1240,   978,  8029, 17561,
   16533, -2051, -2051, -2051, -2051, -2051, -2051,   974,  1243,   265,
    1246, -2051, -2051, -2051, 10144,   218, 12894, -2051, -2051, -2051,
      21, 12894, 12894,    66,   986, -2051,   989,   -48,   436,   409,
     436, -2051,   987, 15088, -2051,    15, 10144,    21, 12894, 12894,
      66,  1251, 10144,  1254, 10144, 12894,  1255,  6804,    21, 11572,
      66, 12894, -2051,   991, 12894,  1257, -2051,    21,  1259,  6804,
   12894,   998,   999, -2051, 12894,  9551,  3203,  1260,  1264,  1265,
   17586,  1266,  1267,  1271, 17611,  1272,  1273,  1274,  1275,  1276,
    1279,  1280, -2051, 12894,  1281,  1282,  1283, -2051, 12894, 17636,
   10144,    55, 10144, 15117, -2051, -2051,  1285,  6583,  6583,  6583,
    6583,  6583,  6583,  6583,  6583,  6583,  6583,  6583,  6583,  9811,
    6583,  6583,  6583,  6583,  1049,   559,  6583,  6583,  6583, 10076,
   10435, 10799, 11159, 11514,  4182,  1044,  1046,    89, 10144, 11786,
   12221,   559, 12571,   559,  1034,  1036,  1047,   145, 10144, 12894,
   12894, 12894, 18411, -2051,   559,  1048, 15146, 15175, 12894, 12894,
   12894,  1050, 12894,  5615, -2051, -2051, 12894,  1051,   200,   559,
     445,  1054,   279,   454,  1307, -2051,    66,   559,  8029,  1059,
    4717,  5148,   591,   511,   643,   643,   546,   546,   546,   546,
     546,   546,   451,   451, 10144,   318, -2051,   318,   318,   935,
     935,   935,  1062, 17661, 16560,   463, 10144, -2051,  1316,  1066,
    1067, 17686, 17711, 17736, 12894,  8029,  1325,  1324,  1214, 10867,
   17761, 15204, 17786, 17811, -2051, 12894,   504,   510, 10144,  1069,
   -2051, 13126, -2051, 13238, 13300,   356, 12894, 12894, -2051, -2051,
    1068,  1072, 11217,  5548,  1183,    53,   356, 13412,  1077,  1079,
    1326, 12894,  1328, -2051, 12894, 17836, 15233, -2051, 16587, 13474,
   16614, -2051,   517,    59,    61,  1083,   538,   545, 15262, -2051,
   -2051, -2051,  2189,   554, 16641, 16668, 12848, 17861,  1329, 17886,
    1350,  1351,  1089, 12894, 13586, 12894, 12894, -2051, -2051,  6583,
     318,  1090,   521,    32,   289,   315,   289,  1097,  1098,  1093,
     559,   559,  1095, 13049,   559,   559,   559,   559, 12894,   559,
    1365, -2051,  1099,  1111,   347,    -6,  1110,   581, -2051, -2051,
   -2051, -2051, 17911, 13648,  1106,  1180,  1378,  1216, 11832,  1116,
    1118,  1384,  8029, 15291, -2051, 12894,  1386,   271,   156,    66,
      26,  3203, 12894,  1387, -2051,   584,  1345,  1346,  8029, 15320,
     174,  1124, 17936, 16695,   402, 12894, 12894,  1131,  1128,  1135,
    1130,  9619, -2051, -2051, -2051, -2051,  6804,   168,  1132, 17961,
   16722,  1139, -2051,   354, -2051,   357, 13223, -2051, -2051, -2051,
    1145, -2051,  1147, 15349, 12894, 13397, -2051,   101, -2051, -2051,
   18411, -2051,   103,  6583, 12894,   559,   356,  8029,  8029,  1397,
    8029,  8029,  8029,  1402,  8029,  8029,  8029,  8029,  8029,  8029,
    8029,  5840,  8029,  8029,  8029,  2233,  1405, -2051,    39,  4182,
   -2051, -2051, -2051, -2051, -2051, -2051, -2051, -2051, -2051, -2051,
   -2051, -2051, -2051, -2051, -2051, 12894, -2051, -2051, -2051, -2051,
   -2051, -2051, -2051, -2051, -2051, 12894, 12894, 12894, 12894, 12894,
   -2051, -2051, -2051,   587, 12894, 12894, -2051, 12894, -2051,  8029,
    6804,  6804, -2051,   594, 15378, 15407, 15436,  1138, -2051, -2051,
   -2051,  1213, 15465, 15494, 15523, 12894, 15552,   596, -2051, 15581,
   12894, 12894, -2051, -2051, -2051,    66, -2051,    66, 12894, 12894,
    1151, -2051,  8029,   182, -2051, -2051, -2051, 12894, 12894,   600,
      66,   -75,  -104, 12894, 12894, -2051,   559,   602,  8029, 10144,
   10144,  1410,  1413,  1414,  5235, -2051, -2051,  1418, -2051,  1419,
    1158, 18411,  1150,  1421, -2051,  1422,  1423,  2256,  1424,  1425,
     604,   539, -2051, 13760, -2051, -2051,   -29, 13571, 13745, -2051,
   -2051, 15610,  -123,   740,  1429, 11929,  1163,  1430,  1168,    30,
      34,   -87, -2051,   -14, -2051,    53,    39,    39,  8029, 18411,
   -2051,  2339,  1166,  1334,  1434, -2051,  1435,  1436, -2051, 12894,
   -2051, 12894,  6804,  1333,  1439, -2051, -2051,  1440,  1442,  1443,
   12894,  1445,  8029,  1446,  8029,  8029,  1450, 13861, -2051,  5212,
    1466,    66, 12894, 12894,    66,    66, -2051, 10144, -2051, -2051,
   -2051, -2051,  6804, -2051, -2051, 12894,  6804, -2051, -2051, -2051,
   -2051, 18411, -2051,  1181,  1173,  6804, -2051,  6804, -2051,    66,
    6804,  1188, -2051,  1182,  1451, -2051,  1187,   436,  1189, 12189,
   -2051,  2445,  1190,  8029, -2051,  1191, -2051, 15639, -2051, -2051,
   12894,  1456,   583, 12894,  1459,  1461,    23,  1463,  1201,  1469,
    2533, -2051,   559,   182,   182,  1470, -2051, -2051,  1211,  1215,
    1208, -2051,  1474, -2051, -2051, -2051, -2051, -2051, -2051,    66,
     146,  1697, 12894, 16749, 17986, 12894,  5907, 12894, 10144,  1219,
     606,  1477,   122,    66, -2051,  1217, 12894,  1478,  1479, 12894,
      66, 12279,  1480,  6104, 12894, 10404,   559,  6172, 12894, 12894,
   12894,  1222,  1221, -2051,  1481, 18011,  1487,    25,  1352,  1352,
    8029,  1489,  1493,  1494,  8029,   -98,  1495,  1496,  1497,  1498,
    1499,  1500, -2051, 12894,  1501,  1511,  1516, -2051,  1522,  1256,
    6583,  6583,  6583,  6583,  6583,  6583,   559, 14087, 14508, 14612,
    1263,   559,   559, -2051, -2051, -2051, -2051,   103,   559,  1403,
    1404,  1407, 15668,  1335, -2051,  3203, -2051, 18036,  6583,  1278,
     -23, 18411,  6583, -2051,  1533,   559, 18411, 18411, -2051,   618,
   -2051,    66, -2051, 18061, 16776, -2051,   559,  1534,   612,   635,
    8029,  8029,  8029,  1537,  1536, -2051, -2051,   223, 12894,  8029,
    8029,  8029, -2051,  1284,  1288,  1543,  1538,  1544, -2051, 12894,
   12894, 12894,  1289,  1290,  1291,  1292,  1296, -2051,  2567,  8029,
   -2051, 12894, -2051,  1546, -2051,  1547,  1417, -2051, 11217,   -61,
    1295,  1297,  1548, -2051, 10144,  1299, -2051, -2051, -2051, 15697,
   15726,   636,  1300, 12894, 12894, -2051, -2051, 16803,  8029,  1562,
    8029,  1566,  1374, -2051, 12894, 12894, 12894, -2051,   619,  1568,
     749,   381,  1298,  5335,  1301, 12894,    22,   559,  1309,   559,
    1303, -2051, -2051,  3203, -2051, 12894,  1311, -2051, -2051,  2623,
   -2051, -2051,  1306,  1578, -2051,  2659, -2051,  1312,  1579,   397,
    2710, -2051,    23, -2051,   639, -2051, 12894, -2051, -2051,   223,
    1140,  1932, -2051,  1320, 12894, 12894,  8029,  1317, -2051,   204,
     610,  1583, 18086,  1586,  1307, 18111,  1321,   646,   647, 18136,
     649,  1589,  1590, -2051, -2051,  6804,  1330,  1595, 18161, -2051,
   -2051, 14646,  1336, -2051, -2051, -2051, 12894,  6369,  6437, 18411,
   -2051,  1594,   182,  8559, -2051, -2051, -2051, 18411, 18411, 18411,
   -2051,   103, -2051,  1596, -2051, -2051,   356,  1598,  1600,  1602,
   -2051, -2051, -2051,  1460,   -46,  1502,  1606, -2051, -2051, -2051,
   -2051, -2051, -2051,  6902, -2051, -2051, -2051,  1608,  1609, -2051,
   -2051, -2051, -2051, -2051, -2051, -2051, 12894, 12894, 12894, -2051,
   -2051, -2051,  1221, -2051,  1343,  1347,  1349, -2051,  1505, -2051,
   -2051, -2051, -2051, 12894,  1353,  1340, -2051, -2051, 12894, 12894,
     559,   -75, -2051, -2051, -2051, -2051,  1354,  1355,  1616,   -98,
    1617, 12894, -2051,  8029, 18411,  1475,  1482,  1024, 10144, 10144,
   12894, -2051,  6437, 15755, 18186,  7166,    39,    39, 12894, 12894,
   12894, -2051,   237,  1356, 18211, -2051, -2051,   909, -2051, 15784,
      -4, -2051, -2051, -2051, -2051,   660, 10144,  1621,  1622,  1623,
   10144, 12894,  2749,  2924,  1626,  1630, -2051,  1631, -2051,  8029,
    7431,   433, 18236, 12894, 12894, -2051, -2051, 10503, -2051,  6804,
   12894, -2051,  6804, 18411, 10768,  3203,  1362, -2051, -2051, -2051,
   -2051,  1373,  1367, 15813, 12894, 14553, -2051, 14553,  8029, -2051,
   -2051,    66,    26,  3203, 12894,  1636, -2051,  1641, -2051,    23,
   16830,  8029,  6804,  1644,   559, -2051,  1375,   559, 12894, 14680,
   14714,   661, -2051, 12894, 12894,  1382, -2051,  1383, -2051,  1414,
    1649,  1650,  1653,  1423,  1654, -2051, -2051,  1655, 12894, -2051,
   -2051, 12894, 12539, 15842,  1656, 12894, -2051, -2051,  1393,  1932,
     662,  4004,  1659, -2051, -2051,   282, -2051, -2051, -2051,  1515,
    1663,  1399,  1400,  1401, -2051, -2051, 12894,  1668, -2051,  6583,
    6583, 14748, 12894, 12894, 12894,  1406,  6583, -2051,  1408, 18261,
   16857, -2051, -2051, 10144, 10144, -2051,  1669, -2051, 18411,  1672,
   12894, 12894,  1409, -2051,   669,   671, 16478,  1673,  1675,  1412,
   -2051, -2051, 12894,  1415,  1416, 15871, 15900, 16884,  1678,  8029,
    1667,  1420,  1426,  1432, 12894,  1679,   672, -2051, -2051, -2051,
     682, 15929, -2051, -2051, -2051, -2051, -2051,  1491, -2051, 12894,
   12894, -2051, -2051, 12629,  9879,  3100,  1684,  1686,  1428,  6583,
     559, 18411, -2051, -2051, -2051, -2051,    22, -2051,  3203, -2051,
   15958,  1433,  1437,  1457,  1687,  1698,  1700,  3531, -2051, -2051,
   -2051,  1455,  1701,   685, -2051,  1724,  1725,   375, 18411, 12894,
   12894,  1462,  8029,   688, 18411, 18286, -2051, -2051, -2051, -2051,
   -2051, 18311, 14782, -2051, -2051, -2051, 15987,  1138,  1173,  8029,
     559, -2051, 12894,  3203,    21, -2051, -2051, 10144, 10144, 12894,
   18336,  1729, -2051, -2051, 12894, 14816, 16016, 14850, 12894,  1340,
   -2051, -2051, -2051,   691,   695, -2051, -2051,  3562,  3624,  8029,
     345,   561, 10144, -2051, -2051,    39,  7696, -2051, -2051, -2051,
   -2051,  1730, -2051,  1465,  8029, 12894, 12894, -2051, 16045, -2051,
    1732,  1733, -2051, 12894, 16074, 16103, 10144, -2051,   699, -2051,
   -2051, -2051, -2051, -2051, -2051, -2051,  1472,  1735,  1471, -2051,
    1737,    23, -2051, -2051, -2051,  1492, -2051, -2051, -2051, -2051,
   -2051, 12894, 14884, 14918,  8029, -2051,  1738, 12894,  1485, -2051,
   12894,  1739,  1486,  1504, -2051, -2051,  4158, -2051,  1490,   706,
     708, 16132, -2051, -2051, 14952, 12894, -2051, 12894, 16161,  1510,
   -2051,  1488, -2051, -2051,   709,  1512,   356,  8029,  1740,  1513,
     356,  1758,   712,  1509, -2051, 12894, -2051,  1759,  1618, 16190,
   16219, 13822,  1519, -2051, -2051,  3721, -2051, -2051,   715, -2051,
    1760, -2051, -2051, -2051,  1767, -2051,  1520, 18411, 12894, 12894,
     716, -2051, 18411, 14986, -2051, -2051, -2051,  1138,  3203,  1514,
   -2051, -2051, -2051, 12894, 16248, 16277, -2051, -2051, 10144,  1786,
     356,   128, -2051, -2051,   356,   136, -2051,  1787, -2051, 16306,
   -2051, 12894, -2051, -2051, -2051,    53, -2051, -2051, -2051, -2051,
   14553, -2051, 12894, 18361, 15020,    71, 12894,  1527, -2051, -2051,
   15054, -2051, -2051,   732, -2051,   163, -2051,   178, -2051, -2051,
   -2051,  3859,   -36, 13934,  1529,   738, -2051, 12894, -2051,  8029,
   16335, -2051, 12894, -2051,   356,   356, -2051, -2051, -2051,    53,
    1788,  1797,  1540, 18386,   744,  1798,  6583,   224,   263,   -10,
   -2051, -2051,  6804, -2051,  1541, -2051, -2051, 12894, 12894, -2051,
     748, -2051,  1545,  8029, 16364, 16393,  1801,  6804,  6804,   752,
    1803,  1808, -2051, -2051,   754, -2051,  1809, -2051, -2051,  1812,
    6804, -2051, -2051, -2051
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -2051, -2051, -2051, -2051,   367, -2051, -2051, -2051, -2051,  -422,
   -2051, -2051, -2051, -2051, -2051, -2051, -2051, -2051, -2051, -2051,
   -2051, -2051,  -779,   -85,  5013,  3578,  -395, -2051,  1322, -2051,
   -2051, -2051, -2051, -2051, -2051, -2019, -2051,   305,   112,  -221,
   -2051,  -178, -2051,    52,   350, -2051,  1827, -2051,   771,   -60,
    1242, -2051,     0,  -662,   -47, -2051, -2051, -2051, -2051, -2051,
   -2051,   713,  1831, -2051, -2051, -2051, -2051, -2051, -1321, -1310,
    1832, -1838,  1834, -2051, -2051, -2051,  -642, -2051,  -243, -2051,
   -2051, -2051, -2051,  2930, -2051, -2051, -1515,   210,  1838, -2051,
     -13, -2051, -2051,   -65, -2051, -2050,  1073, -2051,   -51,  2016,
    3392,   398,  -334,   -15, -2051,   258,   173, -2051, -2051,    -1,
     184, -1799,  -164,  1019, -2051,    -3
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -615
static const yytype_int16 yytable[] =
{
     151,   494,   664,   133,  1589,   330,   344,   346,   987,   349,
    1112,  1587,  1010,  1011,   178,  1764,  1118,  2011,   439,  2012,
     691,  1133,   357,   177,   179,   177,  1844,   391,  2142,  2164,
     177,  1715,   441,   584,   613,   386,  1582,   994,   154,  1364,
    1584,   388,   159,   480,   166,  2004,   672,   673,   384,   455,
     319,  1724,   590,   320,   312,   321,     4,   168,   317,  1921,
     365,  1187,  1314,   317,   835,  1338,   473,  1340,  1005,   155,
     781,   836,   177,   362,   177,   363,   789,  2268,  1922,   800,
    1315,   192,   196,   361,  2200,   318,   395,     5,  1314,   591,
    1127,   312,   782,  1316,  1317,  1318,   312,   871,   635,  1319,
    1320,   394,   872,   783,   784,  1725,  1315,  1467,  1465,   815,
    2050,   324,   435,  1314,   325,   358,   327,   505,   816,  1316,
    1317,  1318,   498,   499,   156,  1319,  1320,   328,  1684,  1468,
     817,  1315,   672,   673,  2256,   157,   335,   672,   673,  1314,
    1469,  1470,  2258,   828,  1316,  1317,  1318,   821,   479,  1573,
    1319,  1320,   481,   489,   489,   489,   822,  1315,   529,  1012,
     467,   468,   496,  1409,   672,   673,   336,   536,   635,  1541,
    1316,  1317,  1318,   158,   364,   152,  1319,  1320,  1427,   153,
     785,   786,   337,   338,   371,  1586,  1016,   372,  2247,   467,
     468,   387,   732,    70,    71,    72,    73,   389,    75,    76,
     373,   489,  1314,   578,   579,   580,   312,   995,    85,   161,
     312,  1811,   823,   322,    91,   312,   312,   489,  1583,  2284,
    1315,   824,  1585,   945,   595,  1116,   672,   673,   872,   359,
    1409,   672,   673,  1316,  1317,  1318,  2277,  1845,   162,  1319,
    1320,   672,   673,   975,   180,   615,   181,   674,  1569,   826,
    1938,   672,   673,  2309,  1258,   979,   125,   125,   827,   125,
     872,   125,  2299,  1588,   125,  1134,  1135,  1389,   648,   649,
     650,  1390,  1111,  1974,   667,   651,   669,   312,  1409,  1587,
     672,   673,   676,   681,   440,   692,   610,   693,   434,   360,
     438,   153,   312,  1078,   392,   312,   611,  1416,   442,   585,
     614,   680,   686,   687,   688,  1365,   125,   160,   125,   167,
     456,   312,   312,   696,   457,   312,   312,   312,   312,   700,
     701,   702,   169,   706,   478,   366,  1188,   312,  1410,  1413,
    1339,   312,  1341,   394,   467,   468,   792,   801,   793,   802,
    1062,  -607,  2269,   803,   193,   197,  1289,   312,   312,   396,
     312,   312,   312,   467,   468,   506,   636,   163,   637,  1222,
     862,   508,   638,   165,  1428,  1429,  1430,  1431,   180,   863,
     181,   312,  1134,  1135,   312,   180,   105,   181,   106,   107,
     108,   109,   110,   672,   673,   164,   114,   115,   818,   117,
     819,   672,   673,   763,   820,   766,   463,   464,   465,   466,
     170,   829,  2264,   819,  1863,   781,   772,   830,  1124,   477,
     467,   468,   917,  1232,   487,   490,   491,  -609,   672,   673,
     467,   468,   827,   467,   468,  1141,   636,   782,   637,  1412,
     838,   171,   638,   672,   673,  1152,  1452,   836,   783,   784,
    2274,  1990,   489,   172,   312,   872,  1432,   467,   468,   180,
     733,   181,   734,   312,   312,  2275,   735,   175,   463,   464,
     465,  1117,   524,   463,   464,   465,   466,   980,   792,   312,
     793,  1884,   872,  1834,   173,  -611,   804,  1251,   538,   672,
     673,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   629,   630,   631,   632,   633,  2165,
    2166,  2297,   843,   634,  2167,   463,   464,   465,   466,  1968,
     176,   463,   464,   465,   466,   785,   786,   324,   672,   673,
     325,   326,   327,   672,   673,   174,  1499,  1018,   312,   467,
     468,   189,   872,   328,   499,   467,   468,   672,   673,   675,
    2298,   183,   934,  1566,   184,  1019,   180,   185,   181,   186,
     872,  1263,  1257,   312,  2159,   214,  1258,   792,   215,   793,
      48,   216,   312,   907,   452,   782,   827,   489,   453,   489,
     312,   489,   489,   496,   217,  1066,   783,   784,   632,   633,
     924,   672,   673,   792,   634,   793,   940,   781,   942,   312,
     312,   312,  1367,   489,   489,   312,   179,   682,   179,   689,
     312,   787,   788,   690,   329,  1095,   190,  1008,  1009,   782,
     872,   340,   341,   669,  1885,   792,  1001,   793,  1003,  1004,
     783,   784,  1457,   342,  1387,  1458,   312,   343,   191,   340,
     341,   872,   972,   776,   872,  1017,   782,   463,   464,   465,
     466,   342,   353,  2130,   354,   348,  1029,   783,   784,   792,
     194,   793,  2131,   785,   786,   312,   312,   792,   872,   793,
     794,   467,   468,  1101,  1590,  1591,   467,   468,  1102,  1442,
     565,  1363,   566,  -610,   481,   481,  1054,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   628,
     731,   630,   631,   632,   633,   195,   312,   785,   786,   634,
     312,   312,   198,   769,  1113,  1991,   199,   312,   731,   630,
     631,   632,   633,  1254,  1415,  2169,  2170,   634,  1255,   331,
    2167,  1093,   332,   200,   785,   786,  1261,   467,   468,  1061,
    1273,   872,  1274,   201,   496,   489,   496,   489,   489,   489,
     489,   489,   489,  1085,   489,   489,   489,   489,  1080,  1129,
     489,   489,   489,   179,  1086,  1836,  1837,   312,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,   941,   132,   312,  1298,   634,  1783,   202,
     203,   872,  1299,  1647,  1648,   467,   468,   872,  1362,  1337,
    1363,   312,   209,   792,   872,   793,   976,  1121,   208,   204,
     187,   627,   628,   731,   630,   631,   632,   633,   588,   205,
    1343,   589,   634,   312,  1138,   872,   721,  1344,   153,   312,
     206,   312,   872,   207,   496,  1150,  1347,   792,   911,   793,
     913,   872,   915,   916,  1157,   323,   489,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,  1393,   937,   938,  1422,   634,   872,  1506,
    1529,   872,  1530,  1574,   872,  1575,  1513,   312,  1524,   312,
    1864,   872,  1538,  1525,  1546,  1539,  1565,   872,  1682,   872,
    1871,   872,   211,   872,  1776,  1768,  1833,  1769,  1834,   872,
    1275,   443,   621,   622,   623,   624,   625,   626,   627,   628,
     731,   630,   631,   632,   633,   312,  1567,  1777,  1819,   634,
     210,  1868,   872,  1820,  2262,   312,  1869,   212,  1891,  1892,
     219,  1894,   475,   872,  1525,  1081,   872,   475,   475,   475,
     312,   316,  1975,  2031,  2051,   220,   475,   872,  2032,  2052,
    1306,  2080,   313,  2081,  2100,   312,   872,  1312,   872,   872,
     213,  1323,  1587,   333,  2101,  1303,   334,  2127,  2289,   872,
    2136,   312,   827,  2160,   314,  2137,  1618,  2161,   872,  1619,
    1620,  2189,   872,   312,   315,   475,   872,  1275,  2210,  1587,
    2211,  2219,   312,   872,  2227,   872,  2032,  2238,  2245,   872,
     339,   475,   872,  2032,  1630,   312,  1065,   347,  1067,  1068,
    1069,  1070,  1071,  1072,  2273,  1074,  1075,  1076,  1077,   872,
    2281,  1082,  1083,  1084,   350,  2137,  2294,  1649,   351,  1165,
    2306,  2032,  1411,  1414,  2316,  2307,  2319,   352,  1952,  2032,
    1953,  2320,  1971,   577,  1972,   355,   356,   367,   368,  1275,
     369,   370,   380,   381,  1669,   382,   383,   385,   390,   397,
     398,   404,   436,   593,   594,   405,   445,   615,  1686,   446,
     447,   448,   449,   450,   451,  1692,   454,   458,   459,   484,
     485,   153,   503,   507,   505,   512,   516,   530,   573,   587,
     576,  -212,  1653,   535,  -213,  1148,   581,  -214,   586,   592,
     596,   599,   600,   601,   612,   644,   645,  1159,   453,   312,
     653,  1477,   654,   655,   661,   658,  1248,  1418,   663,   665,
     666,   694,   695,   697,   698,   312,   699,   703,   704,   709,
     705,   710,   711,   712,   713,   714,   715,   716,   312,   718,
     310,   740,   723,   489,  1963,  1964,   724,   741,   742,   753,
     754,   756,   758,   759,   177,   406,   757,   761,   764,   767,
     760,   762,   765,   778,   775,   791,   796,   798,   799,   152,
     868,   805,  1292,   840,   312,   312,   874,   312,   312,   312,
     844,   312,   312,   312,   312,   312,   312,   312,   846,   312,
     312,   312,   875,   876,   908,   918,  1540,  1542,   481,   919,
     407,   408,   409,   410,   411,   412,   413,   414,   415,   946,
     920,   634,   948,   416,   417,   418,   419,   921,   928,   929,
     930,   420,   421,   422,   423,   932,   475,   936,   949,   984,
     424,   985,   425,   989,  1000,   999,   312,   489,   489,  1002,
    1021,  1023,   777,  1024,  1027,  1039,  1041,  1052,   426,  1088,
    1055,   427,  1090,  1094,  1100,   183,  1104,  1109,   184,  1105,
    1110,   185,  1114,   186,   812,  1125,  1126,  1142,  1131,   312,
    1144,  1147,  1154,  1156,    48,  1158,  1161,  1166,  1162,   812,
     812,  1167,  1168,  1170,  1171,   312,   312,   312,  1172,  1174,
    1175,  1176,  1177,  1178,  1419,   461,  1179,  1180,  1182,  1183,
    1184,  1192,   537,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   870,   630,   631,   632,
     633,  1229,  1220,  1230,  1262,   634,  1221,   792,  1867,   793,
    1239,  1245,  1256,  1278,  1231,   312,   481,   481,  1250,  1286,
    1288,  1266,  1313,  1328,  1330,  1270,  1352,  1279,  1280,   489,
    1309,   475,  1301,   475,  1310,   475,   475,   475,  1326,   312,
    1327,   312,   312,   310,  1342,  1540,  1542,  1354,  1355,   428,
     429,   430,  1356,  1361,   312,  1370,  1371,   475,   475,   489,
    1372,   431,  1375,   489,  1383,   432,  1385,   433,   125,  1386,
    1392,  1396,   489,  1397,   489,  1398,  1399,   489,  1402,  1403,
    1404,   647,  1408,  1421,  1451,  1423,  1424,  1439,  1445,  1446,
     312,  1448,  1447,   657,  1480,  1453,  1456,   662,   792,  1484,
     793,  1872,  1498,   394,  1461,  1517,  -215,  1550,  1460,  1533,
    1551,  1552,   812,  2173,  1555,  1556,  1557,  1558,  1559,  1560,
    1561,  1563,  1564,  1576,  1579,  1581,  1580,  1594,   489,  1595,
    1596,  1597,  1598,   312,  1602,   312,  1603,  1604,  1605,  1606,
    1626,   812,  1608,  1610,  1613,  1625,  1632,  1634,  1635,  1633,
    1637,  1641,  1646,  1643,   312,  1651,  2014,   812,  1652,  1655,
    1656,   812,   812,   812,  1616,  1657,  1662,   312,  1664,  1666,
    1668,   312,  1665,  1683,  1689,  1690,  1694,  1712,  1511,  1512,
    1687,  1681,  1710,  1714,  1716,  1720,  1876,  1876,  1711,  1721,
    1722,  1727,  1728,  1729,  1730,  1731,  1732,  1734,   475,   475,
     475,   475,   475,   475,   475,   475,   475,  1735,   475,   475,
     475,   475,  1736,  1810,   475,   475,   475,  1737,  1738,   773,
     774,  1749,  1754,  1755,   812,  2020,  1756,   812,  1758,  1766,
    1775,  1781,  1782,   812,  1791,   790,  1762,   312,   312,   312,
    1790,  1792,  1805,  1806,  1814,  1788,   312,   312,   312,  1789,
    1796,  1797,  1798,  1799,  1865,  1800,  1807,  1812,  1826,  1813,
    1816,  1821,  1828,  1829,  1835,  1839,   312,  1849,  1842,  1128,
    1390,  1130,  1854,  1858,  1859,  1861,  1862,  1878,  1883,  1886,
    1855,   312,  1888,  1890,  1857,  1895,  1896,  1898,   475,  1899,
    1601,  1908,  1914,  1902,  1916,   312,  1917,   312,  1918,  1919,
     475,  1923,  1924,  1927,  1932,  1928,  1935,  1258,  1933,  1248,
    1934,  1937,  1945,  1947,  1950,  1943,  1944,  1977,  1978,  1979,
    1622,  1951,  1984,  1969,  1624,   730,  1985,  1986,  1700,  2006,
    1705,  2007,  2018,  1628,  2008,  1629,   914,  2019,  1631,   394,
    2024,  1915,   827,  -614,  -612,  2036,  2037,   496,   496,  2038,
    2039,  2040,  2045,   312,  2049,   647,  2054,   935,  2055,  2056,
    2057,  2058,  2059,  2061,  2094,  2075,  2070,  2068,  2076,  2083,
    2079,  2084,   489,  2085,  2092,  2099,  1942,  2087,  2088,  2103,
    2110,  2095,  2111,  2195,  2121,   312,  2112,  2096,  1759,  1671,
     312,   177,   406,  2097,  2122,  2118,  2123,  2126,  2023,  2119,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,  2125,  2120,
    2128,  2129,   634,  2134,  1617,  2153,  2176,  2177,  2183,  2184,
    2190,  2191,  2192,  2193,  2201,  2204,  2223,   407,   408,   409,
     410,   411,   412,   413,   414,   415,  -613,  2209,  2205,  2218,
     416,   417,   418,   419,  2226,  2230,  2239,  2231,   420,   421,
     422,   423,   812,  2241,   812,   812,  2206,   424,  2217,   425,
     312,  2228,  2249,  2220,  2224,   312,   312,  2194,   812,   312,
    2236,  2242,  2254,  2259,  2290,   426,   481,   481,   427,  2271,
     812,  2280,   183,  2291,  2295,   184,  1852,  2312,   185,  2317,
     186,  2292,  2303,   312,  2318,  2321,  2308,   312,  2322,  1685,
    2265,    48,  1752,  1913,   839,   812,   312,  2143,  2115,  1718,
     131,  1946,   931,  1438,   141,   142,   489,   143,  2171,   489,
    1851,   149,   461,  2003,  1678,  1877,  1149,  2015,     0,     0,
       0,  1106,     0,     0,     0,   312,     0,     0,     0,  1418,
       0,     0,     0,     0,   812,     0,   394,     0,   312,   496,
       0,  1907,     0,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   731,   630,   631,   632,
     633,     0,     0,     0,     0,   634,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   496,   475,     0,     0,
       0,     0,     0,     0,     0,     0,   428,   429,   430,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   431,     0,
       0,     0,   432,     0,   433,   125,   177,   406,     0,     0,
     312,   312,     0,  1897,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   467,   468,     0,     0,  1958,   312,     0,  -608,     0,
    1670,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   407,   408,   409,   410,   411,   412,   413,   414,
     415,   312,     0,     0,     0,   416,   417,   418,   419,     0,
       0,   475,   475,   420,   421,   422,   423,     0,     0,     0,
    1997,     0,   424,     0,   425,     0,     0,  2002,  2005,     0,
       0,  1265,     0,     0,     0,     0,     0,     0,     0,   312,
     426,   797,     0,   427,     0,     0,  2016,   183,     0,     0,
     184,     0,     0,   185,     0,   186,   312,     0,     0,     0,
    2181,  2148,     0,     0,   312,   312,    48,     0,  1285,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   812,     0,   312,   461,     0,   312,
       0,     0,     0,     0,     0,   481,     0,     0,     0,     0,
       0,   312,     0,     0,     0,     0,     0,  1998,     0,     0,
    2000,  2221,     0,   312,     0,  2225,     0,     0,     0,     0,
       0,     0,     0,   475,     0,     0,     0,     0,   394,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   312,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   475,     0,  2240,     0,   475,     0,     0,
       0,   428,   429,   430,     0,  2255,   475,     0,   475,  2257,
       0,   475,     0,   431,   312,     0,   814,   432,  1636,   433,
     125,     0,     0,     0,     0,  1405,     0,     0,     0,     0,
       0,  2116,     0,     0,     0,     0,     0,     0,     0,  2263,
       0,  1425,     0,     0,     0,  1346,     0,     0,     0,     0,
       0,     0,     0,  1872,     0,     0,     0,     0,     0,  2287,
    2288,     0,   475,     0,     0,   312,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2147,     0,     0,   533,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1497,
    1478,  1479,     0,  1481,  1482,  1483,     0,  1485,  1486,  1487,
    1488,  1489,  1490,  1491,     0,  1494,  1495,  1496,     0,     0,
       0,     0,  1562,     0,     0,     0,   312,     0,     0,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   628,   731,   630,   631,   632,   633,     0,     0,   489,
       0,   634,     0,     0,     0,     0,     0,     0,     0,     0,
     312,     0,  1510,     0,   489,   489,     0,     0,     0,     0,
       0,   605,     0,     0,   533,     0,     0,   489,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     533,   533,     0,     0,     0,  1534,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1593,     0,     0,     0,     0,
       0,  1547,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   533,   533,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2248,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   533,     0,     0,     0,     0,     0,     0,
       0,  1592,     0,     0,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,   731,   630,   631,
     632,   633,     0,     0,     0,  1609,   634,  1611,  1612,     0,
       0,   475,   475,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   731,   630,   631,   632,
     633,  1640,     0,     0,     0,   634,   475,     0,     0,     0,
       0,     0,     0,   533,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1642,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   628,
     731,   630,   631,   632,   633,     0,     0,     0,     0,   634,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1658,
    1704,     0,     0,     0,     0,     0,     0,   605,     0,     0,
    2301,     0,     0,  1719,     0,     0,     0,  1723,     0,     0,
       0,     0,     0,     0,     0,  2313,  2315,     0,     0,     0,
       0,     0,   895,  1801,     0,     0,     0,     0,  2323,     0,
       0,   905,   906,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   731,   630,   631,   632,
     633,     0,     0,     0,     0,   634,     0,     0,     0,     0,
     475,     0,     0,   475,   939,     0,     0,     0,     0,   533,
       0,     0,     0,  1778,  1779,  1780,   812,     0,   812,  1856,
       0,     0,  1785,  1786,  1787,     0,     0,     0,     0,     0,
       0,     0,     0,   475,     0,   966,     0,     0,     0,     0,
       0,     0,  1803,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1860,     0,     0,     0,     0,
       0,     0,     0,     0,   533,   533,     0,     0,     0,     0,
     475,  1825,     0,  1827,     0,     0,     0,     0,     0,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   628,   731,   630,   631,   632,   633,     0,     0,     0,
       0,   634,     0,     0,     0,   533,  1866,     0,     0,   533,
     533,     0,     0,     0,     0,     0,   533,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1882,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1982,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1906,     0,     0,     0,     0,   533,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   628,
     731,   630,   631,   632,   633,     0,     0,     0,     0,   634,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     533,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   731,   630,   631,   632,   633,     0,
       0,     0,   533,   634,     0,     0,     0,     0,   533,     0,
     533,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1949,     0,     0,     0,
       0,     0,     0,     0,     0,  1957,     0,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   628,
     731,   630,   631,   632,   633,     0,   966,     0,  1190,   634,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1987,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   731,   630,   631,   632,
     633,     0,     0,     0,   533,   634,     0,     7,     8,     0,
    1983,  2013,     0,     0,   533,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2022,     0,     0,     0,     0,   533,
       0,     0,   812,     0,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,   731,   630,   631,
     632,   633,     0,     0,     0,     0,   634,     0,     0,     0,
     533,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   533,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   731,   630,   631,   632,
     633,   812,     0,     0,   533,   634,     0,     0,     0,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,     0,     0,   812,    45,    46,    47,    48,     0,
       0,   402,  2093,    50,     0,     0,     0,     0,     0,     0,
       0,     0,   806,    58,   444,     0,    61,   807,     0,   808,
     809,     0,   810,   475,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   475,   475,
      82,   476,     0,     0,     0,   486,     0,     0,     0,     0,
     492,   475,     0,     0,     0,     0,     0,   497,     0,     0,
     500,     0,     0,     0,     0,  2135,  2109,     0,     0,   101,
     102,   103,     0,     0,     0,     0,     0,     0,     0,   509,
     510,   511,  2144,   513,   514,   515,     0,   517,   518,   519,
     520,   521,   522,   523,     0,   525,   526,   527,   528,     0,
       0,     0,     0,   532,     0,     0,     0,   533,     0,     0,
       0,     0,  1882,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2178,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,   731,   630,   631,   632,   633,   832,     0,     0,     0,
     634,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1882,   406,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   602,   604,   606,   607,   532,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2222,     0,     0,   641,   532,   532,     0,     0,     0,     0,
       0,     0,     0,   407,   408,   409,   410,   411,   412,   413,
     414,   415,   660,     0,     0,     0,   416,   417,   418,   419,
       0,     0,   670,   671,   420,   421,   422,   423,   671,     0,
     532,   532,   685,   424,     0,   425,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   533,   533,     0,     0,     0,
       0,   426,     0,     0,   427,     0,   707,   532,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   717,     0,   719,
     720,     0,   722,     0,     0,     0,   725,   726,   727,     0,
       0,   729,     0,     0,     0,   736,     0,     0,     0,     0,
       0,     0,  1882,     0,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,   731,   630,   631,
     632,   633,     0,     0,     0,     0,   634,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1882,   532,     0,     0,
       0,     0,   771,   533,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   779,
     780,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   813,     0,     0,     0,     0,     0,
       0,     0,   428,   429,   430,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   431,     0,     0,   845,   432,     0,
     433,     0,   850,     0,     0,     0,   854,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     869,   604,   533,     0,   533,   873,     0,     0,     0,   877,
     878,   879,   880,   881,   882,   883,   884,   885,   886,   887,
     888,   889,   890,   891,   892,   893,   894,   896,   897,   898,
     899,   900,   901,   902,   903,   904,   904,     0,   909,   910,
       0,   912,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   922,     0,     0,   926,   927,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   904,     0,
       0,     0,     0,   532,     0,     0,     0,  2124,     0,     0,
       0,     0,     0,     0,     0,   950,   951,   952,   953,   954,
     955,   956,   957,   958,   959,   960,   961,   962,   963,   965,
     967,   968,   969,   970,   971,     0,   973,   974,  2162,     0,
       0,     0,     0,     0,   981,   982,   983,     0,     0,     0,
       0,     0,     0,   990,   991,   992,   993,     0,   532,   532,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   534,     0,   602,   729,  1013,
     533,     0,     0,     0,     0,     0,     0,     0,     0,  1025,
    1026,     0,  1028,     0,     0,  1030,     0,     0,     0,   532,
    2163,     0,     0,   532,   532,  1038,     0,     0,     0,  1042,
     532,  1044,  1045,  1046,     0,     0,  1047,     0,  1049,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1059,     0,
       0,  1060,     0,   973,   974,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1073,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     532,     0,     0,     0,     0,     0,     0,  1092,     0,     0,
       0,     0,     0,     0,     0,  1103,   642,   643,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1912,
       0,     0,     0,     0,   532,     0,  1119,  2237,     0,     0,
       0,  1122,  1123,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   683,   684,     0,     0,   532,     0,  1139,  1140,
       0,     0,   532,     0,   532,  1146,     0,     0,     0,  1139,
       0,  1153,     0,     0,  1155,     0,     0,     0,     0,     0,
    1160,     0,     0,     0,  1163,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,  1181,     0,     0,     0,   634,  1185,     0,
     965,     0,  1189,     0,   533,   533,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   628,   731,
     630,   631,   632,   633,     0,     0,     0,     0,   634,     0,
       0,     0,   533,     0,     0,     0,   533,     0,   532,   770,
       0,     0,     0,     0,     0,     0,     0,     0,   532,  1234,
    1235,  1236,     0,     0,     0,     0,     0,     0,  1242,  1243,
    1244,     0,  1246,   532,     0,  2276,  1249,     0,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,   731,   630,   631,   632,   633,     0,     0,     0,     0,
     634,     0,     0,     0,   532,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   532,     0,     0,     0,
       0,     0,     0,     0,  1284,     0,     0,     0,     0,  1291,
       0,     0,     0,     0,     0,  1297,     0,     0,   532,     0,
       0,     0,     0,     0,     0,     0,  1307,  1308,     0,     0,
       0,     0,  1311,     0,     0,     0,     0,     0,     0,     0,
       0,  1329,     0,     0,  1331,     0,     0,     0,     0,   533,
     533,     0,     0,     0,     0,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,  1357,     0,  1359,  1360,   634,     0,     0,
       0,     0,     0,     0,     0,   943,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1381,     0,
     533,  2053,   615,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1401,     0,
       0,     0,     0,     0,     0,  1407,     0,     0,     0,     0,
       0,     0,  1420,     0,     0,     0,     0,     0,     0,     0,
     996,   997,   795,     0,     0,  1443,  1444,     0,     0,     0,
       0,   532,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   533,   533,   615,     0,     0,     0,     0,
       0,     0,     0,     0,  1463,     0,     0,     0,     0,     0,
       0,  1032,     0,     0,  1475,  1036,  1037,     0,   533,     0,
       0,     0,  1043,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   731,   630,   631,   632,
     633,     0,   533,     0,     0,   634,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1500,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1501,  1502,  1503,  1504,  1505,
       0,     0,  1087,     0,  1507,  1508,     0,  1509,     0,     0,
       0,   923,     0,     0,     0,  2208,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1522,     0,     0,     0,     0,
    1527,  1528,     0,     0,     0,     0,  1115,     0,  1531,  1532,
     615,     0,     0,     0,     0,     0,     0,  1536,  1537,     0,
       0,     0,     0,  1543,  1544,     0,     0,     0,  1137,   532,
     532,     0,     0,     0,  1143,     0,  1145,     0,   977,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   533,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1578,     0,     0,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,   870,   630,   631,   632,   633,     0,     0,     0,  1599,
     634,  1600,     0,     0,     0,     0,     0,     0,     0,     0,
    1607,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1543,  1544,     0,     0,     0,   532,     0,     0,
    1223,     0,     0,     0,     0,  1623,     0,     0,     0,     0,
    1233,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   629,   630,   631,   632,   633,  1639,
       0,     0,     0,   634,     0,     0,     0,     0,     0,     0,
    1645,     0,     0,  1650,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1269,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1277,     0,
       0,     0,  1672,     0,     0,  1675,   532,  1679,   532,     0,
       0,     0,     0,     0,     0,     0,  1688,     0,     0,  1691,
    1300,  1688,     0,     0,  1697,  1699,     0,     0,  1707,  1708,
    1709,     0,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   731,   630,   631,   632,   633,
       0,     0,     0,  1733,   634,     0,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   628,   870,
     630,   631,   632,   633,     0,     0,     0,     0,   634,     0,
       0,     0,     0,     0,     0,  1193,  1194,  1195,  1196,  1197,
    1198,  1199,  1200,  1201,  1202,  1203,  1204,     0,  1206,  1207,
    1208,  1209,     0,  1211,  1212,  1213,  1214,     0,     0,     0,
       0,     7,     8,     0,     0,     0,     0,     0,  1784,  1226,
       0,  1228,     0,     0,     0,     0,     0,     0,     0,  1793,
    1794,  1795,  1238,     0,     0,     0,     0,     0,     0,  1802,
       0,  1804,     0,     0,     0,     0,  1252,  1253,  1809,     0,
       0,     0,     0,  1450,   532,  1264,     0,     0,     0,     0,
       0,     0,     0,  1822,  1823,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1830,  1831,  1832,     0,     0,     0,
       0,     0,     0,     0,     0,  1843,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1853,     0,     0,     0,     0,
       0,     0,     0,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,  1870,     0,     0,    45,
      46,    47,    48,     0,  1879,  1880,     0,    50,     0,     0,
       0,     0,     0,     0,     0,     0,   806,    58,     0,     0,
      61,   807,     0,   808,   809,     0,   810,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1903,     0,     0,     0,
       0,     0,     0,  1911,    82,     0,     0,     0,     0,     0,
       0,     0,  1366,  1368,  1369,     0,     0,     0,  1373,  1374,
       0,     0,  1377,  1378,  1379,  1380,     0,  1382,     0,     0,
       0,     0,  1388,   101,   102,   103,     0,     0,     0,     0,
       0,  1548,  1549,     0,     0,     0,  1929,  1930,  1931,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1056,
       0,     0,     0,  1936,     0,     0,     0,     0,  1939,  1940,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1948,     0,     0,     0,     0,     0,     0,   532,   532,
    1956,     0,     0,     0,     0,  1267,     0,     0,  1965,  1966,
    1967,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     833,  1474,     0,  1476,     0,     0,   532,     0,     0,     0,
     532,  1981,     0,     0,     0,     0,     0,     0,     0,  1621,
       0,     0,     0,  1939,  1940,     0,     0,  1995,     0,     0,
    1999,     0,     0,     0,  2001,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2010,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2017,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2028,     0,
       0,     0,     0,  2034,  2035,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2041,     0,
       0,  2042,  2041,     0,     0,  2046,     0,     0,  1677,     0,
    1680,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1545,     0,  2060,     0,     0,     0,
       0,     0,  2065,  2066,  2067,     0,     0,     0,     0,     0,
       0,     0,     0,   532,   532,     0,     0,     0,     0,     0,
    2077,  2078,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  2086,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2098,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2104,
    2105,     0,     0,   729,   532,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2132,
    2133,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   731,   630,   631,   632,   633,     0,
       0,     0,  2146,   634,     0,     0,  1815,   532,   532,  2151,
       0,     0,     0,     0,  2154,     0,     0,     0,  2158,     0,
    1659,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   532,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2179,  2180,     0,     0,     0,
       0,     0,     0,  2185,     0,     0,   532,     0,     0,     0,
       0,   182,     0,   188,  1701,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2197,     0,     0,     0,     0,     0,  2202,     0,     0,
    2203,     0,     0,     0,     0,     0,     0,     0,  1739,  1740,
    1741,  1742,  1743,  1744,  1745,  2214,     0,  2215,     0,  1750,
    1751,     0,     0,     0,     0,     0,  1753,     0,     0,     0,
       0,     0,     0,     0,     0,  2229,  1761,     0,     0,     0,
    1765,     0,     0,  1767,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1774,     0,     0,     0,  2243,  2244,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2250,     0,     0,     0,     0,   532,     0,
       0,     0,     0,     0,     0,     0,  1268,     0,     0,     0,
       0,  2261,     0,     0,   474,     0,     0,     0,     0,     0,
       0,     0,  2034,     0,     0,     0,  2270,     0,     0,     0,
    1954,  1955,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2283,     0,  1838,
       0,  1841,  2286,     0,     0,  1848,     0,  1850,  1976,     0,
       0,     0,  1980,     0,     0,     0,     0,     0,     0,     0,
    1615,     0,     0,     0,     0,     0,     0,  2304,  2305,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1873,   539,
     540,   541,   542,   543,   544,   545,   546,   547,   548,   549,
     550,   551,   552,   553,   554,   555,   556,   557,   558,   559,
     560,   561,   562,   563,   564,   567,   568,   569,   570,   571,
     572,     0,   574,   575,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   582,   583,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   221,   177,     0,   399,     0,   597,
     598,   222,   223,   224,     0,     0,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   242,   400,   244,   245,   246,   247,   248,
     249,   250,   251,     0,     0,  2073,  2074,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1941,     0,
     257,   258,   259,   260,     0,     0,     0,     0,   261,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   266,   267,   268,     0,     0,     0,
       0,     0,     0,     0,  1553,     0,  2108,   270,    27,     0,
     271,     0,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   731,   630,   631,   632,   633,
       0,     0,     0,   728,   634,     0,     0,     0,     0,     0,
     737,   738,   739,     0,     0,     0,   743,   744,   745,   746,
     747,   748,   749,     0,   750,     0,     0,     0,     0,   751,
     752,     0,     0,   755,     0,     0,     0,     0,     0,  2149,
    2150,     0,  2025,     0,     0,  2026,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   628,   731,
     630,   631,   632,   633,  2172,     0,     0,     0,   634,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   628,   731,   630,   631,   632,   633,     0,  2188,     0,
       0,   634,     0,     0,     0,     0,     0,  2062,  2063,   285,
       0,     0,     0,   286,  2069,     0,     0,     0,     0,   288,
     289,   290,     0,   291,   292,   293,     0,     0,     0,   125,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   294,   401,     0,     0,
       0,     0,     0,   296,     0,     0,     0,     0,   376,     0,
       0,     0,     0,     0,     0,   299,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2113,  2114,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   628,   731,   630,   631,   632,   633,     0,     0,     0,
       0,   634,     0,   792,     0,   793,     0,     0,     0,     0,
    2253,     0,  1840,     0,     0,     0,     0,     0,   221,     6,
     406,     0,     0,   708,   947,   222,   223,   224,  2145,     0,
     225,   226,   227,   228,   229,   230,   231,   232,   233,   234,
     235,   236,   237,   238,   239,   240,   241,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,     0,     0,     0,   407,   408,   409,   410,   411,
     412,   413,   414,   415,   257,   258,   259,   260,   416,   417,
     418,   419,   261,   262,     0,     0,   420,   421,   422,   423,
       0,     0,   263,   264,   265,   424,     0,   425,   266,   267,
     268,     0,     0,   269,     0,     0,     0,     0,     0,     0,
       0,   270,    27,   426,   271,     0,   427,     0,     0,     0,
     272,     0,     0,   273,     0,     0,   274,     0,   275,     0,
       0,     0,     0,     0,     0,    44,     0,     0,     0,   276,
     277,   278,     0,     0,   279,     0,     0,     0,     0,     0,
       0,     0,     0,   280,     0,    59,    60,     0,   281,     0,
     282,     0,     0,   283,     0,     0,     0,     0,     0,    70,
      71,    72,    73,    74,    75,    76,    77,    78,    79,    80,
      81,     0,     0,     0,    85,     0,     0,     0,     0,     0,
      91,     0,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   731,   630,   631,   632,   633,
       0,     0,     0,     0,   634,   284,  1040,     0,     0,     0,
       0,     0,     0,     0,     0,  1006,     0,     0,     0,     0,
       0,     0,     0,   285,   428,   429,   430,   286,   287,     0,
       0,     0,     0,   288,   289,   290,   431,   291,   292,   293,
     432,     0,   433,   125,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2296,     0,     0,     0,     0,     0,
     294,   531,     0,     0,     0,     0,     0,   296,     0,     0,
       0,     0,   376,     0,     0,     0,     0,   608,     0,   299,
       0,     0,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   731,   630,   631,   632,   633,
     221,     6,   406,     0,   634,  1676,     0,   222,   223,   224,
     867,     0,   225,   226,   227,   228,   229,   230,   231,   232,
     233,   234,   235,   236,   237,   238,   239,   240,   241,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,     0,  1259,     0,   407,   408,   409,
     410,   411,   412,   413,   414,   415,   257,   258,   259,   260,
     416,   417,   418,   419,   261,   262,     0,     0,   420,   421,
     422,   423,     0,     0,   263,   264,   265,   424,  1276,   425,
     266,   267,   268,     0,     0,   269,     0,     0,     0,     0,
       0,     0,     0,   270,    27,   426,   271,     0,   427,     0,
       0,     0,   272,     0,     0,   273,     0,     0,   274,     0,
     275,     0,     0,     0,     0,     0,     0,    44,     0,     0,
       0,   276,   277,   278,     0,     0,   279,     0,     0,     0,
       0,     0,     0,     0,     0,   280,     0,    59,    60,     0,
     281,     0,   282,     0,     0,   283,     0,     0,     0,     0,
       0,    70,    71,    72,    73,    74,    75,    76,    77,    78,
      79,    80,    81,     0,     0,     0,    85,     0,     0,     0,
       0,     0,    91,     0,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,   731,   630,   631,
     632,   633,     0,     0,     0,     0,   634,   284,  1492,     0,
       0,     0,     0,     0,     0,     0,     0,  1493,     0,     0,
       0,     0,     0,     0,     0,   285,   428,   429,   430,   286,
     287,     0,     0,     0,     0,   288,   289,   290,   431,   291,
     292,   293,   432,     0,   433,   125,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   294,   531,     0,     0,     0,     0,     0,   296,
    1466,     0,     0,     0,   376,   221,     6,   406,     0,     0,
       0,   299,   222,   223,   224,     0,     0,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   241,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,     0,
       0,     0,  1702,   408,   409,   410,   411,   412,   413,   414,
     415,   257,   258,   259,   260,   416,   417,   418,   419,   261,
     262,     0,     0,   420,   421,   422,   423,     0,     0,   263,
     264,   265,   424,     0,   425,   266,   267,   268,     0,     0,
     269,     0,     0,     0,     0,     0,     0,     0,   270,    27,
     426,   271,     0,   427,     0,     0,  1535,   272,     0,     0,
     273,     0,     0,   274,     0,   275,     0,     0,     0,     0,
       0,     0,    44,     0,     0,     0,   276,   277,   278,     0,
       0,   279,     0,     0,     0,     0,     0,     0,     0,     0,
     280,     0,    59,    60,     0,   281,     0,   282,     0,     0,
     283,     0,     0,     0,     0,     0,    70,    71,    72,    73,
      74,    75,    76,    77,    78,    79,    80,    81,     0,     0,
       0,    85,     0,     0,     0,     0,     0,    91,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,   731,   630,   631,   632,   633,     0,     0,     0,     0,
     634,     0,   284,     0,     0,     0,  1695,     0,     0,     0,
       0,  1696,     0,     0,     0,     0,     0,     0,     0,     0,
     285,   428,   429,   430,   286,   287,     0,     0,     0,     0,
     288,   289,   290,   431,   291,   292,   293,   432,     0,   433,
     125,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   294,   295,     0,
       0,     0,     0,     0,   296,     0,  1660,  1661,     0,   376,
     221,     6,   406,  1703,     0,     0,   299,   222,   223,   224,
       0,     0,   225,   226,   227,   228,   229,   230,   231,   232,
     233,   234,   235,   236,   237,   238,   239,   240,   241,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,     0,     0,     0,   407,   408,   409,
     410,   411,   412,   413,   414,   415,   257,   258,   259,   260,
     416,   417,   418,   419,   261,   262,     0,     0,   420,   421,
     422,   423,     0,     0,   263,   264,   265,   424,     0,   425,
     266,   267,   268,     0,     0,   269,     0,     0,     0,     0,
       0,     0,     0,   270,    27,   426,   271,     0,   427,     0,
       0,     0,   272,  1763,     0,   273,     0,     0,   274,     0,
     275,     0,  1770,     0,     0,     0,     0,    44,     0,     0,
       0,   276,   277,   278,     0,     0,   279,     0,     0,     0,
       0,     0,     0,     0,     0,   280,     0,    59,    60,     0,
     281,     0,   282,     0,     0,   283,     0,     0,     0,     0,
       0,    70,    71,    72,    73,    74,    75,    76,    77,    78,
      79,    80,    81,     0,     0,     0,    85,     0,     0,     0,
       0,     0,    91,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   731,   630,   631,   632,
     633,     0,     0,     0,     0,   634,     0,   284,     0,     0,
       0,  1904,     0,     0,     0,     0,  1905,     0,     0,     0,
       0,     0,     0,     0,     0,   285,   428,   429,   430,   286,
     287,     0,     0,     0,     0,   288,   289,   290,   431,   291,
     292,   293,   432,     0,   433,   125,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   294,   295,     0,     0,     0,     0,     0,   296,
       0,     0,     0,     0,   376,   221,   177,   406,   298,   460,
       0,   299,   222,   223,   224,  1909,     0,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   241,   242,   400,   244,   245,   246,   247,
     248,   249,   250,   251,     0,     0,     0,     0,     0,     0,
       0,     0,   407,   408,   409,   410,   411,   412,   413,   414,
     415,   257,   258,   259,   260,   416,   417,   418,   419,   261,
       0,     0,     0,   420,   421,   422,   423,     0,     0,     0,
       0,     0,   424,     0,   425,   266,   267,   268,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   270,    27,
     426,   271,     0,   427,     0,     0,     0,   183,   177,   406,
     184,     0,     0,   185,     0,   186,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    48,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   628,
     731,   630,   631,   632,   633,     0,     0,   461,     0,   634,
       0,   792,     0,   793,   407,   408,   409,   410,   411,   412,
     413,   414,   415,     0,     0,     0,     0,   416,   417,   418,
     419,     0,     0,     0,     0,   420,   421,   422,   423,     0,
       0,     0,     0,     0,   424,     0,   425,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   426,     0,     0,   427,     0,     0,     0,   183,
       0,     0,   184,   462,     0,   185,     0,   186,     0,     0,
     285,   428,   429,   430,   286,     0,     0,     0,    48,     0,
     288,   289,   290,   431,   291,   292,   293,   432,     0,   433,
     125,     0,   463,   464,   465,   466,     0,     0,     0,   461,
       0,     0,     0,     0,     0,     0,     0,   294,   401,     0,
       0,     0,     0,     0,   296,     0,   467,   468,     0,   469,
       0,   470,   221,     6,   375,   471,   299,     0,     0,   222,
     223,   224,     0,     0,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,     0,     0,     0,     0,
       0,     0,     0,   428,   429,   430,     0,     0,   257,   258,
     259,   260,     0,     0,     0,   431,   261,   262,     0,   432,
       0,   433,   125,     0,     0,     0,   263,   264,   265,     0,
       0,     0,   266,   267,   268,     0,     0,   269,     0,     0,
       0,     0,     0,     0,     0,   270,    27,     0,   271,     0,
       0,     0,     0,     0,   272,     0,     0,   273,     0,     0,
     274,     0,   275,     0,     0,     0,     0,     0,     0,    44,
       0,     0,     0,   276,   277,   278,     0,     0,   279,     0,
       0,     0,     0,     0,     0,     0,     0,   280,     0,    59,
      60,     0,   281,     0,   282,     0,     0,   283,     0,     0,
       0,     0,     0,    70,    71,    72,    73,    74,    75,    76,
      77,    78,    79,    80,    81,     0,     0,     0,    85,     0,
       0,     0,     0,     0,    91,     0,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   628,   731,
     630,   631,   632,   633,     0,     0,     0,     0,   634,   284,
    1925,     0,     0,     0,     0,     0,     0,     0,     0,  1926,
       0,     0,     0,     0,     0,     0,     0,   285,     0,     0,
       0,   286,   287,     0,     0,     0,     0,   288,   289,   290,
       0,   291,   292,   293,     0,     0,     0,   125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,   295,     0,     0,     0,     0,
       0,   296,     0,     0,     0,     0,   376,   221,     6,     0,
     377,     0,   708,   299,   222,   223,   224,     0,     0,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   257,   258,   259,   260,     0,     0,     0,
       0,   261,   262,     0,     0,     0,     0,     0,     0,     0,
       0,   263,   264,   265,     0,     0,     0,   266,   267,   268,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
     270,    27,     0,   271,     0,     0,     0,     0,     0,   272,
       0,     0,   273,     0,     0,   274,     0,   275,     0,     0,
       0,     0,     0,     0,    44,     0,     0,     0,   276,   277,
     278,     0,     0,   279,     0,     0,     0,     0,     0,     0,
       0,     0,   280,     0,    59,    60,     0,   281,     0,   282,
       0,     0,   283,     0,     0,     0,     0,     0,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
       0,     0,     0,    85,     0,     0,     0,     0,     0,    91,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,   284,     0,     0,     0,  1961,     0,
       0,     0,     0,  1962,     0,     0,     0,     0,     0,     0,
       0,     0,   285,     0,     0,     0,   286,   287,     0,     0,
       0,     0,   288,   289,   290,     0,   291,   292,   293,     0,
       0,     0,   125,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   294,
     531,     0,     0,     0,     0,     0,   296,     0,     0,     0,
       0,   376,   221,     6,   375,     0,   608,     0,   299,   222,
     223,   224,     0,     0,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   257,   258,
     259,   260,     0,     0,     0,     0,   261,   262,     0,     0,
       0,     0,     0,     0,     0,     0,   263,   264,   265,     0,
       0,     0,   266,   267,   268,     0,     0,   269,     0,     0,
       0,     0,     0,     0,     0,   270,    27,     0,   271,     0,
       0,     0,     0,     0,   272,     0,     0,   273,     0,     0,
     274,     0,   275,     0,     0,     0,     0,     0,     0,    44,
       0,     0,     0,   276,   277,   278,     0,     0,   279,     0,
       0,     0,     0,     0,     0,     0,     0,   280,     0,    59,
      60,     0,   281,     0,   282,     0,     0,   283,     0,     0,
       0,     0,     0,    70,    71,    72,    73,    74,    75,    76,
      77,    78,    79,    80,    81,     0,     0,     0,    85,     0,
       0,     0,     0,     0,    91,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   284,
       0,     0,     0,  1988,     0,     0,     0,     0,  1989,     0,
       0,     0,     0,     0,     0,     0,     0,   285,     0,     0,
       0,   286,   287,     0,     0,     0,     0,   288,   289,   290,
       0,   291,   292,   293,     0,     0,     0,   125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,   295,     0,     0,     0,     0,
       0,   296,     0,     0,     0,     0,   376,   221,     6,     0,
     933,     0,     0,   299,   222,   223,   224,     0,     0,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   257,   258,   259,   260,     0,     0,     0,
       0,   261,   262,     0,     0,     0,     0,     0,     0,     0,
       0,   263,   264,   265,     0,     0,     0,   266,   267,   268,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
     270,    27,     0,   271,     0,     0,     0,     0,     0,   272,
       0,     0,   273,     0,     0,   274,     0,   275,     0,     0,
       0,     0,     0,     0,    44,     0,     0,     0,   276,   277,
     278,     0,     0,   279,     0,     0,     0,     0,     0,     0,
       0,     0,   280,     0,    59,    60,     0,   281,     0,   282,
       0,     0,   283,     0,     0,     0,     0,     0,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
       0,     0,     0,    85,     0,     0,     0,     0,     0,    91,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,   284,     0,     0,     0,  2174,     0,
       0,     0,     0,  2175,     0,     0,     0,     0,     0,     0,
       0,     0,   285,     0,     0,     0,   286,   287,     0,     0,
       0,     0,   288,   289,   290,     0,   291,   292,   293,     0,
       0,     0,   125,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   294,
     295,     0,     0,     0,     0,     0,   296,     0,     0,     0,
       0,   297,   221,     6,     0,   298,     0,     0,   299,   222,
     223,   224,     0,     0,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   257,   258,
     259,   260,     0,     0,     0,     0,   261,   262,     0,     0,
       0,     0,     0,     0,     0,     0,   263,   264,   265,     0,
       0,     0,   266,   267,   268,     0,     0,   269,     0,     0,
       0,     0,     0,     0,     0,   270,    27,     0,   271,     0,
       0,     0,     0,     0,   272,     0,     0,   273,     0,     0,
     274,     0,   275,     0,     0,     0,     0,     0,     0,    44,
       0,     0,     0,   276,   277,   278,     0,     0,   279,     0,
       0,     0,     0,     0,     0,     0,     0,   280,     0,    59,
      60,     0,   281,     0,   282,     0,     0,   283,     0,     0,
       0,     0,     0,    70,    71,    72,    73,    74,    75,    76,
      77,    78,    79,    80,    81,     0,     0,     0,    85,     0,
       0,     0,     0,     0,    91,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   284,
       0,     0,     0,     0,     0,     0,     0,     0,   825,     0,
       0,     0,     0,     0,     0,     0,     0,   285,     0,     0,
       0,   286,   287,     0,     0,     0,     0,   288,   289,   290,
       0,   291,   292,   293,     0,     0,     0,   125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,   295,     0,     0,     0,     0,
       0,   296,     0,     0,     0,     0,   376,   221,     6,     0,
     298,     0,     0,   299,   222,   223,   224,     0,     0,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   257,   258,   259,   260,     0,     0,     0,
       0,   261,   262,     0,     0,     0,     0,     0,     0,     0,
       0,   263,   264,   265,     0,     0,     0,   266,   267,   268,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
     270,    27,     0,   271,     0,     0,     0,     0,     0,   272,
       0,     0,   273,     0,     0,   274,     0,   275,     0,     0,
       0,     0,     0,     0,    44,     0,     0,     0,   276,   277,
     278,     0,     0,   279,     0,     0,     0,     0,     0,     0,
       0,     0,   280,     0,    59,    60,     0,   281,     0,   282,
       0,     0,   283,     0,     0,     0,     0,     0,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
       0,     0,     0,    85,     0,     0,     0,     0,     0,    91,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,   284,     0,     0,     0,     0,     0,
       0,     0,     0,   831,     0,     0,     0,     0,     0,     0,
       0,     0,   285,     0,     0,     0,   286,   287,     0,     0,
       0,     0,   288,   289,   290,     0,   291,   292,   293,     0,
       0,     0,   125,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   294,
     531,     0,     0,     0,     0,     0,   296,     0,     0,     0,
       0,   376,   221,     6,     0,   603,     0,     0,   299,   222,
     223,   224,     0,     0,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   257,   258,
     259,   260,     0,     0,     0,     0,   261,   262,     0,     0,
       0,     0,     0,     0,     0,     0,   263,   264,   265,     0,
       0,     0,   266,   267,   268,     0,     0,   269,     0,     0,
       0,     0,     0,     0,     0,   270,    27,     0,   271,     0,
       0,     0,     0,     0,   272,     0,     0,   273,     0,     0,
     274,     0,   275,     0,     0,     0,     0,     0,     0,    44,
       0,     0,     0,   276,   277,   278,     0,     0,   279,     0,
       0,     0,     0,     0,     0,     0,     0,   280,     0,    59,
      60,     0,   281,     0,   282,     0,     0,   283,     0,     0,
       0,     0,     0,    70,    71,    72,    73,    74,    75,    76,
      77,    78,    79,    80,    81,     0,     0,     0,    85,     0,
       0,     0,     0,     0,    91,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   284,
       0,     0,     0,     0,     0,     0,     0,     0,   834,     0,
       0,     0,     0,     0,     0,     0,     0,   285,     0,     0,
       0,   286,   287,     0,     0,     0,     0,   288,   289,   290,
       0,   291,   292,   293,     0,     0,     0,   125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,   531,     0,     0,     0,     0,
       0,   296,     0,     0,     0,     0,   376,   221,     6,     0,
       0,   608,     0,   299,   222,   223,   224,     0,     0,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   257,   258,   259,   260,     0,     0,     0,
       0,   261,   262,     0,     0,     0,     0,     0,     0,     0,
       0,   263,   264,   265,     0,     0,     0,   266,   267,   268,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
     270,    27,     0,   271,     0,     0,     0,     0,     0,   272,
       0,     0,   273,     0,     0,   274,     0,   275,     0,     0,
       0,     0,     0,     0,    44,     0,     0,     0,   276,   277,
     278,     0,     0,   279,     0,     0,     0,     0,     0,     0,
       0,     0,   280,     0,    59,    60,     0,   281,     0,   282,
       0,     0,   283,     0,     0,     0,     0,     0,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
       0,     0,     0,    85,     0,     0,     0,     0,     0,    91,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,   284,     0,     0,     0,     0,     0,
       0,     0,     0,  1006,     0,     0,     0,     0,     0,     0,
       0,     0,   285,     0,     0,     0,   286,   287,     0,     0,
       0,     0,   288,   289,   290,     0,   291,   292,   293,     0,
       0,     0,   125,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   294,
     295,     0,     0,     0,     0,     0,   296,     0,     0,     0,
       0,   646,   221,     6,     0,   298,     0,     0,   299,   222,
     223,   224,     0,     0,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   257,   258,
     259,   260,     0,     0,     0,     0,   261,   262,     0,     0,
       0,     0,     0,     0,     0,     0,   263,   264,   265,     0,
       0,     0,   266,   267,   268,     0,     0,   269,     0,     0,
       0,     0,     0,     0,     0,   270,    27,     0,   271,     0,
       0,     0,     0,     0,   272,     0,     0,   273,     0,     0,
     274,     0,   275,     0,     0,     0,     0,     0,     0,    44,
       0,     0,     0,   276,   277,   278,     0,     0,   279,     0,
       0,     0,     0,     0,     0,     0,     0,   280,     0,    59,
      60,     0,   281,     0,   282,     0,     0,   283,     0,     0,
       0,     0,     0,    70,    71,    72,    73,    74,    75,    76,
      77,    78,    79,    80,    81,     0,     0,     0,    85,     0,
       0,     0,     0,     0,    91,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   284,
       0,     0,     0,     0,     0,     0,     0,     0,  1007,     0,
       0,     0,     0,     0,     0,     0,     0,   285,     0,     0,
       0,   286,   287,     0,     0,     0,     0,   288,   289,   290,
       0,   291,   292,   293,     0,     0,     0,   125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,   295,     0,     0,     0,     0,
       0,   296,     0,     0,     0,     0,   656,   221,     6,     0,
     298,     0,     0,   299,   222,   223,   224,     0,     0,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   257,   258,   259,   260,     0,     0,     0,
       0,   261,   262,     0,     0,     0,     0,     0,     0,     0,
       0,   263,   264,   265,     0,     0,     0,   266,   267,   268,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
     270,    27,     0,   271,     0,     0,     0,     0,     0,   272,
       0,     0,   273,     0,     0,   274,     0,   275,     0,     0,
       0,     0,     0,     0,    44,     0,     0,     0,   276,   277,
     278,     0,     0,   279,     0,     0,     0,     0,     0,     0,
       0,     0,   280,     0,    59,    60,     0,   281,     0,   282,
       0,     0,   283,     0,     0,     0,     0,     0,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
       0,     0,     0,    85,     0,     0,     0,     0,     0,    91,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,   284,     0,     0,     0,     0,     0,
       0,     0,     0,  1053,     0,     0,     0,     0,     0,     0,
       0,     0,   285,     0,     0,     0,   286,   287,     0,     0,
       0,     0,   288,   289,   290,     0,   291,   292,   293,     0,
       0,     0,   125,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   294,
     531,     0,     0,     0,     0,     0,   296,     0,     0,     0,
       0,   376,   221,     6,     0,   964,     0,  1449,   299,   222,
     223,   224,     0,     0,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   257,   258,
     259,   260,     0,     0,     0,     0,   261,   262,     0,     0,
       0,     0,     0,     0,     0,     0,   263,   264,   265,     0,
       0,     0,   266,   267,   268,     0,     0,   269,     0,     0,
       0,     0,     0,     0,     0,   270,    27,     0,   271,     0,
       0,     0,     0,     0,   272,     0,     0,   273,     0,     0,
     274,     0,   275,     0,     0,     0,     0,     0,     0,    44,
       0,     0,     0,   276,   277,   278,     0,     0,   279,     0,
       0,     0,     0,     0,     0,     0,     0,   280,     0,    59,
      60,     0,   281,     0,   282,     0,     0,   283,     0,     0,
       0,     0,     0,    70,    71,    72,    73,    74,    75,    76,
      77,    78,    79,    80,    81,     0,     0,     0,    85,     0,
       0,     0,     0,     0,    91,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   284,
       0,     0,     0,     0,     0,     0,     0,     0,  1164,     0,
       0,     0,     0,     0,     0,     0,     0,   285,     0,     0,
       0,   286,   287,     0,     0,     0,     0,   288,   289,   290,
       0,   291,   292,   293,     0,     0,     0,   125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,   531,     0,     0,     0,     0,
       0,   296,   221,     6,     0,     0,   376,     0,     0,   222,
     223,   224,     0,   299,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   257,   258,
     259,   260,     0,     0,     0,     0,   261,   262,     0,     0,
       0,     0,     0,     0,     0,     0,   263,   264,   265,     0,
       0,     0,   266,   267,   268,     0,     0,   269,     0,     0,
       0,     0,     0,     0,     0,   270,    27,     0,   271,     0,
       0,     0,     0,     0,   272,     0,     0,   273,     0,     0,
     274,     0,   275,     0,     0,     0,     0,     0,     0,    44,
       0,     0,     0,   276,   277,   278,     0,     0,   279,     0,
       0,     0,     0,     0,     0,     0,     0,   280,     0,    59,
      60,     0,   281,     0,   282,     0,     0,   283,     0,     0,
       0,     0,     0,    70,    71,    72,    73,    74,    75,    76,
      77,    78,    79,    80,    81,     0,     0,     0,    85,     0,
       0,     0,     0,     0,    91,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   284,
       0,     0,     0,     0,     0,     0,     0,     0,  1205,     0,
       0,     0,     0,     0,     0,     0,     0,   285,     0,     0,
       0,   286,   287,     0,     0,     0,     0,   288,   289,   290,
       0,   291,   292,   293,     0,     0,     0,   125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,   531,     0,     0,     0,     0,
       0,   296,     0,     0,     0,     0,   376,   221,     6,     0,
       0,  2107,     0,   299,   222,   223,   224,     0,     0,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   257,   258,   259,   260,     0,     0,     0,
       0,   261,   262,     0,     0,     0,     0,     0,     0,     0,
       0,   263,   264,   265,     0,     0,     0,   266,   267,   268,
       0,     0,   269,     0,     0,     0,     0,     0,     0,     0,
     270,    27,     0,   271,     0,     0,     0,     0,     0,   272,
       0,     0,   273,     0,     0,   274,     0,   275,     0,     0,
       0,     0,     0,     0,    44,     0,     0,     0,   276,   277,
     278,     0,     0,   279,     0,     0,     0,     0,     0,     0,
       0,     0,   280,     0,    59,    60,     0,   281,     0,   282,
       0,     0,   283,     0,     0,     0,     0,     0,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
       0,     0,     0,    85,     0,     0,     0,     0,     0,    91,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,   284,     0,     0,     0,     0,     0,
       0,     0,     0,  1215,     0,     0,     0,     0,     0,     0,
       0,     0,   285,     0,     0,     0,   286,   287,     0,     0,
       0,     0,   288,   289,   290,     0,   291,   292,   293,     0,
       0,     0,   125,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   294,
     531,     0,     0,     0,     0,     0,   296,   221,   177,   406,
       0,   376,     0,     0,   222,   223,   224,     0,   299,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   400,   244,   245,
     246,   247,   248,   249,   250,   251,     0,     0,     0,     0,
       0,     0,     0,     0,   407,   408,   409,   410,   411,   412,
     413,   414,   415,   257,   258,   259,   260,   416,   417,   418,
     419,   261,     0,     0,     0,   420,   421,   422,   423,     0,
       0,     0,     0,     0,   424,     0,   425,   266,   267,   268,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     270,    27,   426,   271,     0,   427,   221,   177,   406,     0,
       0,     0,     0,   222,   223,   224,     0,     0,   225,   226,
     227,   228,   229,   230,   231,   232,   233,   234,   235,   236,
     237,   238,   239,   240,   241,   242,   400,   244,   245,   246,
     247,   248,   249,   250,   251,     0,     0,     0,     0,     0,
       0,     0,     0,   407,   408,   409,   410,   411,   412,   413,
     414,   415,   257,   258,   259,   260,   416,   417,   418,   419,
     261,     0,     0,     0,   420,   421,   422,   423,     0,     0,
       0,     0,     0,   424,     0,   425,   266,   267,   268,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   270,
      27,   426,   271,     0,   427,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   285,   428,   429,   430,   286,     0,     0,     0,
       0,     0,   288,   289,   290,   431,   291,   292,   293,   432,
       0,   433,   125,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   294,
     401,     0,     0,     0,     0,     0,   296,     0,     0,     0,
       0,   376,     0,     0,     0,  1698,     0,     0,   299,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   628,   731,   630,   631,   632,   633,     0,     0,     0,
       0,   634,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1216,     0,     0,     0,     0,     0,     0,     0,
       0,   285,   428,   429,   430,   286,     0,     0,     0,     0,
       0,   288,   289,   290,   431,   291,   292,   293,   432,     0,
     433,   125,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   294,  1993,
       0,     0,     0,     0,     0,   296,     0,     0,     0,     0,
     376,   221,   177,   406,  1994,     0,     0,   299,   222,   223,
     224,     0,     0,   225,   226,   227,   228,   229,   230,   231,
     232,   233,   234,   235,   236,   237,   238,   239,   240,   241,
     242,   400,   244,   245,   246,   247,   248,   249,   250,   251,
       0,     0,     0,     0,     0,     0,     0,     0,  1702,   408,
     409,   410,   411,   412,   413,   414,   415,   257,   258,   259,
     260,   416,   417,   418,   419,   261,     0,     0,     0,   420,
     421,   422,   423,     0,     0,     0,     0,     0,   424,     0,
     425,   266,   267,   268,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   270,    27,   426,   271,     0,   427,
     221,   177,   406,     0,     0,     0,     0,   222,   223,   224,
       0,     0,   225,   226,   227,   228,   229,   230,   231,   232,
     233,   234,   235,   236,   237,   238,   239,   240,   241,   242,
     400,   244,   245,   246,   247,   248,   249,   250,   251,     0,
       0,     0,     0,     0,     0,     0,     0,   407,   408,   409,
     410,   411,   412,   413,   414,   415,   257,   258,   259,   260,
     416,   417,   418,   419,   261,     0,     0,     0,   420,   421,
     422,   423,     0,     0,     0,     0,     0,   424,     0,   425,
     266,   267,   268,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   270,    27,   426,   271,     0,   427,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   285,   428,   429,   430,
     286,     0,     0,     0,     0,     0,   288,   289,   290,   431,
     291,   292,   293,   432,     0,   433,   125,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   294,   401,     0,     0,     0,     0,     0,
     296,     0,     0,     0,     0,   376,     0,     0,     0,  1872,
       0,     0,   299,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   731,   630,   631,   632,
     633,     0,     0,     0,     0,   634,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1217,     0,     0,     0,
       0,     0,     0,     0,     0,   285,   428,   429,   430,   286,
       0,     0,     0,     0,     0,   288,   289,   290,   431,   291,
     292,   293,   432,     0,   433,   125,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   294,   401,     0,     0,     0,     0,     0,   296,
     221,   177,     0,     0,   376,     0,     0,   222,   223,   224,
       0,   299,   225,   226,   227,   228,   229,   230,   231,   232,
     233,   234,   235,   236,   237,   238,   239,   240,   241,   242,
     400,   244,   245,   246,   247,   248,   249,   250,   251,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   257,   258,   259,   260,
       0,     0,     0,     0,   261,     7,     8,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     266,   267,   268,     0,     0,     0,     0,     0,     0,     0,
     221,   177,     0,   270,    27,     0,   271,   222,   223,   224,
       0,     0,   225,   226,   227,   228,   229,   230,   231,   232,
     233,   234,   235,   236,   237,   238,   239,   240,   241,   242,
     400,   244,   245,   246,   247,   248,   249,   250,   251,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   257,   258,   259,   260,
       0,     0,     0,     0,   261,     0,     0,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
     266,   267,   268,    45,    46,    47,    48,     0,     0,     0,
       0,    50,     0,   270,    27,     0,   271,     0,     0,     0,
     806,    58,     0,     0,    61,   807,     0,   808,   809,     0,
     810,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   285,     0,     0,    82,   286,
       0,     0,     0,     0,     0,   288,   289,   290,     0,   291,
     292,   293,     0,     0,     0,   125,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   101,   102,   103,
       0,     0,   294,   401,     0,     0,     0,     0,     0,   296,
       0,     0,     0,     0,   376,     0,     0,     0,   659,     0,
       0,   299,     0,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   731,   630,   631,   632,
     633,     0,     0,     0,     0,   634,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   285,  1218,     0,     0,   286,
       0,     0,     0,     0,     0,   288,   289,   290,     0,   291,
     292,   293,     0,     0,   988,   125,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   677,   678,     0,     0,     0,     0,     0,   296,
       0,     0,     0,     0,   679,   221,   177,     0,   343,     0,
     925,   299,   222,   223,   224,     0,     0,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   241,   242,   400,   244,   245,   246,   247,
     248,   249,   250,   251,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   257,   258,   259,   260,     0,     0,     0,     0,   261,
       7,     8,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   266,   267,   268,     0,     0,
       0,     0,     0,     0,     0,   221,   177,     0,   270,    27,
       0,   271,   222,   223,   224,     0,     0,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   241,   242,   400,   244,   245,   246,   247,
     248,   249,   250,   251,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   257,   258,   259,   260,     0,     0,     0,     0,   261,
       0,     0,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,   266,   267,   268,    45,    46,
      47,    48,     0,     0,     0,     0,    50,     0,   270,    27,
       0,   271,     0,     0,     0,   806,    58,     0,     0,    61,
     807,     0,   808,   809,     0,   810,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     285,     0,     0,    82,   286,     0,     0,     0,     0,     0,
     288,   289,   290,     0,   291,   292,   293,     0,     0,     0,
     125,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   101,   102,   103,     0,     0,   294,   401,     0,
       0,     0,     0,     0,   296,     0,     0,     0,     0,   376,
       0,     0,     0,     0,     0,     0,   299,     0,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,   731,   630,   631,   632,   633,     0,     0,     0,     0,
     634,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     285,  1219,     0,     0,   286,     0,     0,     0,     0,     0,
     288,   289,   290,     0,   291,   292,   293,     0,     0,  1014,
     125,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   294,   401,     0,
       0,     0,     0,     0,   296,   221,   177,     0,  1400,   376,
    1151,     0,   222,   223,   224,     0,   299,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   241,   242,   400,   244,   245,   246,   247,
     248,   249,   250,   251,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   257,   258,   259,   260,     0,     0,     0,     0,   261,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   266,   267,   268,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   270,    27,
       0,   271,   221,   177,     0,  1577,     0,     0,     0,   222,
     223,   224,     0,     0,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   400,   244,   245,   246,   247,   248,   249,   250,
     251,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     7,     8,     0,     0,     0,     0,   257,   258,
     259,   260,     0,     0,     0,     0,   261,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   266,   267,   268,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   270,    27,     0,   271,     0,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
     285,     0,   634,     0,   286,     0,     0,     0,     0,     0,
     288,   289,   290,  1224,   291,   292,   293,     0,     0,     0,
     125,     0,     0,     0,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,   294,   401,     0,
      45,    46,    47,    48,   296,     0,     0,     0,    50,   376,
       0,     0,     0,     0,     0,     0,   299,   806,    58,     0,
       0,    61,   807,     0,   808,   809,     0,   810,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    82,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   285,     0,     0,
       0,   286,     0,     0,     0,     0,     0,   288,   289,   290,
       0,   291,   292,   293,   101,   102,   103,   125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,   401,     0,     0,     0,     0,
       0,   296,   221,   177,     0,  1638,   376,     0,     0,   222,
     223,   224,     0,   299,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   400,   244,   245,   246,   247,   248,   249,   250,
     251,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1031,     0,     0,     0,     0,     0,     0,   257,   258,
     259,   260,     0,     0,     0,     0,   261,     7,     8,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   266,   267,   268,     0,     0,     0,     0,     0,
       0,     0,   221,   177,     0,   270,    27,     0,   271,   222,
     223,   224,     0,     0,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   400,   244,   245,   246,   247,   248,   249,   250,
     251,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   257,   258,
     259,   260,     0,     0,     0,     0,   261,     0,     0,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,   266,   267,   268,    45,    46,    47,    48,     0,
       0,     0,     0,    50,     0,   270,    27,     0,   271,     0,
       0,     0,   806,    58,     0,     0,    61,   807,     0,   808,
     809,     0,   810,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   285,     0,     0,
      82,   286,     0,     0,     0,     0,     0,   288,   289,   290,
       0,   291,   292,   293,     0,     0,     0,   125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   101,
     102,   103,     0,     0,   294,   401,     0,     0,     0,     0,
       0,   296,     0,     0,     0,     0,   376,     0,     0,     0,
       0,     0,     0,   299,     0,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   285,  1225,     0,
       0,   286,     0,     0,     0,     0,     0,   288,   289,   290,
       0,   291,   292,   293,     0,     0,  1033,   125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,   401,     0,     0,     0,     0,
       0,   296,   221,   177,     0,     0,   376,  1693,     0,   222,
     223,   224,     0,   299,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   400,   244,   245,   246,   247,   248,   249,   250,
     251,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   257,   258,
     259,   260,     0,     0,     0,     0,   261,     7,     8,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   266,   267,   268,     0,     0,     0,     0,     0,
       0,     0,   221,   177,     0,   270,    27,     0,   271,   222,
     223,   224,     0,     0,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   400,   244,   245,   246,   247,   248,   249,   250,
     251,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   257,   258,
     259,   260,     0,     0,     0,     0,   261,     0,     0,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,   266,   267,   268,    45,    46,    47,    48,     0,
       0,     0,     0,    50,     0,   270,    27,     0,   271,     0,
       0,     0,   806,    58,     0,     0,    61,   807,     0,   808,
     809,     0,   810,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   285,     0,     0,
      82,   286,     0,     0,     0,     0,     0,   288,   289,   290,
       0,   291,   292,   293,     0,     0,     0,   125,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   101,
     102,   103,     0,     0,   294,   401,     0,     0,     0,     0,
       0,   296,     0,     0,     0,     0,   376,  2043,     0,     0,
       0,     0,     0,   299,     0,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   285,  1227,     0,
       0,   286,     0,     0,     0,     0,     0,   288,   289,   290,
       0,   291,   292,   293,     0,     0,  1034,   125,     0,     0,
       0,     0,     7,     8,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,   401,     0,     0,     0,     0,
       0,   296,     0,     0,     0,     0,   376,   221,   177,     0,
    2106,     0,     0,   299,   222,   223,   224,     0,     0,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   400,   244,   245,
     246,   247,   248,   249,   250,   251,     7,     8,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   257,   258,   259,   260,     0,     0,     0,
       0,   261,     0,     0,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,   266,   267,   268,
      45,    46,    47,    48,     0,     0,     0,     0,    50,     0,
     270,    27,     0,   271,     0,     0,     0,   806,    58,     0,
       0,    61,   807,     0,   808,   809,     0,   810,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    82,     0,     0,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,     0,     0,     0,    45,    46,    47,    48,     0,     0,
       0,     0,    50,     0,   101,   102,   103,     0,     0,     0,
       0,   806,    58,     0,     0,    61,   807,     0,   808,   809,
       0,   810,     0,     0,     0,     0,     0,     7,     8,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    82,
       0,     0,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   731,   630,   631,   632,   633,
       0,     0,   285,     0,   634,     0,   286,     0,   101,   102,
     103,     0,   288,   289,   290,  1350,   291,   292,   293,     0,
       0,  1035,   125,     0,     0,     0,     0,     0,     0,     7,
       8,     0,     0,     0,     0,     0,     0,     0,     0,   294,
     401,     0,     0,     0,     0,     0,   296,     0,     0,     0,
       0,   376,     0,     0,     0,     0,     0,     0,   299,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,     0,     0,     0,    45,    46,    47,    48,     0,
       0,     0,     0,    50,     0,  1089,     0,     0,     0,     0,
       0,     0,   806,    58,     0,     0,    61,   807,     0,   808,
     809,     0,   810,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      82,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,     0,     0,     0,    45,    46,    47,
      48,     7,     8,     0,     0,    50,     0,     0,     0,   101,
     102,   103,     0,     0,   806,    58,     0,     0,    61,   807,
       0,   808,   809,     0,   810,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    82,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   731,   630,   631,   632,
     633,     0,     0,     7,     8,   634,     0,     0,     0,     0,
       0,   101,   102,   103,     0,     0,  1376,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1091,     0,     0,     0,
       0,     0,     0,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,     0,     0,     0,    45,
      46,    47,    48,     0,     0,     0,     0,    50,     0,     0,
       0,     0,     0,     0,     0,     0,   806,    58,     0,     0,
      61,   807,     0,   808,   809,     0,   810,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1302,     0,
       0,     0,     0,     0,    82,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,     0,     0,
       0,    45,    46,    47,    48,     7,     8,     0,     0,    50,
       0,     0,     0,   101,   102,   103,     0,     0,   806,    58,
       0,     0,    61,   807,     0,   808,   809,     0,   810,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    82,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   628,
     731,   630,   631,   632,   633,     0,     0,     7,     8,   634,
       0,     0,     0,     0,     0,   101,   102,   103,     0,     0,
    1459,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1304,     0,     0,     0,     0,     0,     0,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
       0,     0,     0,    45,    46,    47,    48,     0,     0,     0,
       0,    50,     0,     0,     0,     0,     0,     0,     0,     0,
     806,    58,     0,     0,    61,   807,     0,   808,   809,     0,
     810,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1305,     0,     0,     0,     0,     0,    82,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,     0,     0,     0,    45,    46,    47,    48,     7,
       8,     0,     0,    50,     0,     0,     0,   101,   102,   103,
       0,     0,   806,    58,     0,     0,    61,   807,     0,   808,
     809,     0,   810,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      82,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   731,   630,   631,   632,   633,     0,
       0,     7,     8,   634,     0,     0,     0,     0,     0,   101,
     102,   103,     0,     0,  1464,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1324,     0,     0,     0,     0,     0,
       0,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,     0,     0,     0,    45,    46,    47,
      48,     0,     0,     0,     0,    50,     0,     0,     0,     0,
       0,     0,     0,     0,   806,    58,     0,     0,    61,   807,
       0,   808,   809,     0,   810,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1335,     0,     0,     0,
       0,     0,    82,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,     0,     0,     0,    45,
      46,    47,    48,     7,     8,     0,     0,    50,     0,     0,
       0,   101,   102,   103,     0,     0,   806,    58,     0,     0,
      61,   807,     0,   808,   809,     0,   810,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    82,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     7,     8,   634,     0,     0,
       0,     0,     0,   101,   102,   103,     0,     0,  1570,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1358,     0,
       0,     0,     0,     0,     0,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,     0,     0,
       0,    45,    46,    47,    48,     0,     0,     0,     0,    50,
       0,     0,     0,     0,     0,     0,     0,     0,   806,    58,
       0,     0,    61,   807,     0,   808,   809,     0,   810,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1395,     0,     0,     0,     0,     0,    82,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
       0,     0,     0,    45,    46,    47,    48,     7,     8,     0,
       0,    50,     0,     0,     0,   101,   102,   103,     0,     0,
     806,    58,     0,     0,    61,   807,     0,   808,   809,     0,
     810,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    82,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   628,   731,   630,   631,   632,   633,     0,     0,     0,
       0,   634,     0,     0,     0,     0,     0,   101,   102,   103,
       0,     0,  1571,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1568,     0,     0,     0,     0,     0,     0,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,     0,     0,     0,    45,    46,    47,    48,     0,
       0,     0,     0,    50,     0,     0,     0,     0,     0,     0,
       0,     0,   806,    58,     0,     0,    61,   807,     0,   808,
     809,     0,   810,     0,     0,     0,     0,     0,    -4,     1,
       0,     0,    -4,     0,  2234,     0,     0,     0,     0,     0,
      82,    -4,    -4,     0,     0,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   101,
     102,   103,     0,     0,     0,    -4,    -4,    -4,  1614,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    -4,    -4,    -4,     0,
       0,     0,     0,    -4,    -4,     0,     0,     0,     0,    -4,
       0,     0,     0,     0,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,     0,    -4,    -4,     0,    -4,     0,     0,     0,     0,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,  2278,     0,    -4,    -4,
      -4,    -4,    -4,     0,     0,    -4,     0,    -4,     0,    -4,
      -4,     0,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,     0,     0,    -4,    -4,
      -4,     0,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,     0,     0,
       0,    -4,    -4,    -4,     0,     0,     0,    -4,     0,     0,
       0,     0,    -4,    -4,    -4,    -4,     0,     0,    -4,     0,
      -4,     0,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,     0,     6,     0,     0,
       0,     0,    -4,    -4,    -4,    -4,     7,     8,     0,     0,
       0,     0,     0,     0,    -4,     0,    -4,    -4,     0,     0,
       0,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   731,   630,   631,   632,   633,     0,
       9,    10,    11,   634,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1746,     0,     0,     0,     0,     0,
       0,    12,    13,    14,     0,     0,     0,     0,    15,    16,
       0,     0,     0,     0,    17,     0,     0,     0,     0,    18,
      19,    20,    21,    22,    23,    24,     0,    25,    26,     0,
      27,     0,     0,     0,     0,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,     0,     0,    44,    45,    46,    47,    48,     0,     0,
      49,     0,    50,     0,    51,    52,     0,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,     0,     0,    67,    68,    69,     0,    70,    71,    72,
      73,    74,    75,    76,    77,    78,    79,    80,    81,    82,
      83,    84,    85,    86,    87,    88,    89,    90,    91,    92,
      93,    94,    95,     0,     0,     0,    96,    97,    98,     0,
       0,     0,    99,     0,     0,     0,     0,   100,   101,   102,
     103,   177,   406,   104,     0,   105,     0,   106,   107,   108,
     109,   110,   111,   112,   113,   114,   115,   116,   117,   118,
     119,     0,     0,     0,     0,     0,     0,   120,   121,   122,
     123,     0,     0,     0,     0,     0,     0,     0,     0,   124,
       0,   125,   126,     0,     0,     0,     0,   407,   408,   409,
     410,   411,   412,   413,   414,   415,   437,   406,     0,     0,
     416,   417,   418,   419,     0,     0,     7,     8,   420,   421,
     422,   423,     0,     0,     0,     0,     0,   424,     0,   425,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   426,     0,     0,   427,     0,
       0,     0,   407,   408,   409,   410,   411,   412,   413,   414,
     415,     0,     0,     0,     0,   416,   417,   418,   419,     0,
       0,     0,     0,   420,   421,   422,   423,     0,     0,     0,
       0,     0,   424,     0,   425,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     426,     0,     0,   427,     0,     0,     0,     0,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,     0,     0,     0,    45,    46,    47,    48,     0,     0,
       0,     0,    50,     0,     0,     0,     0,     0,     0,     0,
       0,   806,    58,     0,     0,    61,   807,     0,   808,   809,
       0,   810,     7,     8,     0,  1097,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   428,   429,   430,    82,
       0,     0,     0,  1098,     0,     0,     0,     0,   431,     0,
       0,     0,   432,     0,   433,   125,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   101,   102,
     103,     0,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   731,   630,   631,   632,   633,
       0,   428,   429,   430,   634,     0,     0,     0,     0,     0,
       0,     0,     0,   431,     0,  1747,     0,   432,     0,   433,
       0,     0,     0,     0,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,     0,     0,     0,
      45,    46,    47,    48,     0,     0,     0,     0,    50,     0,
       0,     0,     0,     0,     0,     0,     0,   806,    58,     0,
       0,    61,   807,     0,   808,   809,     0,   810,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    82,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   628,   731,
     630,   631,   632,   633,     0,     0,     0,     0,   634,     0,
       0,     0,     0,     0,   101,   102,   103,     0,     0,  1748,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1901,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,   731,   630,   631,
     632,   633,     0,     0,     0,     0,   634,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2029,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,   731,   630,   631,   632,   633,     0,     0,     0,     0,
     634,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2030,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   731,   630,   631,   632,   633,
       0,     0,     0,     0,   634,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2064,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   628,   731,
     630,   631,   632,   633,     0,     0,     0,     0,   634,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2140,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2155,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,   731,   630,   631,
     632,   633,     0,     0,     0,     0,   634,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2157,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,   731,   630,   631,   632,   633,     0,     0,     0,     0,
     634,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2198,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   731,   630,   631,   632,   633,
       0,     0,     0,     0,   634,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2199,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   628,   731,
     630,   631,   632,   633,     0,     0,     0,     0,   634,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2213,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2246,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,   731,   630,   631,
     632,   633,     0,     0,     0,     0,   634,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2267,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,   731,   630,   631,   632,   633,     0,     0,     0,     0,
     634,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2272,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   731,   630,   631,   632,   633,
       0,     0,     0,     0,   634,     0,     0,     0,     0,     0,
    1132,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   731,   630,   631,   632,   633,     0,
       0,     0,     0,   634,     0,     0,     0,     0,     0,  1191,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,     0,     0,     0,     0,  1240,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   628,   731,   630,   631,   632,   633,     0,     0,     0,
       0,   634,     0,     0,     0,     0,     0,  1241,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,   731,   630,   631,   632,   633,     0,     0,     0,     0,
     634,     0,     0,     0,     0,     0,  1294,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   628,
     731,   630,   631,   632,   633,     0,     0,     0,     0,   634,
       0,     0,     0,     0,     0,  1333,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   628,   731,
     630,   631,   632,   633,     0,     0,     0,     0,   634,     0,
       0,     0,     0,     0,  1345,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,     0,
       0,     0,     0,  1406,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,   731,   630,   631,
     632,   633,     0,     0,     0,     0,   634,     0,     0,     0,
       0,     0,  1426,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   731,   630,   631,   632,
     633,     0,     0,     0,     0,   634,     0,     0,     0,     0,
       0,  1462,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   731,   630,   631,   632,   633,
       0,     0,     0,     0,   634,     0,     0,     0,     0,     0,
    1514,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   731,   630,   631,   632,   633,     0,
       0,     0,     0,   634,     0,     0,     0,     0,     0,  1515,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,     0,     0,     0,     0,  1516,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   628,   731,   630,   631,   632,   633,     0,     0,     0,
       0,   634,     0,     0,     0,     0,     0,  1519,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,   731,   630,   631,   632,   633,     0,     0,     0,     0,
     634,     0,     0,     0,     0,     0,  1520,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   628,
     731,   630,   631,   632,   633,     0,     0,     0,     0,   634,
       0,     0,     0,     0,     0,  1521,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   628,   731,
     630,   631,   632,   633,     0,     0,     0,     0,   634,     0,
       0,     0,     0,     0,  1523,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,     0,
       0,     0,     0,  1526,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,   731,   630,   631,
     632,   633,     0,     0,     0,     0,   634,     0,     0,     0,
       0,     0,  1572,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   731,   630,   631,   632,
     633,     0,     0,     0,     0,   634,     0,     0,     0,     0,
       0,  1644,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   731,   630,   631,   632,   633,
       0,     0,     0,     0,   634,     0,     0,     0,     0,     0,
    1757,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   731,   630,   631,   632,   633,     0,
       0,     0,     0,   634,     0,     0,     0,     0,     0,  1817,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,     0,     0,     0,     0,  1818,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   628,   731,   630,   631,   632,   633,     0,     0,     0,
       0,   634,     0,     0,     0,     0,     0,  1959,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,   731,   630,   631,   632,   633,     0,     0,     0,     0,
     634,     0,     0,     0,     0,     0,  1973,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   628,
     731,   630,   631,   632,   633,     0,     0,     0,     0,   634,
       0,     0,     0,     0,     0,  2009,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   628,   731,
     630,   631,   632,   633,     0,     0,     0,     0,   634,     0,
       0,     0,     0,     0,  2044,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,     0,
       0,     0,     0,  2089,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,   731,   630,   631,
     632,   633,     0,     0,     0,     0,   634,     0,     0,     0,
       0,     0,  2090,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   731,   630,   631,   632,
     633,     0,     0,     0,     0,   634,     0,     0,     0,     0,
       0,  2102,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   731,   630,   631,   632,   633,
       0,     0,     0,     0,   634,     0,     0,     0,     0,     0,
    2117,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   731,   630,   631,   632,   633,     0,
       0,     0,     0,   634,     0,     0,     0,     0,     0,  2141,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,     0,     0,     0,     0,  2156,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   628,   731,   630,   631,   632,   633,     0,     0,     0,
       0,   634,     0,     0,     0,     0,     0,  2182,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,   731,   630,   631,   632,   633,     0,     0,     0,     0,
     634,     0,     0,     0,     0,     0,  2186,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   628,
     731,   630,   631,   632,   633,     0,     0,     0,     0,   634,
       0,     0,     0,     0,     0,  2187,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   628,   731,
     630,   631,   632,   633,     0,     0,     0,     0,   634,     0,
       0,     0,     0,     0,  2212,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,     0,
       0,     0,     0,  2216,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,   731,   630,   631,
     632,   633,     0,     0,     0,     0,   634,     0,     0,     0,
       0,     0,  2232,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   731,   630,   631,   632,
     633,     0,     0,     0,     0,   634,     0,     0,     0,     0,
       0,  2233,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   731,   630,   631,   632,   633,
       0,     0,     0,     0,   634,     0,     0,     0,     0,     0,
    2251,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   731,   630,   631,   632,   633,     0,
       0,     0,     0,   634,     0,     0,     0,     0,     0,  2252,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,     0,     0,     0,     0,  2260,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   628,   731,   630,   631,   632,   633,     0,     0,     0,
       0,   634,     0,     0,     0,     0,     0,  2285,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,   731,   630,   631,   632,   633,     0,     0,     0,     0,
     634,     0,     0,     0,     0,     0,  2310,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   628,
     731,   630,   631,   632,   633,     0,     0,     0,     0,   634,
       0,     0,     0,     0,     0,  2311,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   628,   731,
     630,   631,   632,   633,     0,     0,     0,     0,   634,     0,
       0,     0,     0,   768,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,   731,   630,   631,
     632,   633,     0,     0,     0,     0,   634,     0,     0,     0,
       0,   998,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   731,   630,   631,   632,   633,
       0,     0,     0,     0,   634,     0,     0,     0,     0,  2082,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,     0,     0,  1063,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   628,
     731,   630,   631,   632,   633,     0,     0,     0,     0,   634,
       0,     0,     0,  1108,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,   731,   630,   631,
     632,   633,     0,     0,     0,     0,   634,     0,     0,     0,
    1272,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   731,   630,   631,   632,   633,     0,
       0,     0,     0,   634,     0,     0,     0,  1334,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,   731,   630,   631,   632,   633,     0,     0,     0,     0,
     634,     0,     0,     0,  1336,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,     0,
       0,  1348,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   731,   630,   631,   632,   633,
       0,     0,     0,     0,   634,     0,     0,     0,  1349,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   628,   731,   630,   631,   632,   633,     0,     0,     0,
       0,   634,     0,     0,     0,  1441,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   628,   731,
     630,   631,   632,   633,     0,     0,     0,     0,   634,     0,
       0,     0,  1455,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   731,   630,   631,   632,
     633,     0,     0,     0,     0,   634,     0,     0,     0,  1673,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,     0,     0,  1773,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   628,
     731,   630,   631,   632,   633,     0,     0,     0,     0,   634,
       0,     0,     0,  1824,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,   731,   630,   631,
     632,   633,     0,     0,     0,     0,   634,     0,     0,     0,
    2021,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   731,   630,   631,   632,   633,     0,
       0,     0,     0,   634,     0,     0,     0,  2072,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,   731,   630,   631,   632,   633,     0,     0,     0,     0,
     634,     0,     0,     0,  2091,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   847,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,   848,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   849,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,   851,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   852,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,   853,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   855,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,   856,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   857,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,   858,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   859,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,   860,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   861,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,   864,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   865,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,   866,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,   944,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,   978,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1020,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1040,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1048,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1050,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1051,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1057,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1058,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1096,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1107,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1169,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1173,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1186,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1271,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1281,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1282,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1283,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1293,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1295,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1296,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1332,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1351,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1353,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1394,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1440,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1454,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1674,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1713,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1760,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1772,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1887,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1889,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1893,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1900,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1960,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  1970,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  1992,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  2071,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  2138,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  2139,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  2152,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634,     0,  2266,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,   731,   630,   631,   632,   633,     0,     0,
       0,     0,   634,     0,  2293,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   731,   630,
     631,   632,   633,     0,     0,     0,     0,   634
};

static const yytype_int16 yycheck[] =
{
       3,   165,   336,     3,  1325,    65,    71,    72,   650,    74,
     789,  1321,   674,   675,    27,  1530,   795,  1855,     5,  1857,
       4,     6,     4,     4,    27,     4,     4,     4,  2047,  2079,
       4,     6,     5,     5,     5,   111,     6,     6,    14,     7,
       6,   111,     6,     4,     6,  1844,   255,   256,    99,     6,
     108,   149,    68,   111,    57,   113,     6,     6,   111,   105,
       6,     6,   149,   111,   270,     6,   151,     6,   277,   111,
       4,   277,     4,     4,     4,     6,   471,     6,   124,     9,
     167,     4,     4,    86,  2134,   138,     4,     0,   149,   105,
     138,    94,    26,   180,   181,   182,    99,   272,     9,   186,
     187,   104,   277,    37,    38,   203,   167,     4,     7,   268,
    1909,   108,   115,   149,   111,    97,   113,     9,   277,   180,
     181,   182,   169,   170,   267,   186,   187,   124,     6,    26,
       9,   167,   255,   256,     6,   267,   170,   255,   256,   149,
      37,    38,     6,     9,   180,   181,   182,   268,   151,   272,
     186,   187,   152,   156,   157,   158,   277,   167,   209,   277,
     264,   265,   165,     7,   255,   256,   200,   218,     9,   273,
     180,   181,   182,   267,   105,   271,   186,   187,     4,   275,
     114,   115,   216,   217,   108,   272,   277,   111,  2207,   264,
     265,   267,     9,   154,   155,   156,   157,   267,   159,   160,
     124,   204,   149,   263,   264,   265,   209,   176,   169,     6,
     213,   272,   268,   271,   175,   218,   219,   220,   188,  2269,
     167,   277,   188,   272,   284,     7,   255,   256,   277,   211,
       7,   255,   256,   180,   181,   182,   272,   215,     6,   186,
     187,   255,   256,   638,   267,     8,   269,   271,   277,   268,
    1765,   255,   256,  2303,   277,   272,   238,   238,   277,   238,
     277,   238,   272,   277,   238,   250,   251,   273,   319,   320,
     321,   277,     7,   277,   339,   322,   341,   280,     7,  1589,
     255,   256,   347,   348,   271,   269,   299,   271,   115,   271,
     117,   275,   295,   274,   271,   298,   299,   271,   271,   271,
     271,   348,   353,   354,   355,   273,   238,   271,   238,   271,
     267,   314,   315,   360,   271,   318,   319,   320,   321,   366,
     367,   368,   271,   374,   151,   271,   271,   330,  1107,  1108,
     271,   334,   271,   336,   264,   265,   268,   267,   270,   269,
     735,   271,   271,   273,   267,   267,   988,   350,   351,   267,
     353,   354,   355,   264,   265,   182,   267,     6,   269,   270,
     268,   188,   273,   267,   190,   191,   192,   193,   267,   277,
     269,   374,   250,   251,   377,   267,   202,   269,   204,   205,
     206,   207,   208,   255,   256,     6,   212,   213,   267,   215,
     269,   255,   256,   440,   273,   442,   240,   241,   242,   243,
     271,   267,  2240,   269,     7,     4,   453,   273,   803,   151,
     264,   265,   576,   268,   156,   157,   158,   271,   255,   256,
     264,   265,   277,   264,   265,   820,   267,    26,   269,   273,
     270,     6,   273,   255,   256,   830,   268,   277,    37,    38,
     277,     8,   445,     6,   447,   277,   272,   264,   265,   267,
     267,   269,   269,   456,   457,   277,   273,   269,   240,   241,
     242,   243,   204,   240,   241,   242,   243,   272,   268,   472,
     270,   267,   277,   269,     6,   271,   479,   277,   220,   255,
     256,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,   154,
     155,   277,   505,   266,   159,   240,   241,   242,   243,   272,
     269,   240,   241,   242,   243,   114,   115,   108,   255,   256,
     111,   112,   113,   255,   256,     6,  1188,   272,   531,   264,
     265,   267,   277,   124,   581,   264,   265,   255,   256,   271,
     277,   105,   593,     4,   108,   272,   267,   111,   269,   113,
     277,   946,   273,   556,  2069,   105,   277,   268,   108,   270,
     124,   111,   565,   566,   267,    26,   277,   570,   271,   572,
     573,   574,   575,   576,   124,   739,    37,    38,   260,   261,
     583,   255,   256,   268,   266,   270,   599,     4,   601,   592,
     593,   594,   277,   596,   597,   598,   599,   271,   601,   267,
     603,   200,   201,   271,   195,   272,   267,   672,   673,    26,
     277,   255,   256,   678,     4,   268,   663,   270,   665,   666,
      37,    38,   268,   267,   277,   268,   629,   271,   267,   255,
     256,   277,   635,   460,   277,   682,    26,   240,   241,   242,
     243,   267,   111,   268,   113,   271,   693,    37,    38,   268,
     267,   270,   277,   114,   115,   658,   659,   268,   277,   270,
     271,   264,   265,   272,  1326,  1327,   264,   265,   277,   267,
     267,   269,   269,   271,   674,   675,   723,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,   267,   699,   114,   115,   266,
     703,   704,   267,   445,   789,   272,   267,   710,   257,   258,
     259,   260,   261,   268,  1109,   154,   155,   266,   273,   108,
     159,   768,   111,   267,   114,   115,   272,   264,   265,   732,
     267,   277,   269,   267,   737,   738,   739,   740,   741,   742,
     743,   744,   745,   756,   747,   748,   749,   750,   751,   809,
     753,   754,   755,   756,   757,     6,     7,   760,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,   600,     3,   778,   272,   266,  1557,   267,
     267,   277,   272,   200,   201,   264,   265,   277,   267,   272,
     269,   794,   128,   268,   277,   270,   271,   800,   271,   267,
      29,   255,   256,   257,   258,   259,   260,   261,   108,   267,
     272,   111,   266,   816,   817,   277,   273,   272,   275,   822,
     267,   824,   277,   267,   827,   828,   272,   268,   570,   270,
     572,   277,   574,   575,   837,    64,   839,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,   272,   596,   597,   272,   266,   277,   272,
    1255,   277,  1257,   123,   277,   125,   272,   870,   272,   872,
    1649,   277,   272,   277,   272,  1270,   272,   277,   272,   277,
    1659,   277,     6,   277,   272,   267,   267,   269,   269,   277,
     975,   120,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,   908,  1301,   272,   272,   266,
     111,   272,   277,   277,  2235,   918,   277,     6,   272,   272,
     113,   272,   151,   277,   277,   752,   277,   156,   157,   158,
     933,   111,   272,   272,   272,   267,   165,   277,   277,   277,
    1005,   272,   267,   272,   272,   948,   277,  1012,   277,   277,
     271,  1016,  2262,   267,   272,  1002,   108,   272,  2279,   277,
     272,   964,   277,   272,   271,   277,  1361,   272,   277,  1364,
    1365,   272,   277,   976,   271,   204,   277,  1062,   272,  2289,
     272,   272,   985,   277,   272,   277,   277,   272,   272,   277,
     271,   220,   277,   277,  1389,   998,   738,   271,   740,   741,
     742,   743,   744,   745,   272,   747,   748,   749,   750,   277,
     272,   753,   754,   755,   271,   277,   272,  1412,   271,   846,
     272,   277,  1107,  1108,   272,   277,   272,   267,     4,   277,
       6,   277,   123,   262,   125,   111,   108,   271,   271,  1124,
     108,   111,   111,     4,  1439,     4,     4,     4,   267,   267,
     267,     6,   267,   282,   283,   269,   269,     8,  1453,     6,
     271,     6,     6,     6,     6,  1460,     6,     6,   275,   271,
       6,   275,   267,   267,     9,   267,   267,   267,   267,   111,
     267,   203,  1416,   271,   203,   827,   271,   203,   271,   138,
     267,   267,   267,   267,   203,   267,   267,   839,   271,  1102,
     267,  1166,   271,   267,     4,   271,   933,  1110,   271,   271,
     271,     6,   269,     6,     6,  1118,   271,   271,   271,     7,
     271,   271,   269,   269,   269,     6,     6,   267,  1131,   267,
      57,   267,   271,  1136,  1796,  1797,   203,   267,   267,   267,
     267,   267,     6,     6,     4,     5,   269,     6,     6,   267,
     271,     8,     8,     7,   271,     6,   271,   271,     6,   271,
       7,   272,   989,   100,  1167,  1168,     6,  1170,  1171,  1172,
     277,  1174,  1175,  1176,  1177,  1178,  1179,  1180,   277,  1182,
    1183,  1184,     6,   268,   271,   271,  1271,  1272,  1188,   271,
      50,    51,    52,    53,    54,    55,    56,    57,    58,   273,
     271,   266,    68,    63,    64,    65,    66,   271,   271,   271,
     271,    71,    72,    73,    74,   271,   445,   271,     8,     7,
      80,     7,    82,   267,     6,   268,  1229,  1230,  1231,   271,
       7,     6,   461,     7,     6,     6,   272,   200,    98,   272,
     271,   101,   272,   270,   268,   105,     6,   273,   108,   271,
       7,   111,     6,   113,   483,   269,   267,     6,   271,  1262,
       6,     6,   271,     6,   124,     6,   268,     7,   269,   498,
     499,     7,     7,     7,     7,  1278,  1279,  1280,     7,     7,
       7,     7,     7,     7,  1111,   145,     7,     7,     7,     7,
       7,     6,   219,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,   277,   268,   277,     7,   266,   270,   268,  1652,   270,
     272,   271,   268,     7,   277,  1328,  1326,  1327,   277,     4,
       6,   272,   149,     7,     6,   273,     7,   271,   271,  1342,
     272,   570,   273,   572,   272,   574,   575,   576,   271,  1352,
     271,  1354,  1355,   280,   271,  1440,  1441,     7,     7,   219,
     220,   221,   273,   273,  1367,   268,   268,   596,   597,  1372,
     277,   231,   277,  1376,     9,   235,   277,   237,   238,   268,
     270,   275,  1385,   203,  1387,     7,   170,  1390,   272,   271,
       6,   318,     6,     6,  1136,    50,    50,   273,   267,   271,
    1403,   271,   267,   330,     7,   273,   267,   334,   268,     7,
     270,   271,     7,  1416,   267,   277,   203,     7,   273,   268,
       7,     7,   651,  2085,     6,     6,   268,   277,     7,     7,
       7,     7,     7,     4,   271,   267,     6,   271,  1441,   105,
       6,     6,     6,  1446,   111,  1448,     7,     7,     6,     6,
     277,   680,     7,     7,     4,   274,   268,     6,   271,   277,
     271,   271,     6,   272,  1467,     6,  1861,   696,     7,     6,
     269,   700,   701,   702,     8,     6,     6,  1480,   267,   271,
       6,  1484,   267,     6,     6,     6,     6,     6,  1230,  1231,
     273,   272,   270,     6,   142,     6,  1660,  1661,   277,     6,
       6,     6,     6,     6,     6,     6,     6,     6,   737,   738,
     739,   740,   741,   742,   743,   744,   745,     6,   747,   748,
     749,   750,     6,  1588,   753,   754,   755,     5,   272,   456,
     457,   268,   129,   129,   763,  1869,   129,   766,   203,     6,
       6,     4,     6,   772,     6,   472,   268,  1550,  1551,  1552,
       7,     7,     6,     6,     6,   271,  1559,  1560,  1561,   271,
     271,   271,   271,   271,  1649,   269,   149,   272,     6,   272,
     271,   271,     6,   199,     6,   277,  1579,   268,   277,   808,
     277,   810,   271,   277,     6,   273,     7,   267,   271,     6,
    1637,  1594,     6,   272,  1641,     6,     6,   267,   827,     4,
    1342,     7,     6,   267,     6,  1608,     6,  1610,     6,   149,
     839,   109,     6,     5,   271,     6,   111,   277,   271,  1446,
     271,   268,     6,     6,   149,   271,   271,     6,     6,     6,
    1372,   149,     6,   277,  1376,     6,     6,     6,  1465,   277,
    1467,   268,     6,  1385,   277,  1387,   573,     6,  1390,  1652,
       6,  1716,   277,   271,   271,     6,     6,  1660,  1661,     6,
       6,     6,     6,  1666,   271,   592,     7,   594,   153,     6,
     271,   271,   271,     5,     7,     6,   268,   271,     6,     6,
     271,     6,  1685,   271,     6,     6,  1771,   272,   272,   198,
       6,   271,     6,   201,     7,  1698,   268,   271,  1525,  1441,
    1703,     4,     5,   271,     6,   272,     6,     6,  1872,   272,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,   273,   272,
       6,     6,   266,   271,   268,     6,     6,   272,     6,     6,
     268,     6,   271,     6,     6,     6,     6,    50,    51,    52,
      53,    54,    55,    56,    57,    58,   271,   267,   272,   271,
      63,    64,    65,    66,     6,     6,     6,   149,    71,    72,
      73,    74,  1001,     6,  1003,  1004,   272,    80,   268,    82,
    1783,   272,   268,   271,   271,  1788,  1789,  2121,  1017,  1792,
     271,   271,     6,     6,     6,    98,  1796,  1797,   101,   272,
    1029,   272,   105,     6,     6,   108,  1633,     6,   111,     6,
     113,   271,   271,  1816,     6,     6,   271,  1820,     6,  1452,
    2242,   124,  1517,  1711,   502,  1054,  1829,  2048,  2006,  1479,
       3,  1779,   590,  1120,     3,     3,  1839,     3,  2081,  1842,
    1630,     3,   145,  1844,  1446,  1661,   827,  1862,    -1,    -1,
      -1,   778,    -1,    -1,    -1,  1858,    -1,    -1,    -1,  1862,
      -1,    -1,    -1,    -1,  1093,    -1,  1869,    -1,  1871,  1872,
      -1,  1698,    -1,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1909,  1136,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   219,   220,   221,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   231,    -1,
      -1,    -1,   235,    -1,   237,   238,     4,     5,    -1,    -1,
    1943,  1944,    -1,  1685,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   264,   265,    -1,    -1,  1792,  1969,    -1,   271,    -1,
     273,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    50,    51,    52,    53,    54,    55,    56,    57,
      58,  1994,    -1,    -1,    -1,    63,    64,    65,    66,    -1,
      -1,  1230,  1231,    71,    72,    73,    74,    -1,    -1,    -1,
    1837,    -1,    80,    -1,    82,    -1,    -1,  1844,  1845,    -1,
      -1,   948,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2032,
      98,     6,    -1,   101,    -1,    -1,  1863,   105,    -1,    -1,
     108,    -1,    -1,   111,    -1,   113,  2049,    -1,    -1,    -1,
    2097,  2054,    -1,    -1,  2057,  2058,   124,    -1,   985,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1303,    -1,  2079,   145,    -1,  2082,
      -1,    -1,    -1,    -1,    -1,  2085,    -1,    -1,    -1,    -1,
      -1,  2094,    -1,    -1,    -1,    -1,    -1,  1839,    -1,    -1,
    1842,  2166,    -1,  2106,    -1,  2170,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1342,    -1,    -1,    -1,    -1,  2121,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2134,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1372,    -1,  2192,    -1,  1376,    -1,    -1,
      -1,   219,   220,   221,    -1,  2220,  1385,    -1,  1387,  2224,
      -1,  1390,    -1,   231,  2167,    -1,     6,   235,  1397,   237,
     238,    -1,    -1,    -1,    -1,  1102,    -1,    -1,    -1,    -1,
      -1,  2008,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2236,
      -1,  1118,    -1,    -1,    -1,     6,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   271,    -1,    -1,    -1,    -1,    -1,  2274,
    2275,    -1,  1441,    -1,    -1,  2218,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2053,    -1,    -1,   213,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     6,
    1167,  1168,    -1,  1170,  1171,  1172,    -1,  1174,  1175,  1176,
    1177,  1178,  1179,  1180,    -1,  1182,  1183,  1184,    -1,    -1,
      -1,    -1,     6,    -1,    -1,    -1,  2269,    -1,    -1,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,  2292,
      -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2303,    -1,  1229,    -1,  2307,  2308,    -1,    -1,    -1,    -1,
      -1,   295,    -1,    -1,   298,    -1,    -1,  2320,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     314,   315,    -1,    -1,    -1,  1262,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     6,    -1,    -1,    -1,    -1,
      -1,  1278,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   350,   351,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2208,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   377,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1328,    -1,    -1,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,  1352,   266,  1354,  1355,    -1,
      -1,  1660,  1661,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,     6,    -1,    -1,    -1,   266,  1685,    -1,    -1,    -1,
      -1,    -1,    -1,   447,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1403,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     6,
    1467,    -1,    -1,    -1,    -1,    -1,    -1,   531,    -1,    -1,
    2292,    -1,    -1,  1480,    -1,    -1,    -1,  1484,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2307,  2308,    -1,    -1,    -1,
      -1,    -1,   556,     6,    -1,    -1,    -1,    -1,  2320,    -1,
      -1,   565,   566,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,
    1839,    -1,    -1,  1842,   598,    -1,    -1,    -1,    -1,   603,
      -1,    -1,    -1,  1550,  1551,  1552,  1855,    -1,  1857,     6,
      -1,    -1,  1559,  1560,  1561,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1872,    -1,   629,    -1,    -1,    -1,    -1,
      -1,    -1,  1579,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     6,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   658,   659,    -1,    -1,    -1,    -1,
    1909,  1608,    -1,  1610,    -1,    -1,    -1,    -1,    -1,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,    -1,    -1,    -1,   699,     6,    -1,    -1,   703,
     704,    -1,    -1,    -1,    -1,    -1,   710,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1666,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     6,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1698,    -1,    -1,    -1,    -1,   760,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     794,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,    -1,
      -1,    -1,   816,   266,    -1,    -1,    -1,    -1,   822,    -1,
     824,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1783,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1792,    -1,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,   870,    -1,   872,   266,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1829,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,   908,   266,    -1,    13,    14,    -1,
       6,  1858,    -1,    -1,   918,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1871,    -1,    -1,    -1,    -1,   933,
      -1,    -1,  2181,    -1,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
     964,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   976,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,  2240,    -1,    -1,   998,   266,    -1,    -1,    -1,   105,
     106,   107,   108,   109,   110,   111,   112,   113,   114,   115,
     116,   117,    -1,    -1,  2263,   121,   122,   123,   124,    -1,
      -1,   111,  1969,   129,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,   139,   124,    -1,   142,   143,    -1,   145,
     146,    -1,   148,  2292,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2307,  2308,
     166,   151,    -1,    -1,    -1,   155,    -1,    -1,    -1,    -1,
     160,  2320,    -1,    -1,    -1,    -1,    -1,   167,    -1,    -1,
     170,    -1,    -1,    -1,    -1,  2032,     6,    -1,    -1,   195,
     196,   197,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   189,
     190,   191,  2049,   193,   194,   195,    -1,   197,   198,   199,
     200,   201,   202,   203,    -1,   205,   206,   207,   208,    -1,
      -1,    -1,    -1,   213,    -1,    -1,    -1,  1131,    -1,    -1,
      -1,    -1,  2079,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2094,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,   272,    -1,    -1,    -1,
     266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2134,     5,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   294,   295,   296,   297,   298,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    2167,    -1,    -1,   313,   314,   315,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    50,    51,    52,    53,    54,    55,    56,
      57,    58,   332,    -1,    -1,    -1,    63,    64,    65,    66,
      -1,    -1,   342,   343,    71,    72,    73,    74,   348,    -1,
     350,   351,   352,    80,    -1,    82,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1279,  1280,    -1,    -1,    -1,
      -1,    98,    -1,    -1,   101,    -1,   376,   377,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   387,    -1,   389,
     390,    -1,   392,    -1,    -1,    -1,   396,   397,   398,    -1,
      -1,   401,    -1,    -1,    -1,   405,    -1,    -1,    -1,    -1,
      -1,    -1,  2269,    -1,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2303,   447,    -1,    -1,
      -1,    -1,   452,  1367,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   469,
     470,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   484,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   219,   220,   221,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   231,    -1,    -1,   507,   235,    -1,
     237,    -1,   512,    -1,    -1,    -1,   516,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     530,   531,  1446,    -1,  1448,   535,    -1,    -1,    -1,   539,
     540,   541,   542,   543,   544,   545,   546,   547,   548,   549,
     550,   551,   552,   553,   554,   555,   556,   557,   558,   559,
     560,   561,   562,   563,   564,   565,   566,    -1,   568,   569,
      -1,   571,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   582,    -1,    -1,   585,   586,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   598,    -1,
      -1,    -1,    -1,   603,    -1,    -1,    -1,     6,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   627,   628,   629,
     630,   631,   632,   633,   634,    -1,   636,   637,     6,    -1,
      -1,    -1,    -1,    -1,   644,   645,   646,    -1,    -1,    -1,
      -1,    -1,    -1,   653,   654,   655,   656,    -1,   658,   659,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   213,    -1,   677,   678,   679,
    1594,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   689,
     690,    -1,   692,    -1,    -1,   695,    -1,    -1,    -1,   699,
       6,    -1,    -1,   703,   704,   705,    -1,    -1,    -1,   709,
     710,   711,   712,   713,    -1,    -1,   716,    -1,   718,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   728,    -1,
      -1,   731,    -1,   733,   734,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   746,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     760,    -1,    -1,    -1,    -1,    -1,    -1,   767,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   775,   314,   315,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1703,
      -1,    -1,    -1,    -1,   794,    -1,   796,     6,    -1,    -1,
      -1,   801,   802,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   350,   351,    -1,    -1,   816,    -1,   818,   819,
      -1,    -1,   822,    -1,   824,   825,    -1,    -1,    -1,   829,
      -1,   831,    -1,    -1,   834,    -1,    -1,    -1,    -1,    -1,
     840,    -1,    -1,    -1,   844,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,   863,    -1,    -1,    -1,   266,   868,    -1,
     870,    -1,   872,    -1,  1788,  1789,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,
      -1,    -1,  1816,    -1,    -1,    -1,  1820,    -1,   908,   447,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   918,   919,
     920,   921,    -1,    -1,    -1,    -1,    -1,    -1,   928,   929,
     930,    -1,   932,   933,    -1,     6,   936,    -1,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,    -1,    -1,    -1,   964,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   976,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   984,    -1,    -1,    -1,    -1,   989,
      -1,    -1,    -1,    -1,    -1,   995,    -1,    -1,   998,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1006,  1007,    -1,    -1,
      -1,    -1,  1012,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1021,    -1,    -1,  1024,    -1,    -1,    -1,    -1,  1943,
    1944,    -1,    -1,    -1,    -1,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,  1053,    -1,  1055,  1056,   266,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   603,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1078,    -1,
    1994,     7,     8,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1098,    -1,
      -1,    -1,    -1,    -1,    -1,  1105,    -1,    -1,    -1,    -1,
      -1,    -1,  1112,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     658,   659,   474,    -1,    -1,  1125,  1126,    -1,    -1,    -1,
      -1,  1131,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2057,  2058,     8,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1154,    -1,    -1,    -1,    -1,    -1,
      -1,   699,    -1,    -1,  1164,   703,   704,    -1,  2082,    -1,
      -1,    -1,   710,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,  2106,    -1,    -1,   266,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1205,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1215,  1216,  1217,  1218,  1219,
      -1,    -1,   760,    -1,  1224,  1225,    -1,  1227,    -1,    -1,
      -1,   583,    -1,    -1,    -1,     7,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1245,    -1,    -1,    -1,    -1,
    1250,  1251,    -1,    -1,    -1,    -1,   794,    -1,  1258,  1259,
       8,    -1,    -1,    -1,    -1,    -1,    -1,  1267,  1268,    -1,
      -1,    -1,    -1,  1273,  1274,    -1,    -1,    -1,   816,  1279,
    1280,    -1,    -1,    -1,   822,    -1,   824,    -1,   640,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2218,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1315,    -1,    -1,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,  1339,
     266,  1341,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1350,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1362,  1363,    -1,    -1,    -1,  1367,    -1,    -1,
     908,    -1,    -1,    -1,    -1,  1375,    -1,    -1,    -1,    -1,
     918,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,  1399,
      -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,
    1410,    -1,    -1,  1413,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   964,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   976,    -1,
      -1,    -1,  1442,    -1,    -1,  1445,  1446,  1447,  1448,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1456,    -1,    -1,  1459,
     998,  1461,    -1,    -1,  1464,  1465,    -1,    -1,  1468,  1469,
    1470,    -1,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,  1493,   266,    -1,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,
      -1,    -1,    -1,    -1,    -1,   877,   878,   879,   880,   881,
     882,   883,   884,   885,   886,   887,   888,    -1,   890,   891,
     892,   893,    -1,   895,   896,   897,   898,    -1,    -1,    -1,
      -1,    13,    14,    -1,    -1,    -1,    -1,    -1,  1558,   911,
      -1,   913,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1569,
    1570,  1571,   924,    -1,    -1,    -1,    -1,    -1,    -1,  1579,
      -1,  1581,    -1,    -1,    -1,    -1,   938,   939,  1588,    -1,
      -1,    -1,    -1,  1131,  1594,   947,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1603,  1604,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1614,  1615,  1616,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1625,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1635,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,  1656,    -1,    -1,   121,
     122,   123,   124,    -1,  1664,  1665,    -1,   129,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   138,   139,    -1,    -1,
     142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1696,    -1,    -1,    -1,
      -1,    -1,    -1,  1703,   166,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1064,  1065,  1066,    -1,    -1,    -1,  1070,  1071,
      -1,    -1,  1074,  1075,  1076,  1077,    -1,  1079,    -1,    -1,
      -1,    -1,  1084,   195,   196,   197,    -1,    -1,    -1,    -1,
      -1,  1279,  1280,    -1,    -1,    -1,  1746,  1747,  1748,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     8,
      -1,    -1,    -1,  1763,    -1,    -1,    -1,    -1,  1768,  1769,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1781,    -1,    -1,    -1,    -1,    -1,    -1,  1788,  1789,
    1790,    -1,    -1,    -1,    -1,     8,    -1,    -1,  1798,  1799,
    1800,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     272,  1163,    -1,  1165,    -1,    -1,  1816,    -1,    -1,    -1,
    1820,  1821,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1367,
      -1,    -1,    -1,  1833,  1834,    -1,    -1,  1837,    -1,    -1,
    1840,    -1,    -1,    -1,  1844,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1854,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1864,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1878,    -1,
      -1,    -1,    -1,  1883,  1884,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1898,    -1,
      -1,  1901,  1902,    -1,    -1,  1905,    -1,    -1,  1446,    -1,
    1448,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1276,    -1,  1926,    -1,    -1,    -1,
      -1,    -1,  1932,  1933,  1934,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1943,  1944,    -1,    -1,    -1,    -1,    -1,
    1950,  1951,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1962,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1974,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1989,
    1990,    -1,    -1,  1993,  1994,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2029,
    2030,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,    -1,
      -1,    -1,  2052,   266,    -1,    -1,  1594,  2057,  2058,  2059,
      -1,    -1,    -1,    -1,  2064,    -1,    -1,    -1,  2068,    -1,
    1422,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2082,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2095,  2096,    -1,    -1,    -1,
      -1,    -1,    -1,  2103,    -1,    -1,  2106,    -1,    -1,    -1,
      -1,    28,    -1,    30,  1466,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2131,    -1,    -1,    -1,    -1,    -1,  2137,    -1,    -1,
    2140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1500,  1501,
    1502,  1503,  1504,  1505,  1506,  2155,    -1,  2157,    -1,  1511,
    1512,    -1,    -1,    -1,    -1,    -1,  1518,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2175,  1528,    -1,    -1,    -1,
    1532,    -1,    -1,  1535,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1546,    -1,    -1,    -1,  2198,  2199,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2213,    -1,    -1,    -1,    -1,  2218,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,     8,    -1,    -1,    -1,
      -1,  2231,    -1,    -1,   151,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2242,    -1,    -1,    -1,  2246,    -1,    -1,    -1,
    1788,  1789,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2267,    -1,  1621,
      -1,  1623,  2272,    -1,    -1,  1627,    -1,  1629,  1816,    -1,
      -1,    -1,  1820,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
       8,    -1,    -1,    -1,    -1,    -1,    -1,  2297,  2298,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1660,   226,
     227,   228,   229,   230,   231,   232,   233,   234,   235,   236,
     237,   238,   239,   240,   241,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,    -1,   259,   260,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   270,   271,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,     4,    -1,     6,    -1,   286,
     287,    10,    11,    12,    -1,    -1,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    -1,    -1,  1943,  1944,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1770,    -1,
      59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   149,    -1,  1994,    96,    97,    -1,
      99,    -1,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,   400,   266,    -1,    -1,    -1,    -1,    -1,
     407,   408,   409,    -1,    -1,    -1,   413,   414,   415,   416,
     417,   418,   419,    -1,   421,    -1,    -1,    -1,    -1,   426,
     427,    -1,    -1,   430,    -1,    -1,    -1,    -1,    -1,  2057,
    2058,    -1,  1874,    -1,    -1,  1877,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,  2082,    -1,    -1,    -1,   266,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,  2106,    -1,
      -1,   266,    -1,    -1,    -1,    -1,    -1,  1929,  1930,   218,
      -1,    -1,    -1,   222,  1936,    -1,    -1,    -1,    -1,   228,
     229,   230,    -1,   232,   233,   234,    -1,    -1,    -1,   238,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   255,   256,    -1,    -1,
      -1,    -1,    -1,   262,    -1,    -1,    -1,    -1,   267,    -1,
      -1,    -1,    -1,    -1,    -1,   274,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1999,  2000,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,    -1,   268,    -1,   270,    -1,    -1,    -1,    -1,
    2218,    -1,   277,    -1,    -1,    -1,    -1,    -1,     3,     4,
       5,    -1,    -1,     8,   611,    10,    11,    12,  2050,    -1,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    -1,    -1,    -1,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    -1,    -1,    71,    72,    73,    74,
      -1,    -1,    77,    78,    79,    80,    -1,    82,    83,    84,
      85,    -1,    -1,    88,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    96,    97,    98,    99,    -1,   101,    -1,    -1,    -1,
     105,    -1,    -1,   108,    -1,    -1,   111,    -1,   113,    -1,
      -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,   124,
     125,   126,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   138,    -1,   140,   141,    -1,   143,    -1,
     145,    -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,   154,
     155,   156,   157,   158,   159,   160,   161,   162,   163,   164,
     165,    -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,    -1,
     175,    -1,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,   200,   268,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   277,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   218,   219,   220,   221,   222,   223,    -1,
      -1,    -1,    -1,   228,   229,   230,   231,   232,   233,   234,
     235,    -1,   237,   238,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2286,    -1,    -1,    -1,    -1,    -1,
     255,   256,    -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,
      -1,    -1,   267,    -1,    -1,    -1,    -1,   272,    -1,   274,
      -1,    -1,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
       3,     4,     5,    -1,   266,     8,    -1,    10,    11,    12,
     272,    -1,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    46,    -1,   942,    -1,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    -1,    -1,    71,    72,
      73,    74,    -1,    -1,    77,    78,    79,    80,   975,    82,
      83,    84,    85,    -1,    -1,    88,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    96,    97,    98,    99,    -1,   101,    -1,
      -1,    -1,   105,    -1,    -1,   108,    -1,    -1,   111,    -1,
     113,    -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,
      -1,   124,   125,   126,    -1,    -1,   129,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   138,    -1,   140,   141,    -1,
     143,    -1,   145,    -1,    -1,   148,    -1,    -1,    -1,    -1,
      -1,   154,   155,   156,   157,   158,   159,   160,   161,   162,
     163,   164,   165,    -1,    -1,    -1,   169,    -1,    -1,    -1,
      -1,    -1,   175,    -1,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,   200,   268,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   277,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   218,   219,   220,   221,   222,
     223,    -1,    -1,    -1,    -1,   228,   229,   230,   231,   232,
     233,   234,   235,    -1,   237,   238,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   255,   256,    -1,    -1,    -1,    -1,    -1,   262,
    1157,    -1,    -1,    -1,   267,     3,     4,     5,    -1,    -1,
      -1,   274,    10,    11,    12,    -1,    -1,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    46,    -1,
      -1,    -1,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    -1,    -1,    71,    72,    73,    74,    -1,    -1,    77,
      78,    79,    80,    -1,    82,    83,    84,    85,    -1,    -1,
      88,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,
      98,    99,    -1,   101,    -1,    -1,  1263,   105,    -1,    -1,
     108,    -1,    -1,   111,    -1,   113,    -1,    -1,    -1,    -1,
      -1,    -1,   120,    -1,    -1,    -1,   124,   125,   126,    -1,
      -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     138,    -1,   140,   141,    -1,   143,    -1,   145,    -1,    -1,
     148,    -1,    -1,    -1,    -1,    -1,   154,   155,   156,   157,
     158,   159,   160,   161,   162,   163,   164,   165,    -1,    -1,
      -1,   169,    -1,    -1,    -1,    -1,    -1,   175,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,    -1,   200,    -1,    -1,    -1,   272,    -1,    -1,    -1,
      -1,   277,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     218,   219,   220,   221,   222,   223,    -1,    -1,    -1,    -1,
     228,   229,   230,   231,   232,   233,   234,   235,    -1,   237,
     238,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,   256,    -1,
      -1,    -1,    -1,    -1,   262,    -1,  1423,  1424,    -1,   267,
       3,     4,     5,   271,    -1,    -1,   274,    10,    11,    12,
      -1,    -1,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    46,    -1,    -1,    -1,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    -1,    -1,    71,    72,
      73,    74,    -1,    -1,    77,    78,    79,    80,    -1,    82,
      83,    84,    85,    -1,    -1,    88,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    96,    97,    98,    99,    -1,   101,    -1,
      -1,    -1,   105,  1530,    -1,   108,    -1,    -1,   111,    -1,
     113,    -1,  1539,    -1,    -1,    -1,    -1,   120,    -1,    -1,
      -1,   124,   125,   126,    -1,    -1,   129,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   138,    -1,   140,   141,    -1,
     143,    -1,   145,    -1,    -1,   148,    -1,    -1,    -1,    -1,
      -1,   154,   155,   156,   157,   158,   159,   160,   161,   162,
     163,   164,   165,    -1,    -1,    -1,   169,    -1,    -1,    -1,
      -1,    -1,   175,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,    -1,   200,    -1,    -1,
      -1,   272,    -1,    -1,    -1,    -1,   277,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   218,   219,   220,   221,   222,
     223,    -1,    -1,    -1,    -1,   228,   229,   230,   231,   232,
     233,   234,   235,    -1,   237,   238,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   255,   256,    -1,    -1,    -1,    -1,    -1,   262,
      -1,    -1,    -1,    -1,   267,     3,     4,     5,   271,     7,
      -1,   274,    10,    11,    12,  1702,    -1,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      -1,    -1,    -1,    71,    72,    73,    74,    -1,    -1,    -1,
      -1,    -1,    80,    -1,    82,    83,    84,    85,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,
      98,    99,    -1,   101,    -1,    -1,    -1,   105,     4,     5,
     108,    -1,    -1,   111,    -1,   113,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   124,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,   145,    -1,   266,
      -1,   268,    -1,   270,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    -1,    -1,    -1,    -1,    63,    64,    65,
      66,    -1,    -1,    -1,    -1,    71,    72,    73,    74,    -1,
      -1,    -1,    -1,    -1,    80,    -1,    82,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    98,    -1,    -1,   101,    -1,    -1,    -1,   105,
      -1,    -1,   108,   211,    -1,   111,    -1,   113,    -1,    -1,
     218,   219,   220,   221,   222,    -1,    -1,    -1,   124,    -1,
     228,   229,   230,   231,   232,   233,   234,   235,    -1,   237,
     238,    -1,   240,   241,   242,   243,    -1,    -1,    -1,   145,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,   256,    -1,
      -1,    -1,    -1,    -1,   262,    -1,   264,   265,    -1,   267,
      -1,   269,     3,     4,     5,   273,   274,    -1,    -1,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   219,   220,   221,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,   231,    67,    68,    -1,   235,
      -1,   237,   238,    -1,    -1,    -1,    77,    78,    79,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    88,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,    -1,
      -1,    -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,
     111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,
      -1,    -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,
     141,    -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,
      -1,    -1,    -1,   154,   155,   156,   157,   158,   159,   160,
     161,   162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,
      -1,    -1,    -1,    -1,   175,    -1,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,   200,
     268,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   277,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,    -1,    -1,
      -1,   222,   223,    -1,    -1,    -1,    -1,   228,   229,   230,
      -1,   232,   233,   234,    -1,    -1,    -1,   238,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   255,   256,    -1,    -1,    -1,    -1,
      -1,   262,    -1,    -1,    -1,    -1,   267,     3,     4,    -1,
     271,    -1,     8,   274,    10,    11,    12,    -1,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,    -1,
      -1,    67,    68,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    77,    78,    79,    -1,    -1,    -1,    83,    84,    85,
      -1,    -1,    88,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      96,    97,    -1,    99,    -1,    -1,    -1,    -1,    -1,   105,
      -1,    -1,   108,    -1,    -1,   111,    -1,   113,    -1,    -1,
      -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,   124,   125,
     126,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,    -1,   140,   141,    -1,   143,    -1,   145,
      -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,   154,   155,
     156,   157,   158,   159,   160,   161,   162,   163,   164,   165,
      -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,    -1,   175,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   200,    -1,    -1,    -1,   272,    -1,
      -1,    -1,    -1,   277,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   218,    -1,    -1,    -1,   222,   223,    -1,    -1,
      -1,    -1,   228,   229,   230,    -1,   232,   233,   234,    -1,
      -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,
     256,    -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,    -1,
      -1,   267,     3,     4,     5,    -1,   272,    -1,   274,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    68,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    77,    78,    79,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    88,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,    -1,
      -1,    -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,
     111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,
      -1,    -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,
     141,    -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,
      -1,    -1,    -1,   154,   155,   156,   157,   158,   159,   160,
     161,   162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,
      -1,    -1,    -1,    -1,   175,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   200,
      -1,    -1,    -1,   272,    -1,    -1,    -1,    -1,   277,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,    -1,    -1,
      -1,   222,   223,    -1,    -1,    -1,    -1,   228,   229,   230,
      -1,   232,   233,   234,    -1,    -1,    -1,   238,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   255,   256,    -1,    -1,    -1,    -1,
      -1,   262,    -1,    -1,    -1,    -1,   267,     3,     4,    -1,
     271,    -1,    -1,   274,    10,    11,    12,    -1,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,    -1,
      -1,    67,    68,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    77,    78,    79,    -1,    -1,    -1,    83,    84,    85,
      -1,    -1,    88,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      96,    97,    -1,    99,    -1,    -1,    -1,    -1,    -1,   105,
      -1,    -1,   108,    -1,    -1,   111,    -1,   113,    -1,    -1,
      -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,   124,   125,
     126,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,    -1,   140,   141,    -1,   143,    -1,   145,
      -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,   154,   155,
     156,   157,   158,   159,   160,   161,   162,   163,   164,   165,
      -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,    -1,   175,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   200,    -1,    -1,    -1,   272,    -1,
      -1,    -1,    -1,   277,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   218,    -1,    -1,    -1,   222,   223,    -1,    -1,
      -1,    -1,   228,   229,   230,    -1,   232,   233,   234,    -1,
      -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,
     256,    -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,    -1,
      -1,   267,     3,     4,    -1,   271,    -1,    -1,   274,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    68,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    77,    78,    79,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    88,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,    -1,
      -1,    -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,
     111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,
      -1,    -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,
     141,    -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,
      -1,    -1,    -1,   154,   155,   156,   157,   158,   159,   160,
     161,   162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,
      -1,    -1,    -1,    -1,   175,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   200,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   277,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,    -1,    -1,
      -1,   222,   223,    -1,    -1,    -1,    -1,   228,   229,   230,
      -1,   232,   233,   234,    -1,    -1,    -1,   238,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   255,   256,    -1,    -1,    -1,    -1,
      -1,   262,    -1,    -1,    -1,    -1,   267,     3,     4,    -1,
     271,    -1,    -1,   274,    10,    11,    12,    -1,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,    -1,
      -1,    67,    68,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    77,    78,    79,    -1,    -1,    -1,    83,    84,    85,
      -1,    -1,    88,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      96,    97,    -1,    99,    -1,    -1,    -1,    -1,    -1,   105,
      -1,    -1,   108,    -1,    -1,   111,    -1,   113,    -1,    -1,
      -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,   124,   125,
     126,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,    -1,   140,   141,    -1,   143,    -1,   145,
      -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,   154,   155,
     156,   157,   158,   159,   160,   161,   162,   163,   164,   165,
      -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,    -1,   175,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   200,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   277,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   218,    -1,    -1,    -1,   222,   223,    -1,    -1,
      -1,    -1,   228,   229,   230,    -1,   232,   233,   234,    -1,
      -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,
     256,    -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,    -1,
      -1,   267,     3,     4,    -1,   271,    -1,    -1,   274,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    68,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    77,    78,    79,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    88,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,    -1,
      -1,    -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,
     111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,
      -1,    -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,
     141,    -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,
      -1,    -1,    -1,   154,   155,   156,   157,   158,   159,   160,
     161,   162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,
      -1,    -1,    -1,    -1,   175,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   200,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   277,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,    -1,    -1,
      -1,   222,   223,    -1,    -1,    -1,    -1,   228,   229,   230,
      -1,   232,   233,   234,    -1,    -1,    -1,   238,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   255,   256,    -1,    -1,    -1,    -1,
      -1,   262,    -1,    -1,    -1,    -1,   267,     3,     4,    -1,
      -1,   272,    -1,   274,    10,    11,    12,    -1,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,    -1,
      -1,    67,    68,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    77,    78,    79,    -1,    -1,    -1,    83,    84,    85,
      -1,    -1,    88,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      96,    97,    -1,    99,    -1,    -1,    -1,    -1,    -1,   105,
      -1,    -1,   108,    -1,    -1,   111,    -1,   113,    -1,    -1,
      -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,   124,   125,
     126,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,    -1,   140,   141,    -1,   143,    -1,   145,
      -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,   154,   155,
     156,   157,   158,   159,   160,   161,   162,   163,   164,   165,
      -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,    -1,   175,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   200,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   277,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   218,    -1,    -1,    -1,   222,   223,    -1,    -1,
      -1,    -1,   228,   229,   230,    -1,   232,   233,   234,    -1,
      -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,
     256,    -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,    -1,
      -1,   267,     3,     4,    -1,   271,    -1,    -1,   274,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    68,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    77,    78,    79,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    88,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,    -1,
      -1,    -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,
     111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,
      -1,    -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,
     141,    -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,
      -1,    -1,    -1,   154,   155,   156,   157,   158,   159,   160,
     161,   162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,
      -1,    -1,    -1,    -1,   175,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   200,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   277,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,    -1,    -1,
      -1,   222,   223,    -1,    -1,    -1,    -1,   228,   229,   230,
      -1,   232,   233,   234,    -1,    -1,    -1,   238,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   255,   256,    -1,    -1,    -1,    -1,
      -1,   262,    -1,    -1,    -1,    -1,   267,     3,     4,    -1,
     271,    -1,    -1,   274,    10,    11,    12,    -1,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,    -1,
      -1,    67,    68,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    77,    78,    79,    -1,    -1,    -1,    83,    84,    85,
      -1,    -1,    88,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      96,    97,    -1,    99,    -1,    -1,    -1,    -1,    -1,   105,
      -1,    -1,   108,    -1,    -1,   111,    -1,   113,    -1,    -1,
      -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,   124,   125,
     126,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,    -1,   140,   141,    -1,   143,    -1,   145,
      -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,   154,   155,
     156,   157,   158,   159,   160,   161,   162,   163,   164,   165,
      -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,    -1,   175,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   200,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   277,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   218,    -1,    -1,    -1,   222,   223,    -1,    -1,
      -1,    -1,   228,   229,   230,    -1,   232,   233,   234,    -1,
      -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,
     256,    -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,    -1,
      -1,   267,     3,     4,    -1,   271,    -1,     8,   274,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    68,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    77,    78,    79,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    88,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,    -1,
      -1,    -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,
     111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,
      -1,    -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,
     141,    -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,
      -1,    -1,    -1,   154,   155,   156,   157,   158,   159,   160,
     161,   162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,
      -1,    -1,    -1,    -1,   175,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   200,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   277,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,    -1,    -1,
      -1,   222,   223,    -1,    -1,    -1,    -1,   228,   229,   230,
      -1,   232,   233,   234,    -1,    -1,    -1,   238,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   255,   256,    -1,    -1,    -1,    -1,
      -1,   262,     3,     4,    -1,    -1,   267,    -1,    -1,    10,
      11,    12,    -1,   274,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    68,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    77,    78,    79,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    88,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,    -1,
      -1,    -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,
     111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,
      -1,    -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,
     141,    -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,
      -1,    -1,    -1,   154,   155,   156,   157,   158,   159,   160,
     161,   162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,
      -1,    -1,    -1,    -1,   175,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   200,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   277,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,    -1,    -1,
      -1,   222,   223,    -1,    -1,    -1,    -1,   228,   229,   230,
      -1,   232,   233,   234,    -1,    -1,    -1,   238,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   255,   256,    -1,    -1,    -1,    -1,
      -1,   262,    -1,    -1,    -1,    -1,   267,     3,     4,    -1,
      -1,   272,    -1,   274,    10,    11,    12,    -1,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,    -1,
      -1,    67,    68,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    77,    78,    79,    -1,    -1,    -1,    83,    84,    85,
      -1,    -1,    88,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      96,    97,    -1,    99,    -1,    -1,    -1,    -1,    -1,   105,
      -1,    -1,   108,    -1,    -1,   111,    -1,   113,    -1,    -1,
      -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,   124,   125,
     126,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,    -1,   140,   141,    -1,   143,    -1,   145,
      -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,   154,   155,
     156,   157,   158,   159,   160,   161,   162,   163,   164,   165,
      -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,    -1,   175,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,   200,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   277,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   218,    -1,    -1,    -1,   222,   223,    -1,    -1,
      -1,    -1,   228,   229,   230,    -1,   232,   233,   234,    -1,
      -1,    -1,   238,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,
     256,    -1,    -1,    -1,    -1,    -1,   262,     3,     4,     5,
      -1,   267,    -1,    -1,    10,    11,    12,    -1,   274,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    -1,    -1,    -1,    71,    72,    73,    74,    -1,
      -1,    -1,    -1,    -1,    80,    -1,    82,    83,    84,    85,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      96,    97,    98,    99,    -1,   101,     3,     4,     5,    -1,
      -1,    -1,    -1,    10,    11,    12,    -1,    -1,    15,    16,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    -1,    -1,    -1,    71,    72,    73,    74,    -1,    -1,
      -1,    -1,    -1,    80,    -1,    82,    83,    84,    85,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,
      97,    98,    99,    -1,   101,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   218,   219,   220,   221,   222,    -1,    -1,    -1,
      -1,    -1,   228,   229,   230,   231,   232,   233,   234,   235,
      -1,   237,   238,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,
     256,    -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,    -1,
      -1,   267,    -1,    -1,    -1,   271,    -1,    -1,   274,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   277,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   218,   219,   220,   221,   222,    -1,    -1,    -1,    -1,
      -1,   228,   229,   230,   231,   232,   233,   234,   235,    -1,
     237,   238,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,   256,
      -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,    -1,    -1,
     267,     3,     4,     5,   271,    -1,    -1,   274,    10,    11,
      12,    -1,    -1,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    59,    60,    61,
      62,    63,    64,    65,    66,    67,    -1,    -1,    -1,    71,
      72,    73,    74,    -1,    -1,    -1,    -1,    -1,    80,    -1,
      82,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    96,    97,    98,    99,    -1,   101,
       3,     4,     5,    -1,    -1,    -1,    -1,    10,    11,    12,
      -1,    -1,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    -1,    -1,    -1,    71,    72,
      73,    74,    -1,    -1,    -1,    -1,    -1,    80,    -1,    82,
      83,    84,    85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    96,    97,    98,    99,    -1,   101,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   218,   219,   220,   221,
     222,    -1,    -1,    -1,    -1,    -1,   228,   229,   230,   231,
     232,   233,   234,   235,    -1,   237,   238,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   255,   256,    -1,    -1,    -1,    -1,    -1,
     262,    -1,    -1,    -1,    -1,   267,    -1,    -1,    -1,   271,
      -1,    -1,   274,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   277,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   218,   219,   220,   221,   222,
      -1,    -1,    -1,    -1,    -1,   228,   229,   230,   231,   232,
     233,   234,   235,    -1,   237,   238,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   255,   256,    -1,    -1,    -1,    -1,    -1,   262,
       3,     4,    -1,    -1,   267,    -1,    -1,    10,    11,    12,
      -1,   274,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,
      -1,    -1,    -1,    -1,    67,    13,    14,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      83,    84,    85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
       3,     4,    -1,    96,    97,    -1,    99,    10,    11,    12,
      -1,    -1,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,
      -1,    -1,    -1,    -1,    67,    -1,    -1,   105,   106,   107,
     108,   109,   110,   111,   112,   113,   114,   115,   116,   117,
      83,    84,    85,   121,   122,   123,   124,    -1,    -1,    -1,
      -1,   129,    -1,    96,    97,    -1,    99,    -1,    -1,    -1,
     138,   139,    -1,    -1,   142,   143,    -1,   145,   146,    -1,
     148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   218,    -1,    -1,   166,   222,
      -1,    -1,    -1,    -1,    -1,   228,   229,   230,    -1,   232,
     233,   234,    -1,    -1,    -1,   238,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   195,   196,   197,
      -1,    -1,   255,   256,    -1,    -1,    -1,    -1,    -1,   262,
      -1,    -1,    -1,    -1,   267,    -1,    -1,    -1,   271,    -1,
      -1,   274,    -1,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   218,   277,    -1,    -1,   222,
      -1,    -1,    -1,    -1,    -1,   228,   229,   230,    -1,   232,
     233,   234,    -1,    -1,   272,   238,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   255,   256,    -1,    -1,    -1,    -1,    -1,   262,
      -1,    -1,    -1,    -1,   267,     3,     4,    -1,   271,    -1,
       8,   274,    10,    11,    12,    -1,    -1,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,
      13,    14,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     3,     4,    -1,    96,    97,
      -1,    99,    10,    11,    12,    -1,    -1,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,
      -1,    -1,   105,   106,   107,   108,   109,   110,   111,   112,
     113,   114,   115,   116,   117,    83,    84,    85,   121,   122,
     123,   124,    -1,    -1,    -1,    -1,   129,    -1,    96,    97,
      -1,    99,    -1,    -1,    -1,   138,   139,    -1,    -1,   142,
     143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     218,    -1,    -1,   166,   222,    -1,    -1,    -1,    -1,    -1,
     228,   229,   230,    -1,   232,   233,   234,    -1,    -1,    -1,
     238,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   195,   196,   197,    -1,    -1,   255,   256,    -1,
      -1,    -1,    -1,    -1,   262,    -1,    -1,    -1,    -1,   267,
      -1,    -1,    -1,    -1,    -1,    -1,   274,    -1,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     218,   277,    -1,    -1,   222,    -1,    -1,    -1,    -1,    -1,
     228,   229,   230,    -1,   232,   233,   234,    -1,    -1,   272,
     238,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,   256,    -1,
      -1,    -1,    -1,    -1,   262,     3,     4,    -1,     6,   267,
     268,    -1,    10,    11,    12,    -1,   274,    15,    16,    17,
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
      -1,    -1,    13,    14,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,    -1,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
     218,    -1,   266,    -1,   222,    -1,    -1,    -1,    -1,    -1,
     228,   229,   230,   277,   232,   233,   234,    -1,    -1,    -1,
     238,    -1,    -1,    -1,   105,   106,   107,   108,   109,   110,
     111,   112,   113,   114,   115,   116,   117,   255,   256,    -1,
     121,   122,   123,   124,   262,    -1,    -1,    -1,   129,   267,
      -1,    -1,    -1,    -1,    -1,    -1,   274,   138,   139,    -1,
      -1,   142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   166,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,    -1,    -1,
      -1,   222,    -1,    -1,    -1,    -1,    -1,   228,   229,   230,
      -1,   232,   233,   234,   195,   196,   197,   238,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   255,   256,    -1,    -1,    -1,    -1,
      -1,   262,     3,     4,    -1,     6,   267,    -1,    -1,    10,
      11,    12,    -1,   274,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   272,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    13,    14,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,     3,     4,    -1,    96,    97,    -1,    99,    10,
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
      -1,    -1,    -1,   274,    -1,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,   277,    -1,
      -1,   222,    -1,    -1,    -1,    -1,    -1,   228,   229,   230,
      -1,   232,   233,   234,    -1,    -1,   272,   238,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   255,   256,    -1,    -1,    -1,    -1,
      -1,   262,     3,     4,    -1,    -1,   267,   268,    -1,    10,
      11,    12,    -1,   274,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    13,    14,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,     3,     4,    -1,    96,    97,    -1,    99,    10,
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
      -1,   262,    -1,    -1,    -1,    -1,   267,   268,    -1,    -1,
      -1,    -1,    -1,   274,    -1,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   218,   277,    -1,
      -1,   222,    -1,    -1,    -1,    -1,    -1,   228,   229,   230,
      -1,   232,   233,   234,    -1,    -1,   272,   238,    -1,    -1,
      -1,    -1,    13,    14,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   255,   256,    -1,    -1,    -1,    -1,
      -1,   262,    -1,    -1,    -1,    -1,   267,     3,     4,    -1,
     271,    -1,    -1,   274,    10,    11,    12,    -1,    -1,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    13,    14,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,    -1,
      -1,    67,    -1,    -1,   105,   106,   107,   108,   109,   110,
     111,   112,   113,   114,   115,   116,   117,    83,    84,    85,
     121,   122,   123,   124,    -1,    -1,    -1,    -1,   129,    -1,
      96,    97,    -1,    99,    -1,    -1,    -1,   138,   139,    -1,
      -1,   142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   166,    -1,    -1,   105,   106,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     117,    -1,    -1,    -1,   121,   122,   123,   124,    -1,    -1,
      -1,    -1,   129,    -1,   195,   196,   197,    -1,    -1,    -1,
      -1,   138,   139,    -1,    -1,   142,   143,    -1,   145,   146,
      -1,   148,    -1,    -1,    -1,    -1,    -1,    13,    14,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   166,
      -1,    -1,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,   218,    -1,   266,    -1,   222,    -1,   195,   196,
     197,    -1,   228,   229,   230,   277,   232,   233,   234,    -1,
      -1,   272,   238,    -1,    -1,    -1,    -1,    -1,    -1,    13,
      14,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   255,
     256,    -1,    -1,    -1,    -1,    -1,   262,    -1,    -1,    -1,
      -1,   267,    -1,    -1,    -1,    -1,    -1,    -1,   274,   105,
     106,   107,   108,   109,   110,   111,   112,   113,   114,   115,
     116,   117,    -1,    -1,    -1,   121,   122,   123,   124,    -1,
      -1,    -1,    -1,   129,    -1,   272,    -1,    -1,    -1,    -1,
      -1,    -1,   138,   139,    -1,    -1,   142,   143,    -1,   145,
     146,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     166,   105,   106,   107,   108,   109,   110,   111,   112,   113,
     114,   115,   116,   117,    -1,    -1,    -1,   121,   122,   123,
     124,    13,    14,    -1,    -1,   129,    -1,    -1,    -1,   195,
     196,   197,    -1,    -1,   138,   139,    -1,    -1,   142,   143,
      -1,   145,   146,    -1,   148,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   166,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,    -1,    -1,    13,    14,   266,    -1,    -1,    -1,    -1,
      -1,   195,   196,   197,    -1,    -1,   277,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   272,    -1,    -1,    -1,
      -1,    -1,    -1,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,    -1,    -1,    -1,   121,
     122,   123,   124,    -1,    -1,    -1,    -1,   129,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   138,   139,    -1,    -1,
     142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   272,    -1,
      -1,    -1,    -1,    -1,   166,   105,   106,   107,   108,   109,
     110,   111,   112,   113,   114,   115,   116,   117,    -1,    -1,
      -1,   121,   122,   123,   124,    13,    14,    -1,    -1,   129,
      -1,    -1,    -1,   195,   196,   197,    -1,    -1,   138,   139,
      -1,    -1,   142,   143,    -1,   145,   146,    -1,   148,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   166,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,    -1,    -1,    13,    14,   266,
      -1,    -1,    -1,    -1,    -1,   195,   196,   197,    -1,    -1,
     277,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     272,    -1,    -1,    -1,    -1,    -1,    -1,   105,   106,   107,
     108,   109,   110,   111,   112,   113,   114,   115,   116,   117,
      -1,    -1,    -1,   121,   122,   123,   124,    -1,    -1,    -1,
      -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     138,   139,    -1,    -1,   142,   143,    -1,   145,   146,    -1,
     148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   272,    -1,    -1,    -1,    -1,    -1,   166,   105,
     106,   107,   108,   109,   110,   111,   112,   113,   114,   115,
     116,   117,    -1,    -1,    -1,   121,   122,   123,   124,    13,
      14,    -1,    -1,   129,    -1,    -1,    -1,   195,   196,   197,
      -1,    -1,   138,   139,    -1,    -1,   142,   143,    -1,   145,
     146,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     166,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,    -1,
      -1,    13,    14,   266,    -1,    -1,    -1,    -1,    -1,   195,
     196,   197,    -1,    -1,   277,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   272,    -1,    -1,    -1,    -1,    -1,
      -1,   105,   106,   107,   108,   109,   110,   111,   112,   113,
     114,   115,   116,   117,    -1,    -1,    -1,   121,   122,   123,
     124,    -1,    -1,    -1,    -1,   129,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   138,   139,    -1,    -1,   142,   143,
      -1,   145,   146,    -1,   148,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   272,    -1,    -1,    -1,
      -1,    -1,   166,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,    -1,    -1,    -1,   121,
     122,   123,   124,    13,    14,    -1,    -1,   129,    -1,    -1,
      -1,   195,   196,   197,    -1,    -1,   138,   139,    -1,    -1,
     142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   166,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    13,    14,   266,    -1,    -1,
      -1,    -1,    -1,   195,   196,   197,    -1,    -1,   277,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   272,    -1,
      -1,    -1,    -1,    -1,    -1,   105,   106,   107,   108,   109,
     110,   111,   112,   113,   114,   115,   116,   117,    -1,    -1,
      -1,   121,   122,   123,   124,    -1,    -1,    -1,    -1,   129,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,   139,
      -1,    -1,   142,   143,    -1,   145,   146,    -1,   148,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     272,    -1,    -1,    -1,    -1,    -1,   166,   105,   106,   107,
     108,   109,   110,   111,   112,   113,   114,   115,   116,   117,
      -1,    -1,    -1,   121,   122,   123,   124,    13,    14,    -1,
      -1,   129,    -1,    -1,    -1,   195,   196,   197,    -1,    -1,
     138,   139,    -1,    -1,   142,   143,    -1,   145,   146,    -1,
     148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   166,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,    -1,    -1,    -1,
      -1,   266,    -1,    -1,    -1,    -1,    -1,   195,   196,   197,
      -1,    -1,   277,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   272,    -1,    -1,    -1,    -1,    -1,    -1,   105,
     106,   107,   108,   109,   110,   111,   112,   113,   114,   115,
     116,   117,    -1,    -1,    -1,   121,   122,   123,   124,    -1,
      -1,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,   139,    -1,    -1,   142,   143,    -1,   145,
     146,    -1,   148,    -1,    -1,    -1,    -1,    -1,     0,     1,
      -1,    -1,     4,    -1,   272,    -1,    -1,    -1,    -1,    -1,
     166,    13,    14,    -1,    -1,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,   195,
     196,   197,    -1,    -1,    -1,    47,    48,    49,   277,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    68,    69,    70,    -1,
      -1,    -1,    -1,    75,    76,    -1,    -1,    -1,    -1,    81,
      -1,    -1,    -1,    -1,    86,    87,    88,    89,    90,    91,
      92,    -1,    94,    95,    -1,    97,    -1,    -1,    -1,    -1,
     102,   103,   104,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,   272,    -1,   120,   121,
     122,   123,   124,    -1,    -1,   127,    -1,   129,    -1,   131,
     132,    -1,   134,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,    -1,    -1,   150,   151,
     152,    -1,   154,   155,   156,   157,   158,   159,   160,   161,
     162,   163,   164,   165,   166,   167,   168,   169,   170,   171,
     172,   173,   174,   175,   176,   177,   178,   179,    -1,    -1,
      -1,   183,   184,   185,    -1,    -1,    -1,   189,    -1,    -1,
      -1,    -1,   194,   195,   196,   197,    -1,    -1,   200,    -1,
     202,    -1,   204,   205,   206,   207,   208,   209,   210,   211,
     212,   213,   214,   215,   216,   217,    -1,     4,    -1,    -1,
      -1,    -1,   224,   225,   226,   227,    13,    14,    -1,    -1,
      -1,    -1,    -1,    -1,   236,    -1,   238,   239,    -1,    -1,
      -1,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,    -1,
      47,    48,    49,   266,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   277,    -1,    -1,    -1,    -1,    -1,
      -1,    68,    69,    70,    -1,    -1,    -1,    -1,    75,    76,
      -1,    -1,    -1,    -1,    81,    -1,    -1,    -1,    -1,    86,
      87,    88,    89,    90,    91,    92,    -1,    94,    95,    -1,
      97,    -1,    -1,    -1,    -1,   102,   103,   104,   105,   106,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     117,    -1,    -1,   120,   121,   122,   123,   124,    -1,    -1,
     127,    -1,   129,    -1,   131,   132,    -1,   134,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   145,   146,
     147,    -1,    -1,   150,   151,   152,    -1,   154,   155,   156,
     157,   158,   159,   160,   161,   162,   163,   164,   165,   166,
     167,   168,   169,   170,   171,   172,   173,   174,   175,   176,
     177,   178,   179,    -1,    -1,    -1,   183,   184,   185,    -1,
      -1,    -1,   189,    -1,    -1,    -1,    -1,   194,   195,   196,
     197,     4,     5,   200,    -1,   202,    -1,   204,   205,   206,
     207,   208,   209,   210,   211,   212,   213,   214,   215,   216,
     217,    -1,    -1,    -1,    -1,    -1,    -1,   224,   225,   226,
     227,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   236,
      -1,   238,   239,    -1,    -1,    -1,    -1,    50,    51,    52,
      53,    54,    55,    56,    57,    58,     4,     5,    -1,    -1,
      63,    64,    65,    66,    -1,    -1,    13,    14,    71,    72,
      73,    74,    -1,    -1,    -1,    -1,    -1,    80,    -1,    82,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    98,    -1,    -1,   101,    -1,
      -1,    -1,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    -1,    -1,    -1,    -1,    63,    64,    65,    66,    -1,
      -1,    -1,    -1,    71,    72,    73,    74,    -1,    -1,    -1,
      -1,    -1,    80,    -1,    82,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      98,    -1,    -1,   101,    -1,    -1,    -1,    -1,   105,   106,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     117,    -1,    -1,    -1,   121,   122,   123,   124,    -1,    -1,
      -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   138,   139,    -1,    -1,   142,   143,    -1,   145,   146,
      -1,   148,    13,    14,    -1,   152,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   219,   220,   221,   166,
      -1,    -1,    -1,   170,    -1,    -1,    -1,    -1,   231,    -1,
      -1,    -1,   235,    -1,   237,   238,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   195,   196,
     197,    -1,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,   219,   220,   221,   266,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   231,    -1,   277,    -1,   235,    -1,   237,
      -1,    -1,    -1,    -1,   105,   106,   107,   108,   109,   110,
     111,   112,   113,   114,   115,   116,   117,    -1,    -1,    -1,
     121,   122,   123,   124,    -1,    -1,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,   139,    -1,
      -1,   142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   166,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,
      -1,    -1,    -1,    -1,   195,   196,   197,    -1,    -1,   277,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   277,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   277,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   277,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   277,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   277,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   277,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   277,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   277,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   277,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,    -1,    -1,    -1,    -1,   266,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   277,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,    -1,    -1,
      -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   277,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   277,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,    -1,    -1,    -1,    -1,
     266,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   277,   244,   245,   246,   247,   248,   249,   250,   251,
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
      -1,    -1,    -1,   271,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
      -1,   271,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
      -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,   271,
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
      -1,    -1,   266,    -1,   268,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   261,    -1,    -1,    -1,    -1,   266
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint16 yystos[] =
{
       0,     1,   279,   280,     6,     0,     4,    13,    14,    47,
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
     224,   225,   226,   227,   236,   238,   239,   281,   283,   284,
     305,   324,   326,   330,   333,   334,   335,   336,   337,   338,
     339,   340,   348,   350,   351,   357,   358,   359,   360,   366,
     392,   393,   271,   275,    14,   111,   267,   267,   267,     6,
     271,     6,     6,     6,     6,   267,     6,   271,     6,   271,
     271,     6,     6,     6,     6,   269,   269,     4,   368,   393,
     267,   269,   302,   105,   108,   111,   113,   326,   302,   267,
     267,   267,     4,   267,   267,   267,     4,   267,   267,   267,
     267,   267,   267,   267,   267,   267,   267,   267,   271,   128,
     111,     6,     6,   271,   105,   108,   111,   124,   329,   113,
     267,     3,    10,    11,    12,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    59,    60,    61,
      62,    67,    68,    77,    78,    79,    83,    84,    85,    88,
      96,    99,   105,   108,   111,   113,   124,   125,   126,   129,
     138,   143,   145,   148,   200,   218,   222,   223,   228,   229,
     230,   232,   233,   234,   255,   256,   262,   267,   271,   274,
     326,   327,   330,   340,   348,   350,   361,   362,   366,   368,
     374,   377,   393,   267,   271,   271,   111,   111,   138,   108,
     111,   113,   271,   326,   108,   111,   112,   113,   124,   195,
     327,   108,   111,   267,   108,   170,   200,   216,   217,   271,
     255,   256,   267,   271,   371,   372,   371,   271,   271,   371,
     271,   271,   267,   111,   113,   111,   108,     4,    97,   211,
     271,   393,     4,     6,   105,     6,   271,   271,   271,   108,
     111,   108,   111,   124,   328,     5,   267,   271,   374,   376,
     111,     4,     4,     4,   376,     4,   111,   267,   111,   267,
     267,     4,   271,   380,   393,     4,   267,   267,   267,     6,
      33,   256,   361,   393,     6,   269,     5,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    63,    64,    65,    66,
      71,    72,    73,    74,    80,    82,    98,   101,   219,   220,
     221,   231,   235,   237,   384,   393,   267,     4,   384,     5,
     271,     5,   271,   326,   361,   269,     6,   271,     6,     6,
       6,     6,   267,   271,     6,     6,   267,   271,     6,   275,
       7,   145,   211,   240,   241,   242,   243,   264,   265,   267,
     269,   273,   300,   301,   302,   326,   361,   383,   384,   393,
       4,   330,   331,   332,   271,     6,   361,   383,   384,   393,
     383,   383,   361,   383,   390,   391,   393,   361,   332,   332,
     361,   307,   311,   267,   370,     9,   384,   267,   384,   361,
     361,   361,   267,   361,   361,   361,   267,   361,   361,   361,
     361,   361,   361,   361,   383,   361,   361,   361,   361,   376,
     267,   256,   361,   377,   378,   271,   376,   374,   383,   302,
     302,   302,   302,   302,   302,   302,   302,   302,   302,   302,
     302,   302,   302,   302,   302,   302,   302,   302,   302,   302,
     302,   302,   302,   302,   302,   267,   269,   302,   302,   302,
     302,   302,   302,   267,   302,   302,   267,   326,   327,   327,
     327,   271,   302,   302,     5,   271,   271,   111,   108,   111,
      68,   105,   138,   326,   326,   327,   267,   302,   302,   267,
     267,   267,   361,   271,   361,   377,   361,   361,   272,   378,
     368,   393,   203,     5,   271,     8,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,   266,     9,   267,   269,   273,   301,
     302,   361,   378,   378,   267,   267,   267,   374,   376,   376,
     376,   332,   325,   267,   271,   267,   267,   374,   271,   271,
     361,     4,   374,   271,   380,   271,   271,   371,   371,   371,
     361,   361,   255,   256,   271,   271,   371,   255,   256,   267,
     332,   371,   271,   378,   378,   361,   376,   376,   376,   267,
     271,     4,   269,   271,     6,   269,   332,     6,     6,   271,
     332,   332,   332,   271,   271,   271,   376,   361,     8,     7,
     271,   269,   269,   269,     6,     6,   267,   361,   267,   361,
     361,   273,   361,   271,   203,   361,   361,   361,   302,   361,
       6,   257,     9,   267,   269,   273,   361,   302,   302,   302,
     267,   267,   267,   302,   302,   302,   302,   302,   302,   302,
     302,   302,   302,   267,   267,   302,   267,   269,     6,     6,
     271,     6,     8,   332,     6,     8,   332,   267,   271,   383,
     378,   361,   332,   374,   374,   271,   384,   326,     7,   361,
     361,     4,    26,    37,    38,   114,   115,   200,   201,   304,
     374,     6,   268,   270,   271,   303,   271,     6,   271,     6,
       9,   267,   269,   273,   393,   272,   138,   143,   145,   146,
     148,   324,   326,   361,     6,   268,   277,     9,   267,   269,
     273,   268,   277,   268,   277,   277,   268,   277,     9,   267,
     273,   277,   272,   272,   277,   270,   277,   306,   270,   306,
     100,   369,   367,   393,   277,   361,   277,   268,   268,   268,
     361,   268,   268,   268,   361,   268,   268,   268,   268,   268,
     268,   268,   268,   277,   268,   268,   268,   272,     7,   361,
     257,   272,   277,   361,     6,     6,   268,   361,   361,   361,
     361,   361,   361,   361,   361,   361,   361,   361,   361,   361,
     361,   361,   361,   361,   361,   377,   361,   361,   361,   361,
     361,   361,   361,   361,   361,   377,   377,   393,   271,   361,
     361,   383,   361,   383,   374,   383,   383,   390,   271,   271,
     271,   271,   361,   303,   393,     8,   361,   361,   271,   271,
     271,   328,   271,   271,   376,   374,   271,   383,   383,   377,
     368,   384,   368,   378,   268,   272,   273,   302,    68,     8,
     361,   361,   361,   361,   361,   361,   361,   361,   361,   361,
     361,   361,   361,   361,   271,   361,   377,   361,   361,   361,
     361,   361,   393,   361,   361,   304,   271,   303,   268,   272,
     272,   361,   361,   361,     7,     7,   354,   354,   272,   267,
     361,   361,   361,   361,     6,   176,   378,   378,   271,   268,
       6,   332,   271,   332,   332,   277,   277,   277,   371,   371,
     331,   331,   277,   361,   272,   344,   277,   332,   272,   272,
     268,     7,   355,     6,     7,   361,   361,     6,   361,   332,
     361,   272,   378,   272,   272,   272,   378,   378,   361,     6,
     268,   272,   361,   378,   361,   361,   361,   361,   268,   361,
     268,   268,   200,   277,   332,   271,     8,   268,   268,   361,
     361,   393,   304,   270,   390,   383,   390,   383,   383,   383,
     383,   383,   383,   361,   383,   383,   383,   383,   274,   386,
     393,   384,   383,   383,   383,   368,   393,   378,   272,   272,
     272,   272,   361,   332,   270,   272,   268,   152,   170,   349,
     268,   272,   277,   361,     6,   271,   374,   268,   270,   273,
       7,     7,   300,   301,     6,   378,     7,   243,   300,   361,
     285,   393,   361,   361,   304,   269,   267,   138,   326,   327,
     326,   271,   272,     6,   250,   251,   282,   378,   393,   361,
     361,   304,     6,   378,     6,   378,   361,     6,   383,   391,
     393,   268,   304,   361,   271,   361,     6,   393,     6,   383,
     361,   268,   269,   361,   277,   384,     7,     7,     7,   268,
       7,     7,     7,   268,     7,     7,     7,     7,     7,     7,
       7,   361,     7,     7,     7,   361,   268,     6,   271,   361,
     377,   272,     6,   303,   303,   303,   303,   303,   303,   303,
     303,   303,   303,   303,   303,   277,   303,   303,   303,   303,
     303,   303,   303,   303,   303,   277,   277,   277,   277,   277,
     268,   270,   270,   378,   277,   277,   303,   277,   303,   277,
     277,   277,   268,   378,   361,   361,   361,   363,   303,   272,
     272,   272,   361,   361,   361,   271,   361,   379,   384,   361,
     277,   277,   303,   303,   268,   273,   268,   273,   277,   302,
     364,   272,     7,   304,   303,   374,   272,     8,     8,   378,
     273,   268,   270,   267,   269,   301,   302,   378,     7,   271,
     271,   268,   268,   268,   361,   374,     4,   353,     6,   354,
     320,   361,   384,   268,   272,   268,   268,   361,   272,   272,
     378,   273,   272,   332,   272,   272,   371,   361,   361,   272,
     272,   361,   371,   149,   149,   167,   180,   181,   182,   186,
     187,   346,   347,   371,   272,   341,   271,   271,     7,   361,
       6,   361,   268,   272,   270,   272,   270,   272,     6,   271,
       6,   271,   271,   272,   272,   272,     6,   272,   270,   270,
     277,   268,     7,   268,     7,     7,   273,   361,   272,   361,
     361,   273,   267,   269,     7,   273,   303,   277,   303,   303,
     268,   268,   277,   303,   303,   277,   277,   303,   303,   303,
     303,   361,   303,     9,   385,   277,   268,   277,   303,   273,
     277,   365,   270,   272,   268,   272,   275,   203,     7,   170,
       6,   361,   272,   271,     6,   374,   272,   361,     6,     7,
     300,   301,   273,   300,   301,   304,   271,   381,   393,   384,
     361,     6,   272,    50,    50,   374,   272,     4,   190,   191,
     192,   193,   272,   288,   292,   295,   297,   298,   339,   273,
     268,   270,   267,   361,   361,   267,   271,   267,   271,     8,
     378,   383,   268,   273,   268,   270,   267,   268,   268,   277,
     273,   267,   272,   361,   277,     7,   302,     4,    26,    37,
      38,   314,   315,   316,   303,   361,   303,   371,   374,   374,
       7,   374,   374,   374,     7,   374,   374,   374,   374,   374,
     374,   374,   268,   277,   374,   374,   374,     6,     7,   331,
     361,   361,   361,   361,   361,   361,   272,   361,   361,   361,
     374,   383,   383,   272,   272,   272,   272,   277,   313,   272,
     272,   272,   361,   272,   272,   277,   272,   361,   361,   304,
     304,   361,   361,   268,   374,   302,   361,   361,   272,   304,
     301,   273,   301,   361,   361,   303,   272,   374,   378,   378,
       7,     7,     7,   149,   352,     6,     6,   268,   277,     7,
       7,     7,     6,     7,     7,   272,     4,   304,   272,   277,
     277,   277,   272,   272,   123,   125,     4,     6,   361,   271,
       6,   267,     6,   188,     6,   188,   272,   347,   277,   346,
     331,   331,   374,     6,   271,   105,     6,     6,     6,   361,
     361,   383,   111,     7,     7,     6,     6,   361,     7,   374,
       7,   374,   374,     4,   277,     8,     8,   268,   304,   304,
     304,   378,   383,   361,   383,   274,   277,   317,   383,   383,
     304,   383,   268,   277,     6,   271,   326,   271,     6,   361,
       6,   271,   374,   272,   272,   361,     6,   200,   201,   304,
     361,     6,     7,   380,   382,     6,   269,     6,     6,   303,
     302,   302,     6,   289,   267,   267,   271,   299,     6,   304,
     273,   383,   361,   270,   268,   361,     8,   378,   379,   361,
     378,   272,   272,     6,     6,   282,   304,   273,   361,     6,
       6,   361,   304,   268,     6,   272,   277,   361,   271,   361,
     384,   303,    50,   271,   374,   384,   387,   361,   361,   361,
     270,   277,     6,   268,     6,     6,   142,   322,   322,   374,
       6,     6,     6,   374,   149,   203,   321,     6,     6,     6,
       6,     6,     6,   361,     6,     6,     6,     5,   272,   303,
     303,   303,   303,   303,   303,   303,   277,   277,   277,   268,
     303,   303,   315,   303,   129,   129,   129,   272,   203,   384,
     268,   303,   268,   302,   364,   303,     6,   303,   267,   269,
     302,   304,   268,   270,   303,     6,   272,   272,   374,   374,
     374,     4,     6,   300,   361,   374,   374,   374,   271,   271,
       7,     6,     7,   361,   361,   361,   271,   271,   271,   271,
     269,     6,   361,   374,   361,     6,     6,   149,   345,   361,
     371,   272,   272,   272,     6,   378,   271,   272,   272,   272,
     277,   271,   361,   361,   270,   374,     6,   374,     6,   199,
     361,   361,   361,   267,   269,     6,     6,     7,   303,   277,
     277,   303,   277,   361,     4,   215,   318,   319,   303,   268,
     303,   365,   384,   361,   271,   332,     6,   332,   277,     6,
       6,   273,     7,     7,   300,   301,     6,   380,   272,   277,
     361,   300,   271,   303,   388,   389,   390,   388,   267,   361,
     361,   373,   374,   271,   267,     4,     6,   268,     6,   268,
     272,   272,   272,   268,   272,     6,     6,   383,   267,     4,
     268,   277,   267,   361,   272,   277,   374,   384,     7,   302,
     312,   361,   377,   316,     6,   371,     6,     6,     6,   149,
     323,   105,   124,   109,     6,   268,   277,     5,     6,   361,
     361,   361,   271,   271,   271,   111,   361,   268,   364,   361,
     361,   303,   301,   271,   271,     6,   321,     6,   361,   374,
     149,   149,     4,     6,   378,   378,   361,   374,   384,   272,
     268,   272,   277,   331,   331,   361,   361,   361,   272,   277,
     268,   123,   125,   272,   277,   272,   378,     6,     6,     6,
     378,   361,     6,     6,     6,     6,     6,   374,   272,   277,
       8,   272,   268,   256,   271,   361,   375,   384,   383,   361,
     383,   361,   384,   387,   389,   384,   277,   268,   277,   272,
     361,   349,   349,   374,   304,   381,   384,   361,     6,     6,
     380,   270,   374,   390,     6,   303,   303,   286,   361,   277,
     277,   272,   277,   287,   361,   361,     6,     6,     6,     6,
       6,   361,   361,   268,   272,     6,   361,   308,   310,   271,
     389,   272,   277,     7,     7,   153,     6,   271,   271,   271,
     361,     5,   303,   303,   277,   361,   361,   361,   271,   303,
     268,   268,   270,   378,   378,     6,     6,   361,   361,   271,
     272,   272,   271,     6,     6,   271,   361,   272,   272,   272,
     272,   270,     6,   374,     7,   271,   271,   271,   361,     6,
     272,   272,   272,   198,   361,   361,   271,   272,   378,     6,
       6,     6,   268,   303,   303,   319,   384,   272,   272,   272,
     272,     7,     6,     6,     6,   273,     6,   272,     6,     6,
     268,   277,   361,   361,   271,   374,   272,   277,   268,   268,
     277,   272,   313,   317,   374,   303,   361,   384,   393,   378,
     378,   361,   268,     6,   361,   277,   272,   277,   361,   364,
     272,   272,     6,     6,   373,   154,   155,   159,   356,   154,
     155,   356,   378,   331,   272,   277,     6,   272,   374,   361,
     361,   332,   272,     6,     6,   361,   272,   272,   378,   272,
     268,     6,   271,     6,   380,   201,   290,   361,   277,   277,
     373,     6,   361,   361,     6,   272,   272,   309,     7,   267,
     272,   272,   272,   277,   361,   361,   272,   268,   271,   272,
     271,   371,   374,     6,   271,   371,     6,   272,   272,   361,
       6,   149,   272,   272,   272,   342,   271,     6,   272,     6,
     332,     6,   271,   361,   361,   272,   277,   313,   384,   268,
     361,   272,   272,   378,     6,   371,     6,   371,     6,     6,
     272,   361,   346,   332,   349,   287,   268,   277,     6,   271,
     361,   272,   277,   272,   277,   277,     6,   272,   272,   343,
     272,   272,   293,   361,   373,   272,   361,   371,   371,   346,
       6,     6,   271,   268,   272,     6,   303,   277,   277,   272,
     291,   383,   296,   271,   361,   361,   272,   277,   271,   373,
     272,   272,     6,   383,   294,   383,   272,     6,     6,   272,
     277,     6,     6,   383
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
#line 330 "Gmsh.y"
    { yyerrok; return 1; ;}
    break;

  case 6:
#line 341 "Gmsh.y"
    { return 1; ;}
    break;

  case 7:
#line 342 "Gmsh.y"
    { return 1; ;}
    break;

  case 8:
#line 343 "Gmsh.y"
    { return 1; ;}
    break;

  case 9:
#line 345 "Gmsh.y"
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
#line 375 "Gmsh.y"
    { return 1; ;}
    break;

  case 11:
#line 379 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (1)].l)); ;}
    break;

  case 12:
#line 380 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (2)].l)); return 1; ;}
    break;

  case 13:
#line 381 "Gmsh.y"
    { ;}
    break;

  case 14:
#line 382 "Gmsh.y"
    { return 1; ;}
    break;

  case 15:
#line 383 "Gmsh.y"
    { return 1; ;}
    break;

  case 16:
#line 384 "Gmsh.y"
    { return 1; ;}
    break;

  case 17:
#line 387 "Gmsh.y"
    { if(yychar == YYEMPTY) return 1; ;}
    break;

  case 18:
#line 388 "Gmsh.y"
    { return 1; ;}
    break;

  case 19:
#line 389 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (1)].l)); if(yychar == YYEMPTY) return 1; ;}
    break;

  case 20:
#line 390 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (2)].l)); return 1; ;}
    break;

  case 21:
#line 391 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (1)].l)); if(yychar == YYEMPTY) return 1; ;}
    break;

  case 22:
#line 392 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (2)].l)); return 1; ;}
    break;

  case 23:
#line 393 "Gmsh.y"
    { return 1; ;}
    break;

  case 24:
#line 394 "Gmsh.y"
    { return 1; ;}
    break;

  case 25:
#line 395 "Gmsh.y"
    { return 1; ;}
    break;

  case 26:
#line 396 "Gmsh.y"
    { return 1; ;}
    break;

  case 27:
#line 397 "Gmsh.y"
    { return 1; ;}
    break;

  case 28:
#line 398 "Gmsh.y"
    { return 1; ;}
    break;

  case 29:
#line 399 "Gmsh.y"
    { return 1; ;}
    break;

  case 30:
#line 404 "Gmsh.y"
    {
      (yyval.c) = (char*)"w";
    ;}
    break;

  case 31:
#line 408 "Gmsh.y"
    {
      (yyval.c) = (char*)"a";
    ;}
    break;

  case 32:
#line 415 "Gmsh.y"
    {
      Msg::Direct("%s", (yyvsp[(3) - (5)].c));
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 33:
#line 420 "Gmsh.y"
    {
      Msg::Warning("%s", (yyvsp[(3) - (5)].c));
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 34:
#line 425 "Gmsh.y"
    {
      Msg::Error("%s", (yyvsp[(3) - (5)].c));
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 35:
#line 430 "Gmsh.y"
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
#line 444 "Gmsh.y"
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
#line 457 "Gmsh.y"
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
#line 470 "Gmsh.y"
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
#line 483 "Gmsh.y"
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
#line 511 "Gmsh.y"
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
#line 525 "Gmsh.y"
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
#line 538 "Gmsh.y"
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
#line 551 "Gmsh.y"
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
#line 569 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewData = new PViewDataList();
#endif
    ;}
    break;

  case 51:
#line 584 "Gmsh.y"
    { ViewCoord.push_back((yyvsp[(1) - (1)].d)); ;}
    break;

  case 52:
#line 586 "Gmsh.y"
    { ViewCoord.push_back((yyvsp[(3) - (3)].d)); ;}
    break;

  case 53:
#line 591 "Gmsh.y"
    { if(ViewValueList) ViewValueList->push_back((yyvsp[(1) - (1)].d)); ;}
    break;

  case 54:
#line 593 "Gmsh.y"
    { if(ViewValueList) ViewValueList->push_back((yyvsp[(3) - (3)].d)); ;}
    break;

  case 55:
#line 598 "Gmsh.y"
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
#line 617 "Gmsh.y"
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
#line 631 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(1) - (1)].c));
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 59:
#line 636 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(3) - (3)].c));
      Free((yyvsp[(3) - (3)].c));
    ;}
    break;

  case 60:
#line 644 "Gmsh.y"
    {
      ViewStrings.clear();
    ;}
    break;

  case 61:
#line 648 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewData->addString2D((yyvsp[(3) - (13)].d), (yyvsp[(5) - (13)].d), (yyvsp[(7) - (13)].d), ViewStrings);
#endif
    ;}
    break;

  case 62:
#line 657 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(1) - (1)].c));
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 63:
#line 662 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(3) - (3)].c));
      Free((yyvsp[(3) - (3)].c));
    ;}
    break;

  case 64:
#line 670 "Gmsh.y"
    {
      ViewStrings.clear();
    ;}
    break;

  case 65:
#line 674 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewData->addString3D((yyvsp[(3) - (15)].d), (yyvsp[(5) - (15)].d), (yyvsp[(7) - (15)].d), (yyvsp[(9) - (15)].d), ViewStrings);
#endif
    ;}
    break;

  case 66:
#line 684 "Gmsh.y"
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
#line 703 "Gmsh.y"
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
#line 722 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewTime.clear();
      ViewValueList = &ViewTime;
#endif
    ;}
    break;

  case 69:
#line 729 "Gmsh.y"
    {
#if defined(HAVE_POST)
      for(auto t : ViewTime) ViewData->addTime(t);
#endif
    ;}
    break;

  case 70:
#line 739 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 71:
#line 740 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 72:
#line 741 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 73:
#line 742 "Gmsh.y"
    { (yyval.i) = 3; ;}
    break;

  case 74:
#line 743 "Gmsh.y"
    { (yyval.i) = 4; ;}
    break;

  case 75:
#line 747 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 76:
#line 748 "Gmsh.y"
    { (yyval.i) = -1; ;}
    break;

  case 77:
#line 754 "Gmsh.y"
    { (yyval.c) = (char*)"("; ;}
    break;

  case 78:
#line 754 "Gmsh.y"
    { (yyval.c) = (char*)"["; ;}
    break;

  case 79:
#line 756 "Gmsh.y"
    { (yyval.c) = (char*)")"; ;}
    break;

  case 80:
#line 756 "Gmsh.y"
    { (yyval.c) = (char*)"]"; ;}
    break;

  case 81:
#line 761 "Gmsh.y"
    { (yyval.c) = (yyvsp[(1) - (1)].c); ;}
    break;

  case 82:
#line 762 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(4 * sizeof(char)); strcpy((yyval.c), "Min"); ;}
    break;

  case 83:
#line 763 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(4 * sizeof(char)); strcpy((yyval.c), "Max"); ;}
    break;

  case 84:
#line 764 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(5 * sizeof(char)); strcpy((yyval.c), "Step"); ;}
    break;

  case 85:
#line 765 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(4 * sizeof(char)); strcpy((yyval.c), "Box"); ;}
    break;

  case 86:
#line 766 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(9 * sizeof(char)); strcpy((yyval.c), "Cylinder"); ;}
    break;

  case 90:
#line 776 "Gmsh.y"
    {
      Msg::SetOnelabNumber((yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].d));
      Free((yyvsp[(3) - (7)].c));
    ;}
    break;

  case 91:
#line 781 "Gmsh.y"
    {
      Msg::SetOnelabString((yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].c));
      Free((yyvsp[(3) - (7)].c));
      Free((yyvsp[(5) - (7)].c));
    ;}
    break;

  case 92:
#line 787 "Gmsh.y"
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
#line 848 "Gmsh.y"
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
#line 863 "Gmsh.y"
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
#line 891 "Gmsh.y"
    {
      assignVariables((yyvsp[(1) - (9)].c), (yyvsp[(4) - (9)].l), (yyvsp[(7) - (9)].i), (yyvsp[(8) - (9)].l));
      Free((yyvsp[(1) - (9)].c));
      List_Delete((yyvsp[(4) - (9)].l));
      List_Delete((yyvsp[(8) - (9)].l));
    ;}
    break;

  case 96:
#line 900 "Gmsh.y"
    {
      assignVariable((yyvsp[(1) - (7)].c), (int)(yyvsp[(3) - (7)].d), (yyvsp[(5) - (7)].i), (yyvsp[(6) - (7)].d));
      Free((yyvsp[(1) - (7)].c));
    ;}
    break;

  case 97:
#line 905 "Gmsh.y"
    {
      incrementVariable((yyvsp[(1) - (6)].c), (int)(yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].i));
      Free((yyvsp[(1) - (6)].c));
    ;}
    break;

  case 98:
#line 913 "Gmsh.y"
    {
      assignVariable((yyvsp[(1) - (7)].c), (int)(yyvsp[(3) - (7)].d), (yyvsp[(5) - (7)].i), (yyvsp[(6) - (7)].d));
      Free((yyvsp[(1) - (7)].c));
    ;}
    break;

  case 99:
#line 918 "Gmsh.y"
    {
      incrementVariable((yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].i));
      Free((yyvsp[(1) - (6)].c));
    ;}
    break;

  case 100:
#line 926 "Gmsh.y"
    {
      gmsh_yystringsymbols[(yyvsp[(1) - (4)].c)] = std::vector<std::string>(1, (yyvsp[(3) - (4)].c));
      Free((yyvsp[(1) - (4)].c));
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 101:
#line 935 "Gmsh.y"
    {
      gmsh_yystringsymbols[(yyvsp[(1) - (8)].c)] = std::vector<std::string>();
      Free((yyvsp[(1) - (8)].c));
    ;}
    break;

  case 102:
#line 940 "Gmsh.y"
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
#line 952 "Gmsh.y"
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
#line 969 "Gmsh.y"
    {
      std::string tmp((yyvsp[(5) - (6)].c));
      StringOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (6)].c), 0, (yyvsp[(3) - (6)].c), tmp);
      Free((yyvsp[(1) - (6)].c)); Free((yyvsp[(3) - (6)].c)); Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 105:
#line 975 "Gmsh.y"
    {
      std::string tmp((yyvsp[(8) - (9)].c));
      StringOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (9)].c), (int)(yyvsp[(3) - (9)].d), (yyvsp[(6) - (9)].c), tmp);
      Free((yyvsp[(1) - (9)].c)); Free((yyvsp[(6) - (9)].c)); Free((yyvsp[(8) - (9)].c));
    ;}
    break;

  case 106:
#line 984 "Gmsh.y"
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
#line 1002 "Gmsh.y"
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
#line 1020 "Gmsh.y"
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
#line 1029 "Gmsh.y"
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
#line 1041 "Gmsh.y"
    {
      ColorOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (8)].c), 0, (yyvsp[(5) - (8)].c), (yyvsp[(7) - (8)].u));
      Free((yyvsp[(1) - (8)].c)); Free((yyvsp[(5) - (8)].c));
    ;}
    break;

  case 111:
#line 1046 "Gmsh.y"
    {
      ColorOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (11)].c), (int)(yyvsp[(3) - (11)].d), (yyvsp[(8) - (11)].c), (yyvsp[(10) - (11)].u));
      Free((yyvsp[(1) - (11)].c)); Free((yyvsp[(8) - (11)].c));
    ;}
    break;

  case 112:
#line 1054 "Gmsh.y"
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
#line 1074 "Gmsh.y"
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
#line 1097 "Gmsh.y"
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
#line 1117 "Gmsh.y"
    {
#if defined(HAVE_MESH)
      if(!GModel::current()->getFields()->newField((int)(yyvsp[(3) - (7)].d), (yyvsp[(6) - (7)].c)))
	yymsg(0, "Cannot create field %i of type '%s'", (int)(yyvsp[(3) - (7)].d), (yyvsp[(6) - (7)].c));
#endif
      Free((yyvsp[(6) - (7)].c));
    ;}
    break;

  case 116:
#line 1125 "Gmsh.y"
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
#line 1142 "Gmsh.y"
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
#line 1160 "Gmsh.y"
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
#line 1198 "Gmsh.y"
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
#line 1219 "Gmsh.y"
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

  case 121:
#line 1241 "Gmsh.y"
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

  case 125:
#line 1259 "Gmsh.y"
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
#line 1268 "Gmsh.y"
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
#line 1277 "Gmsh.y"
    { init_options(); ;}
    break;

  case 128:
#line 1279 "Gmsh.y"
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
#line 1297 "Gmsh.y"
    { init_options(); ;}
    break;

  case 130:
#line 1299 "Gmsh.y"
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
#line 1315 "Gmsh.y"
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
#line 1324 "Gmsh.y"
    { init_options(); ;}
    break;

  case 133:
#line 1326 "Gmsh.y"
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
#line 1340 "Gmsh.y"
    {
      std::string name((yyvsp[(3) - (3)].c));
      Msg::UndefineOnelabParameter(name);
      Free((yyvsp[(3) - (3)].c));
    ;}
    break;

  case 136:
#line 1348 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(doubleXstring));
      doubleXstring v = {(yyvsp[(1) - (3)].d), (yyvsp[(3) - (3)].c)};
      List_Add((yyval.l), &v);
    ;}
    break;

  case 137:
#line 1354 "Gmsh.y"
    {
      doubleXstring v = {(yyvsp[(3) - (5)].d), (yyvsp[(5) - (5)].c)};
      List_Add((yyval.l), &v);
    ;}
    break;

  case 138:
#line 1359 "Gmsh.y"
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
#line 1402 "Gmsh.y"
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
#line 1414 "Gmsh.y"
    {
      floatOptions["Min"].push_back((yyvsp[(2) - (2)].d));
    ;}
    break;

  case 147:
#line 1418 "Gmsh.y"
    {
      floatOptions["Max"].push_back((yyvsp[(2) - (2)].d));
    ;}
    break;

  case 148:
#line 1422 "Gmsh.y"
    {
      floatOptions["Step"].push_back((yyvsp[(2) - (2)].d));
    ;}
    break;

  case 149:
#line 1426 "Gmsh.y"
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
#line 1439 "Gmsh.y"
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
#line 1453 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      std::string val((yyvsp[(2) - (2)].c));
      charOptions[key].push_back(val);
      Free((yyvsp[(1) - (2)].c));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 152:
#line 1461 "Gmsh.y"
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
#line 1486 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      double val = (yyvsp[(2) - (2)].d);
      floatOptions[key].push_back(val);
      Free((yyvsp[(1) - (2)].c));
    ;}
    break;

  case 158:
#line 1494 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      std::string val((yyvsp[(2) - (2)].c));
      charOptions[key].push_back(val);
      Free((yyvsp[(1) - (2)].c));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 159:
#line 1503 "Gmsh.y"
    {
      std::string key("Macro");
      std::string val((yyvsp[(2) - (2)].c));
      charOptions[key].push_back(val);
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 160:
#line 1511 "Gmsh.y"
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
#line 1525 "Gmsh.y"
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
#line 1543 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(1) - (1)].d);
    ;}
    break;

  case 163:
#line 1547 "Gmsh.y"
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
#line 1558 "Gmsh.y"
    {
      (yyval.i) = GModel::current()->setPhysicalName(std::string((yyvsp[(1) - (3)].c)), dim_entity, (yyvsp[(3) - (3)].d));
      Free((yyvsp[(1) - (3)].c));
    ;}
    break;

  case 165:
#line 1566 "Gmsh.y"
    {
      (yyval.l) = 0;
    ;}
    break;

  case 166:
#line 1570 "Gmsh.y"
    {
      // {-2, center}
      (yyval.l) = List_Create(2, 1, sizeof(double));
      double t = -2, p = (yyvsp[(4) - (5)].d);
      List_Add((yyval.l), &t);
      List_Add((yyval.l), &p);
    ;}
    break;

  case 167:
#line 1578 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(4) - (5)].l);
    ;}
    break;

  case 168:
#line 1582 "Gmsh.y"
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
#line 1593 "Gmsh.y"
    {
      for(int i = 0; i < 4; i++) (yyval.v)[i] = 0.;
    ;}
    break;

  case 170:
#line 1597 "Gmsh.y"
    {
      for(int i = 0; i < 4; i++) (yyval.v)[i] = (yyvsp[(2) - (2)].v)[i];
    ;}
    break;

  case 171:
#line 1603 "Gmsh.y"
    {
      (yyval.d) = 0;
    ;}
    break;

  case 172:
#line 1607 "Gmsh.y"
    {
      (yyval.d) = 1;
    ;}
    break;

  case 173:
#line 1613 "Gmsh.y"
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
#line 1636 "Gmsh.y"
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
#line 1652 "Gmsh.y"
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
#line 1668 "Gmsh.y"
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
#line 1685 "Gmsh.y"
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
#line 1702 "Gmsh.y"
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
#line 1739 "Gmsh.y"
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
#line 1783 "Gmsh.y"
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
#line 1799 "Gmsh.y"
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
#line 1816 "Gmsh.y"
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
#line 1847 "Gmsh.y"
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
#line 1863 "Gmsh.y"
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

  case 185:
#line 1884 "Gmsh.y"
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
#line 1900 "Gmsh.y"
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

  case 187:
#line 1950 "Gmsh.y"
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

  case 188:
#line 1964 "Gmsh.y"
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
#line 1985 "Gmsh.y"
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
#line 2006 "Gmsh.y"
    {
      myGmshSurface = 0;
      (yyval.s).Type = 0;
      (yyval.s).Num = 0;
    ;}
    break;

  case 191:
#line 2012 "Gmsh.y"
    {
      myGmshSurface = gmshSurface::getSurface((int)(yyvsp[(3) - (4)].d));
      (yyval.s).Type = 0;
      (yyval.s).Num = 0;
    ;}
    break;

  case 192:
#line 2018 "Gmsh.y"
    {
      int num = (int)(yyvsp[(4) - (10)].d);
      myGmshSurface = gmshParametricSurface::NewParametricSurface(num, (yyvsp[(7) - (10)].c), (yyvsp[(8) - (10)].c), (yyvsp[(9) - (10)].c));
      (yyval.s).Type = 0;
      (yyval.s).Num = num;
    ;}
    break;

  case 193:
#line 2025 "Gmsh.y"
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

  case 194:
#line 2065 "Gmsh.y"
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
#line 2080 "Gmsh.y"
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

  case 196:
#line 2111 "Gmsh.y"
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

  case 197:
#line 2144 "Gmsh.y"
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

  case 198:
#line 2176 "Gmsh.y"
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

  case 199:
#line 2210 "Gmsh.y"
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

  case 200:
#line 2244 "Gmsh.y"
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

  case 201:
#line 2278 "Gmsh.y"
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
#line 2302 "Gmsh.y"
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
#line 2328 "Gmsh.y"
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

  case 204:
#line 2348 "Gmsh.y"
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
#line 2364 "Gmsh.y"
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
#line 2382 "Gmsh.y"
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
#line 2400 "Gmsh.y"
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
#line 2413 "Gmsh.y"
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
#line 2425 "Gmsh.y"
    {
      dim_entity = (yyvsp[(2) - (2)].i);
    ;}
    break;

  case 210:
#line 2429 "Gmsh.y"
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
#line 2455 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 212:
#line 2457 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 213:
#line 2459 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 214:
#line 2461 "Gmsh.y"
    { (yyval.i) = 3; ;}
    break;

  case 215:
#line 2463 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i) < 0 || (yyval.i) > 3) yymsg(0, "GeoEntity dim out of range [0,3]");
    ;}
    break;

  case 216:
#line 2471 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 217:
#line 2473 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 218:
#line 2475 "Gmsh.y"
    { (yyval.i) = 3; ;}
    break;

  case 219:
#line 2477 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i)<1 || (yyval.i)>3) yymsg(0, "GeoEntity dim out of range [1,3]");
    ;}
    break;

  case 220:
#line 2485 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 221:
#line 2487 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 222:
#line 2489 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i)<1 || (yyval.i)>2) yymsg(0, "GeoEntity dim out of range [1,2]");
    ;}
    break;

  case 223:
#line 2497 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 224:
#line 2499 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 225:
#line 2501 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 226:
#line 2503 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i) < 0 || (yyval.i) > 2) yymsg(0, "GeoEntity dim out of range [0,2]");
    ;}
    break;

  case 227:
#line 2513 "Gmsh.y"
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
#line 2535 "Gmsh.y"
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
#line 2558 "Gmsh.y"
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
#line 2581 "Gmsh.y"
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
#line 2604 "Gmsh.y"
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
#line 2627 "Gmsh.y"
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
#line 2654 "Gmsh.y"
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
#line 2680 "Gmsh.y"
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

  case 235:
#line 2725 "Gmsh.y"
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
#line 2746 "Gmsh.y"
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
#line 2767 "Gmsh.y"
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
#line 2792 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 239:
#line 2793 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 240:
#line 2798 "Gmsh.y"
    {
      (yyval.l) = List_Create(3, 3, sizeof(Shape));
    ;}
    break;

  case 241:
#line 2802 "Gmsh.y"
    {
      List_Add((yyval.l), &(yyvsp[(2) - (2)].s));
    ;}
    break;

  case 242:
#line 2806 "Gmsh.y"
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
#line 2823 "Gmsh.y"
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

  case 244:
#line 2843 "Gmsh.y"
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
#line 2863 "Gmsh.y"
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

  case 246:
#line 2883 "Gmsh.y"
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
#line 2902 "Gmsh.y"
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

  case 248:
#line 2929 "Gmsh.y"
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

  case 249:
#line 2961 "Gmsh.y"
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

  case 250:
#line 2993 "Gmsh.y"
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
#line 3005 "Gmsh.y"
    {
#if defined(HAVE_MESH)
      GModel::current()->getFields()->deleteField((int)(yyvsp[(4) - (6)].d));
#endif
    ;}
    break;

  case 252:
#line 3011 "Gmsh.y"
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
#line 3026 "Gmsh.y"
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
#line 3057 "Gmsh.y"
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
#line 3069 "Gmsh.y"
    {
      gmsh_yynamespaces.clear();
    ;}
    break;

  case 256:
#line 3078 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      setColor(dimTags, (yyvsp[(2) - (5)].u), false);
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 257:
#line 3085 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(5) - (6)].l), dimTags);
      setColor(dimTags, (yyvsp[(3) - (6)].u), true);
      List_Delete((yyvsp[(5) - (6)].l));
    ;}
    break;

  case 258:
#line 3097 "Gmsh.y"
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
#line 3117 "Gmsh.y"
    {
      setVisibility(-1, 1, false);
    ;}
    break;

  case 260:
#line 3121 "Gmsh.y"
    {
      setVisibility(-1, 1, false);
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 261:
#line 3126 "Gmsh.y"
    {
      setVisibility(-1, 0, false);
    ;}
    break;

  case 262:
#line 3130 "Gmsh.y"
    {
      setVisibility(-1, 0, false);
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 263:
#line 3135 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (4)].l), dimTags);
      setVisibility(dimTags, 1, false);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 264:
#line 3142 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      setVisibility(dimTags, 1, true);
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 265:
#line 3149 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (4)].l), dimTags);
      setVisibility(dimTags, 0, false);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 266:
#line 3156 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      setVisibility(dimTags, 0, true);
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 267:
#line 3168 "Gmsh.y"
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

  case 268:
#line 3229 "Gmsh.y"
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
#line 3247 "Gmsh.y"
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
#line 3272 "Gmsh.y"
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
#line 3287 "Gmsh.y"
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

  case 272:
#line 3326 "Gmsh.y"
    {
      Gui()->splitCurrentWindow('u', 0.5);
    ;}
    break;

  case 273:
#line 3330 "Gmsh.y"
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
#line 3342 "Gmsh.y"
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
#line 3374 "Gmsh.y"
    {
      Msg::Exit(0, false); // will return 0 only if no meshing error occurred
    ;}
    break;

  case 276:
#line 3378 "Gmsh.y"
    {
      Msg::Exit((int)(yyvsp[(2) - (3)].d), true); // will always return the specified value
    ;}
    break;

  case 277:
#line 3382 "Gmsh.y"
    {
      gmsh_yyerrorstate = 999; // this will be checked when yyparse returns
      YYABORT;
    ;}
    break;

  case 278:
#line 3387 "Gmsh.y"
    {
      // force sync
      if(GModel::current()->getOCCInternals())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      GModel::current()->getGEOInternals()->synchronize(GModel::current());
    ;}
    break;

  case 279:
#line 3395 "Gmsh.y"
    {
      new GModel();
      GModel::current(GModel::list.size() - 1);
    ;}
    break;

  case 280:
#line 3400 "Gmsh.y"
    {
      CTX::instance()->forcedBBox = 0;
      syncCAD();
      SetBoundingBox();
    ;}
    break;

  case 281:
#line 3406 "Gmsh.y"
    {
      CTX::instance()->forcedBBox = 1;
      SetBoundingBox((yyvsp[(3) - (15)].d), (yyvsp[(5) - (15)].d), (yyvsp[(7) - (15)].d), (yyvsp[(9) - (15)].d), (yyvsp[(11) - (15)].d), (yyvsp[(13) - (15)].d));
    ;}
    break;

  case 282:
#line 3411 "Gmsh.y"
    {
#if defined(HAVE_OPENGL)
      drawContext::global()->draw(false); // not rate limited
#endif
    ;}
    break;

  case 283:
#line 3417 "Gmsh.y"
    {
#if defined(HAVE_OPENGL)
     CTX::instance()->meshChanged();
     for(std::size_t index = 0; index < PView::list.size(); index++)
       PView::list[index]->setChanged(true);
#endif
    ;}
    break;

  case 284:
#line 3425 "Gmsh.y"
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
#line 3436 "Gmsh.y"
    {
      GModel::current()->makeDiscreteRegionsSimplyConnected();
      GModel::current()->makeDiscreteFacesSimplyConnected();
      GModel::current()->createTopologyFromMesh();
      // Warning: this clears GEO_Internals!
      GModel::current()->exportDiscreteGEOInternals();
    ;}
    break;

  case 286:
#line 3444 "Gmsh.y"
    {
      GModel::current()->classifySurfaces((yyvsp[(3) - (9)].d), (yyvsp[(5) - (9)].d), (yyvsp[(7) - (9)].d), M_PI);
    ;}
    break;

  case 287:
#line 3448 "Gmsh.y"
    {
      GModel::current()->classifySurfaces((yyvsp[(3) - (11)].d), (yyvsp[(5) - (11)].d), (yyvsp[(7) - (11)].d), (yyvsp[(9) - (11)].d));
    ;}
    break;

  case 288:
#line 3452 "Gmsh.y"
    {
      GModel::current()->createGeometryOfDiscreteEntities();
    ;}
    break;

  case 289:
#line 3456 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (4)].l), dimTags);
      GModel::current()->createGeometryOfDiscreteEntities(dimTags);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 290:
#line 3463 "Gmsh.y"
    {
      GModel::current()->renumberMeshVertices();
    ;}
    break;

  case 291:
#line 3467 "Gmsh.y"
    {
      GModel::current()->renumberMeshElements();
    ;}
    break;

  case 292:
#line 3471 "Gmsh.y"
    {
      GModel::current()->createMEdges();
    ;}
    break;

  case 293:
#line 3475 "Gmsh.y"
    {
      GModel::current()->createMFaces();
    ;}
    break;

  case 294:
#line 3479 "Gmsh.y"
    {
      syncCAD();
      GModel::current()->refineMesh(CTX::instance()->mesh.secondOrderLinear,
                                    CTX::instance()->mesh.algoSubdivide == 1,
                                    CTX::instance()->mesh.algoSubdivide == 2,
                                    CTX::instance()->mesh.algoSubdivide == 3);
    ;}
    break;

  case 295:
#line 3487 "Gmsh.y"
    {
      syncCAD();
      GModel::current()->recombineMesh();
    ;}
    break;

  case 296:
#line 3492 "Gmsh.y"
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
#line 3512 "Gmsh.y"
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
#line 3538 "Gmsh.y"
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
#line 3554 "Gmsh.y"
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
#line 3571 "Gmsh.y"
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
#line 3588 "Gmsh.y"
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
#line 3610 "Gmsh.y"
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
#line 3632 "Gmsh.y"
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
#line 3667 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->createFunction
         (std::string((yyvsp[(2) - (2)].c)), gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Redefinition of function %s", (yyvsp[(2) - (2)].c));
      skip(nullptr, "Return");
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 305:
#line 3675 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->createFunction
         (std::string((yyvsp[(2) - (2)].c)), gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Redefinition of function %s", (yyvsp[(2) - (2)].c));
      skip(nullptr, "Return");
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 306:
#line 3683 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->leaveFunction
         (&gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Error while exiting function");
    ;}
    break;

  case 307:
#line 3689 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->enterFunction
         (std::string((yyvsp[(2) - (3)].c)), &gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Unknown function '%s'", (yyvsp[(2) - (3)].c));
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 308:
#line 3696 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->enterFunction
         (std::string((yyvsp[(2) - (3)].c)), &gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Unknown function '%s'", (yyvsp[(2) - (3)].c));
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 309:
#line 3703 "Gmsh.y"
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
#line 3723 "Gmsh.y"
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
#line 3749 "Gmsh.y"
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
#line 3761 "Gmsh.y"
    {
      ImbricatedTest--;
      if(ImbricatedTest < 0)
        yymsg(1, "Orphan EndIf");
    ;}
    break;

  case 313:
#line 3772 "Gmsh.y"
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
#line 3790 "Gmsh.y"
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
#line 3808 "Gmsh.y"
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
#line 3826 "Gmsh.y"
    {
      extr.mesh.ExtrudeMesh = extr.mesh.Recombine = false;
      extr.mesh.QuadToTri = NO_QUADTRI;
      extr.mesh.ScaleLast = false;
    ;}
    break;

  case 317:
#line 3832 "Gmsh.y"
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
#line 3850 "Gmsh.y"
    {
      extr.mesh.ExtrudeMesh = extr.mesh.Recombine = false;
      extr.mesh.QuadToTri = NO_QUADTRI;
      extr.mesh.ScaleLast = false;
    ;}
    break;

  case 319:
#line 3856 "Gmsh.y"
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
#line 3876 "Gmsh.y"
    {
      extr.mesh.ExtrudeMesh = extr.mesh.Recombine = false;
      extr.mesh.QuadToTri = NO_QUADTRI;
      extr.mesh.ScaleLast = false;
    ;}
    break;

  case 321:
#line 3882 "Gmsh.y"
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
#line 3900 "Gmsh.y"
    {
      extr.mesh.ExtrudeMesh = extr.mesh.Recombine = false;
      extr.mesh.QuadToTri = NO_QUADTRI;
      extr.mesh.ScaleLast = false;
    ;}
    break;

  case 323:
#line 3906 "Gmsh.y"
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

  case 324:
#line 3956 "Gmsh.y"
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

  case 325:
#line 3972 "Gmsh.y"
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

  case 326:
#line 3988 "Gmsh.y"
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

  case 327:
#line 4005 "Gmsh.y"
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

  case 328:
#line 4023 "Gmsh.y"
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

  case 329:
#line 4059 "Gmsh.y"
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

  case 330:
#line 4087 "Gmsh.y"
    {
      (yyval.v)[0] = 0.; (yyval.v)[1] = 0.;
    ;}
    break;

  case 331:
#line 4091 "Gmsh.y"
    {
      (yyval.v)[0] = 1.; (yyval.v)[1] = (yyvsp[(4) - (5)].d);
    ;}
    break;

  case 332:
#line 4095 "Gmsh.y"
    {
      (yyval.v)[0] = 2.; (yyval.v)[1] = (yyvsp[(4) - (5)].d);
    ;}
    break;

  case 333:
#line 4102 "Gmsh.y"
    {
    ;}
    break;

  case 334:
#line 4105 "Gmsh.y"
    {
    ;}
    break;

  case 335:
#line 4111 "Gmsh.y"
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

  case 336:
#line 4123 "Gmsh.y"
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

  case 337:
#line 4143 "Gmsh.y"
    {
      extr.mesh.ScaleLast = true;
    ;}
    break;

  case 338:
#line 4147 "Gmsh.y"
    {
      extr.mesh.Recombine = true;
    ;}
    break;

  case 339:
#line 4151 "Gmsh.y"
    {
      extr.mesh.Recombine = (yyvsp[(2) - (3)].d) ? true : false;
    ;}
    break;

  case 340:
#line 4155 "Gmsh.y"
    {
      extr.mesh.QuadToTri = QUADTRI_ADDVERTS_1;
    ;}
    break;

  case 341:
#line 4159 "Gmsh.y"
    {
      extr.mesh.QuadToTri = QUADTRI_ADDVERTS_1_RECOMB;
    ;}
    break;

  case 342:
#line 4163 "Gmsh.y"
    {
      extr.mesh.QuadToTri = QUADTRI_NOVERTS_1;
    ;}
    break;

  case 343:
#line 4167 "Gmsh.y"
    {
      extr.mesh.QuadToTri = QUADTRI_NOVERTS_1_RECOMB;
    ;}
    break;

  case 344:
#line 4171 "Gmsh.y"
    {
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(6) - (9)].l), tags);
      int num = (int)(yyvsp[(3) - (9)].d);
      GModel::current()->getGEOInternals()->addDiscreteSurface(num);
      extr.mesh.Holes[num].first = (yyvsp[(8) - (9)].d);
      extr.mesh.Holes[num].second = tags;
      List_Delete((yyvsp[(6) - (9)].l));
    ;}
    break;

  case 345:
#line 4180 "Gmsh.y"
    {
      if(!strcmp((yyvsp[(2) - (6)].c), "Index"))
        extr.mesh.BoundaryLayerIndex = (yyvsp[(4) - (6)].d);
      else if(!strcmp((yyvsp[(2) - (6)].c), "View"))
        extr.mesh.ViewIndex = (yyvsp[(4) - (6)].d);
      Free((yyvsp[(2) - (6)].c));
    ;}
    break;

  case 346:
#line 4192 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Union; ;}
    break;

  case 347:
#line 4193 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Intersection; ;}
    break;

  case 348:
#line 4194 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Difference; ;}
    break;

  case 349:
#line 4195 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Section; ;}
    break;

  case 350:
#line 4196 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Fragments; ;}
    break;

  case 351:
#line 4200 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 352:
#line 4201 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 353:
#line 4202 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 354:
#line 4203 "Gmsh.y"
    { (yyval.i) = (yyvsp[(2) - (3)].d) ? 1 : 0; ;}
    break;

  case 355:
#line 4204 "Gmsh.y"
    { (yyval.i) = (yyvsp[(3) - (4)].d) ? 2 : 0; ;}
    break;

  case 356:
#line 4209 "Gmsh.y"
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
        if((yyvsp[(1) - (9)].i) == OCC_Internals::Fragments)
          r = GModel::current()->getDiscreteCADInternals()->booleanFragments
            (object, tool, out, outMap, -1, (yyvsp[(4) - (9)].i), (yyvsp[(8) - (9)].i));
        else if((yyvsp[(1) - (9)].i) > OCC_Internals::Difference)
          yymsg(0, "BooleanSection not available with the Discrete geometry "
                "kernel");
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

  case 357:
#line 4250 "Gmsh.y"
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

  case 358:
#line 4277 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteClassify((yyvsp[(3) - (7)].l), (yyvsp[(6) - (7)].d), M_PI, (yyval.l));
      List_Delete((yyvsp[(3) - (7)].l));
    ;}
    break;

  case 359:
#line 4283 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteClassify((yyvsp[(3) - (9)].l), (yyvsp[(6) - (9)].d), (yyvsp[(8) - (9)].d), (yyval.l));
      List_Delete((yyvsp[(3) - (9)].l));
    ;}
    break;

  case 360:
#line 4289 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteShapeFromFile((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].d), M_PI, -1., (yyval.l));
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 361:
#line 4295 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteShapeFromFile((yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].d), (yyvsp[(7) - (8)].d), -1., (yyval.l));
      Free((yyvsp[(3) - (8)].c));
    ;}
    break;

  case 362:
#line 4301 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteShapeFromFile((yyvsp[(3) - (10)].c), (yyvsp[(5) - (10)].d), (yyvsp[(7) - (10)].d), (yyvsp[(9) - (10)].d), (yyval.l));
      Free((yyvsp[(3) - (10)].c));
    ;}
    break;

  case 363:
#line 4311 "Gmsh.y"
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
        if((yyvsp[(1) - (14)].i) == OCC_Internals::Fragments)
          r = GModel::current()->getDiscreteCADInternals()->booleanFragments
            (object, tool, out, outMap, (int)(yyvsp[(3) - (14)].d), (yyvsp[(8) - (14)].i), (yyvsp[(12) - (14)].i));
        else if((yyvsp[(1) - (14)].i) > OCC_Internals::Difference)
          yymsg(0, "BooleanSection not available with the Discrete geometry "
                "kernel");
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

  case 364:
#line 4349 "Gmsh.y"
    {
      (yyval.v)[0] = (yyval.v)[1] = 1.;
    ;}
    break;

  case 365:
#line 4353 "Gmsh.y"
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

  case 366:
#line 4365 "Gmsh.y"
    {
      (yyval.i) = -1; // left
    ;}
    break;

  case 367:
#line 4369 "Gmsh.y"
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

  case 368:
#line 4385 "Gmsh.y"
    {
     (yyval.l) = List_Create(1, 1, sizeof(double));
   ;}
    break;

  case 369:
#line 4389 "Gmsh.y"
    {
     (yyval.l) = (yyvsp[(2) - (2)].l);
   ;}
    break;

  case 370:
#line 4394 "Gmsh.y"
    {
      (yyval.i) = 45;
    ;}
    break;

  case 371:
#line 4398 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(2) - (2)].d);
    ;}
    break;

  case 372:
#line 4404 "Gmsh.y"
    {
      (yyval.l) = List_Create(1, 1, sizeof(double));
    ;}
    break;

  case 373:
#line 4408 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (2)].l);
    ;}
    break;

  case 374:
#line 4415 "Gmsh.y"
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

  case 375:
#line 4438 "Gmsh.y"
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

  case 376:
#line 4457 "Gmsh.y"
    {
      // transfinite constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      syncCAD(false);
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

  case 377:
#line 4500 "Gmsh.y"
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

  case 378:
#line 4545 "Gmsh.y"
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

  case 379:
#line 4585 "Gmsh.y"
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

  case 380:
#line 4605 "Gmsh.y"
    {
      // transfinite constraints are stored in GEO internals in addition to
      // GModel, as they can be copied around during GEO operations
      syncCAD(false);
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

  case 381:
#line 4628 "Gmsh.y"
    {
      int dim = (int)(yyvsp[(2) - (8)].i);
      int tag = (int)(yyvsp[(4) - (8)].d);
      int new_tag = (int)(yyvsp[(6) - (8)].d);
      GModel::current()->changeEntityTag(dim, tag, new_tag);
    ;}
    break;

  case 382:
#line 4635 "Gmsh.y"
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

  case 383:
#line 4646 "Gmsh.y"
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

  case 384:
#line 4661 "Gmsh.y"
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

  case 385:
#line 4676 "Gmsh.y"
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

  case 386:
#line 4704 "Gmsh.y"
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

  case 387:
#line 4728 "Gmsh.y"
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

  case 388:
#line 4753 "Gmsh.y"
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

  case 389:
#line 4785 "Gmsh.y"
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

  case 390:
#line 4813 "Gmsh.y"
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

  case 391:
#line 4839 "Gmsh.y"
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

  case 392:
#line 4865 "Gmsh.y"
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

  case 393:
#line 4891 "Gmsh.y"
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

  case 394:
#line 4917 "Gmsh.y"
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

  case 395:
#line 4938 "Gmsh.y"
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

  case 396:
#line 4950 "Gmsh.y"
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

  case 397:
#line 4996 "Gmsh.y"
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

  case 398:
#line 5046 "Gmsh.y"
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

  case 399:
#line 5057 "Gmsh.y"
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

  case 400:
#line 5069 "Gmsh.y"
    {
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(3) - (4)].l), tags);
      GModel::current()->getGEOInternals()->setCompoundMesh((yyvsp[(2) - (4)].i), tags);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 401:
#line 5075 "Gmsh.y"
    {
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(3) - (6)].l), tags);
      tags.push_back(- (int) (yyvsp[(5) - (6)].d));
      GModel::current()->getGEOInternals()->setCompoundMesh((yyvsp[(2) - (6)].i), tags);
      List_Delete((yyvsp[(3) - (6)].l));
    ;}
    break;

  case 402:
#line 5087 "Gmsh.y"
    {
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals())
        GModel::current()->getOCCInternals()->removeAllDuplicates();
      else
        GModel::current()->getGEOInternals()->removeAllDuplicates();
    ;}
    break;

  case 403:
#line 5094 "Gmsh.y"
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

  case 404:
#line 5109 "Gmsh.y"
    {
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(4) - (6)].l), tags);
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals())
        GModel::current()->getOCCInternals()->mergeVertices(tags);
      else
        GModel::current()->getGEOInternals()->mergeVertices(tags);
      List_Delete((yyvsp[(4) - (6)].l));
    ;}
    break;

  case 405:
#line 5118 "Gmsh.y"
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

  case 406:
#line 5140 "Gmsh.y"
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
           CTX::instance()->geom.occMakeSolids,
           CTX::instance()->geom.occFixTolerances);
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

  case 407:
#line 5173 "Gmsh.y"
    {
      DiscreteRecognize((yyvsp[(3) - (5)].l), -1.);
      List_Delete((yyvsp[(3) - (5)].l));
    ;}
    break;

  case 408:
#line 5178 "Gmsh.y"
    {
      DiscreteRecognize((yyvsp[(3) - (8)].l), (yyvsp[(6) - (8)].d));
      List_Delete((yyvsp[(3) - (8)].l));
    ;}
    break;

  case 409:
#line 5183 "Gmsh.y"
    {
      DiscreteFilter((yyvsp[(3) - (8)].l), (yyvsp[(6) - (8)].c), nullptr);
      List_Delete((yyvsp[(3) - (8)].l));
      Free((yyvsp[(6) - (8)].c));
    ;}
    break;

  case 410:
#line 5190 "Gmsh.y"
    {
      DiscreteFilter((yyvsp[(3) - (10)].l), (yyvsp[(6) - (10)].c), (yyvsp[(8) - (10)].l));
      List_Delete((yyvsp[(3) - (10)].l));
      Free((yyvsp[(6) - (10)].c));
      List_Delete((yyvsp[(8) - (10)].l));
    ;}
    break;

  case 411:
#line 5197 "Gmsh.y"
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

  case 412:
#line 5226 "Gmsh.y"
    { (yyval.c) = (char*)"Homology"; ;}
    break;

  case 413:
#line 5227 "Gmsh.y"
    { (yyval.c) = (char*)"Cohomology"; ;}
    break;

  case 414:
#line 5228 "Gmsh.y"
    { (yyval.c) = (char*)"Betti"; ;}
    break;

  case 415:
#line 5233 "Gmsh.y"
    {
      std::vector<int> domain, subdomain, dim;
      for(int i = 0; i < 4; i++) dim.push_back(i);
      GModel::current()->addHomologyRequest((yyvsp[(1) - (2)].c), domain, subdomain, dim);
    ;}
    break;

  case 416:
#line 5239 "Gmsh.y"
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

  case 417:
#line 5251 "Gmsh.y"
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

  case 418:
#line 5269 "Gmsh.y"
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

  case 419:
#line 5296 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (1)].d);           ;}
    break;

  case 420:
#line 5297 "Gmsh.y"
    { (yyval.d) = (yyvsp[(2) - (3)].d);           ;}
    break;

  case 421:
#line 5298 "Gmsh.y"
    { (yyval.d) = -(yyvsp[(2) - (2)].d);          ;}
    break;

  case 422:
#line 5299 "Gmsh.y"
    { (yyval.d) = (yyvsp[(2) - (2)].d);           ;}
    break;

  case 423:
#line 5300 "Gmsh.y"
    { (yyval.d) = !(yyvsp[(2) - (2)].d);          ;}
    break;

  case 424:
#line 5301 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) - (yyvsp[(3) - (3)].d);      ;}
    break;

  case 425:
#line 5302 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) + (yyvsp[(3) - (3)].d);      ;}
    break;

  case 426:
#line 5303 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) * (yyvsp[(3) - (3)].d);      ;}
    break;

  case 427:
#line 5305 "Gmsh.y"
    {
      if(!(yyvsp[(3) - (3)].d))
	yymsg(0, "Division by zero in '%g / %g'", (yyvsp[(1) - (3)].d), (yyvsp[(3) - (3)].d));
      else
	(yyval.d) = (yyvsp[(1) - (3)].d) / (yyvsp[(3) - (3)].d);
    ;}
    break;

  case 428:
#line 5311 "Gmsh.y"
    { (yyval.d) = (int)(yyvsp[(1) - (3)].d) | (int)(yyvsp[(3) - (3)].d); ;}
    break;

  case 429:
#line 5312 "Gmsh.y"
    { (yyval.d) = (int)(yyvsp[(1) - (3)].d) & (int)(yyvsp[(3) - (3)].d); ;}
    break;

  case 430:
#line 5313 "Gmsh.y"
    { (yyval.d) = (int)(yyvsp[(1) - (3)].d) % (int)(yyvsp[(3) - (3)].d); ;}
    break;

  case 431:
#line 5314 "Gmsh.y"
    { (yyval.d) = pow((yyvsp[(1) - (3)].d), (yyvsp[(3) - (3)].d));  ;}
    break;

  case 432:
#line 5315 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) < (yyvsp[(3) - (3)].d);      ;}
    break;

  case 433:
#line 5316 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) > (yyvsp[(3) - (3)].d);      ;}
    break;

  case 434:
#line 5317 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) <= (yyvsp[(3) - (3)].d);     ;}
    break;

  case 435:
#line 5318 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) >= (yyvsp[(3) - (3)].d);     ;}
    break;

  case 436:
#line 5319 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) == (yyvsp[(3) - (3)].d);     ;}
    break;

  case 437:
#line 5320 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) != (yyvsp[(3) - (3)].d);     ;}
    break;

  case 438:
#line 5321 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) && (yyvsp[(3) - (3)].d);     ;}
    break;

  case 439:
#line 5322 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) || (yyvsp[(3) - (3)].d);     ;}
    break;

  case 440:
#line 5323 "Gmsh.y"
    { (yyval.d) = ((int)(yyvsp[(1) - (3)].d) >> (int)(yyvsp[(3) - (3)].d)); ;}
    break;

  case 441:
#line 5324 "Gmsh.y"
    { (yyval.d) = ((int)(yyvsp[(1) - (3)].d) << (int)(yyvsp[(3) - (3)].d)); ;}
    break;

  case 442:
#line 5325 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (5)].d) ? (yyvsp[(3) - (5)].d) : (yyvsp[(5) - (5)].d); ;}
    break;

  case 443:
#line 5326 "Gmsh.y"
    { (yyval.d) = ((yyvsp[(3) - (4)].d) < 0) ? 0 : 1; ;}
    break;

  case 444:
#line 5327 "Gmsh.y"
    { (yyval.d) = exp((yyvsp[(3) - (4)].d));      ;}
    break;

  case 445:
#line 5328 "Gmsh.y"
    { (yyval.d) = log((yyvsp[(3) - (4)].d));      ;}
    break;

  case 446:
#line 5329 "Gmsh.y"
    { (yyval.d) = log10((yyvsp[(3) - (4)].d));    ;}
    break;

  case 447:
#line 5330 "Gmsh.y"
    { (yyval.d) = sqrt((yyvsp[(3) - (4)].d));     ;}
    break;

  case 448:
#line 5331 "Gmsh.y"
    { (yyval.d) = sin((yyvsp[(3) - (4)].d));      ;}
    break;

  case 449:
#line 5332 "Gmsh.y"
    { (yyval.d) = asin((yyvsp[(3) - (4)].d));     ;}
    break;

  case 450:
#line 5333 "Gmsh.y"
    { (yyval.d) = cos((yyvsp[(3) - (4)].d));      ;}
    break;

  case 451:
#line 5334 "Gmsh.y"
    { (yyval.d) = acos((yyvsp[(3) - (4)].d));     ;}
    break;

  case 452:
#line 5335 "Gmsh.y"
    { (yyval.d) = tan((yyvsp[(3) - (4)].d));      ;}
    break;

  case 453:
#line 5336 "Gmsh.y"
    { (yyval.d) = atan((yyvsp[(3) - (4)].d));     ;}
    break;

  case 454:
#line 5337 "Gmsh.y"
    { (yyval.d) = atan2((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d));;}
    break;

  case 455:
#line 5338 "Gmsh.y"
    { (yyval.d) = sinh((yyvsp[(3) - (4)].d));     ;}
    break;

  case 456:
#line 5339 "Gmsh.y"
    { (yyval.d) = cosh((yyvsp[(3) - (4)].d));     ;}
    break;

  case 457:
#line 5340 "Gmsh.y"
    { (yyval.d) = tanh((yyvsp[(3) - (4)].d));     ;}
    break;

  case 458:
#line 5341 "Gmsh.y"
    { (yyval.d) = fabs((yyvsp[(3) - (4)].d));     ;}
    break;

  case 459:
#line 5342 "Gmsh.y"
    { (yyval.d) = std::abs((yyvsp[(3) - (4)].d)); ;}
    break;

  case 460:
#line 5343 "Gmsh.y"
    { (yyval.d) = floor((yyvsp[(3) - (4)].d));    ;}
    break;

  case 461:
#line 5344 "Gmsh.y"
    { (yyval.d) = ceil((yyvsp[(3) - (4)].d));     ;}
    break;

  case 462:
#line 5345 "Gmsh.y"
    { (yyval.d) = floor((yyvsp[(3) - (4)].d) + 0.5); ;}
    break;

  case 463:
#line 5346 "Gmsh.y"
    { (yyval.d) = fmod((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 464:
#line 5347 "Gmsh.y"
    { (yyval.d) = fmod((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 465:
#line 5348 "Gmsh.y"
    { (yyval.d) = sqrt((yyvsp[(3) - (6)].d) * (yyvsp[(3) - (6)].d) + (yyvsp[(5) - (6)].d) * (yyvsp[(5) - (6)].d)); ;}
    break;

  case 466:
#line 5349 "Gmsh.y"
    { (yyval.d) = (yyvsp[(3) - (4)].d) * (double)rand() / (double)RAND_MAX; ;}
    break;

  case 467:
#line 5350 "Gmsh.y"
    { (yyval.d) = std::max((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 468:
#line 5351 "Gmsh.y"
    { (yyval.d) = std::min((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 469:
#line 5360 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (1)].d); ;}
    break;

  case 470:
#line 5361 "Gmsh.y"
    { (yyval.d) = 3.141592653589793; ;}
    break;

  case 471:
#line 5362 "Gmsh.y"
    { (yyval.d) = (double)ImbricatedTest; ;}
    break;

  case 472:
#line 5363 "Gmsh.y"
    { (yyval.d) = Msg::GetCommRank(); ;}
    break;

  case 473:
#line 5364 "Gmsh.y"
    { (yyval.d) = Msg::GetCommSize(); ;}
    break;

  case 474:
#line 5365 "Gmsh.y"
    { (yyval.d) = GetGmshMajorVersion(); ;}
    break;

  case 475:
#line 5366 "Gmsh.y"
    { (yyval.d) = GetGmshMinorVersion(); ;}
    break;

  case 476:
#line 5367 "Gmsh.y"
    { (yyval.d) = GetGmshPatchVersion(); ;}
    break;

  case 477:
#line 5368 "Gmsh.y"
    { (yyval.d) = Cpu(); ;}
    break;

  case 478:
#line 5369 "Gmsh.y"
    { (yyval.d) = GetMemoryUsage()/1024./1024.; ;}
    break;

  case 479:
#line 5370 "Gmsh.y"
    { (yyval.d) = TotalRam(); ;}
    break;

  case 480:
#line 5375 "Gmsh.y"
    { init_options(); ;}
    break;

  case 481:
#line 5377 "Gmsh.y"
    {
      std::vector<double> val(1, (yyvsp[(3) - (6)].d));
      Msg::ExchangeOnelabParameter("", val, floatOptions, charOptions);
      (yyval.d) = val[0];
    ;}
    break;

  case 482:
#line 5383 "Gmsh.y"
    {
      (yyval.d) = (yyvsp[(1) - (1)].d);
    ;}
    break;

  case 483:
#line 5387 "Gmsh.y"
    {
      (yyval.d) = Msg::GetOnelabNumber((yyvsp[(3) - (4)].c));
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 484:
#line 5392 "Gmsh.y"
    {
      (yyval.d) = Msg::GetOnelabNumber((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].d));
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 485:
#line 5397 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(1) - (1)].c2).char1, (yyvsp[(1) - (1)].c2).char2);
    ;}
    break;

  case 486:
#line 5401 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float(nullptr, (yyvsp[(1) - (4)].c), 2, (int)(yyvsp[(3) - (4)].d));
    ;}
    break;

  case 487:
#line 5405 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float(nullptr, (yyvsp[(1) - (4)].c), 2, (int)(yyvsp[(3) - (4)].d));
    ;}
    break;

  case 488:
#line 5409 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(3) - (4)].c2).char1, (yyvsp[(3) - (4)].c2).char2, 1, 0, 0., 1);
    ;}
    break;

  case 489:
#line 5413 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(3) - (6)].c2).char1, (yyvsp[(3) - (6)].c2).char2, (yyvsp[(5) - (6)].c), 0, 0., 1);
    ;}
    break;

  case 490:
#line 5417 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(3) - (5)].c2).char1, (yyvsp[(3) - (5)].c2).char2, 1, 0, (yyvsp[(4) - (5)].d), 2);
    ;}
    break;

  case 491:
#line 5421 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(3) - (7)].c2).char1, (yyvsp[(3) - (7)].c2).char2, (yyvsp[(5) - (7)].c), 0, (yyvsp[(6) - (7)].d), 2);
    ;}
    break;

  case 492:
#line 5425 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(3) - (8)].c2).char1, (yyvsp[(3) - (8)].c2).char2, 2, (int)(yyvsp[(5) - (8)].d), (yyvsp[(7) - (8)].d), 2);
    ;}
    break;

  case 493:
#line 5429 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(3) - (10)].c2).char1, (yyvsp[(3) - (10)].c2).char2, (yyvsp[(5) - (10)].c), (int)(yyvsp[(7) - (10)].d), (yyvsp[(9) - (10)].d), 2);
    ;}
    break;

  case 494:
#line 5433 "Gmsh.y"
    {
      std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(3) - (4)].c));
      (yyval.d) = !StatFile(tmp);
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 495:
#line 5439 "Gmsh.y"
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

  case 496:
#line 5454 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float_getDim((yyvsp[(2) - (6)].c2).char1, (yyvsp[(2) - (6)].c2).char2, (yyvsp[(4) - (6)].c));
    ;}
    break;

  case 497:
#line 5458 "Gmsh.y"
    {
      std::string struct_namespace((yyvsp[(3) - (4)].c));
      (yyval.d) = (double)gmsh_yynamespaces[struct_namespace].size();
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 498:
#line 5464 "Gmsh.y"
    {
      std::string struct_namespace(std::string(""));
      (yyval.d) = (double)gmsh_yynamespaces[struct_namespace].size();
    ;}
    break;

  case 499:
#line 5469 "Gmsh.y"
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

  case 500:
#line 5488 "Gmsh.y"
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

  case 501:
#line 5508 "Gmsh.y"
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

  case 502:
#line 5529 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float(nullptr, (yyvsp[(1) - (3)].c), (yyvsp[(3) - (3)].c));
    ;}
    break;

  case 503:
#line 5533 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c), (yyvsp[(5) - (5)].c));
    ;}
    break;

  case 504:
#line 5537 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float(nullptr, (yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].c), (int)(yyvsp[(5) - (6)].d));
    ;}
    break;

  case 505:
#line 5541 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(1) - (8)].c), (yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].c), (int)(yyvsp[(7) - (8)].d));
    ;}
    break;

  case 506:
#line 5545 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float(nullptr, (yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].c), (int)(yyvsp[(5) - (6)].d));
    ;}
    break;

  case 507:
#line 5549 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(1) - (8)].c), (yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].c), (int)(yyvsp[(7) - (8)].d));
    ;}
    break;

  case 508:
#line 5553 "Gmsh.y"
    {
      NumberOption(GMSH_GET, (yyvsp[(1) - (6)].c), (int)(yyvsp[(3) - (6)].d), (yyvsp[(6) - (6)].c), (yyval.d));
      Free((yyvsp[(1) - (6)].c)); Free((yyvsp[(6) - (6)].c));
    ;}
    break;

  case 509:
#line 5558 "Gmsh.y"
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

  case 510:
#line 5568 "Gmsh.y"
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

  case 511:
#line 5578 "Gmsh.y"
    {
      (yyval.d) = Msg::GetValue((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].d));
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 512:
#line 5583 "Gmsh.y"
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

  case 513:
#line 5594 "Gmsh.y"
    {
      std::string s((yyvsp[(3) - (6)].c)), substr((yyvsp[(5) - (6)].c));
      if(s.find(substr) != std::string::npos)
        (yyval.d) = 1.;
      else
        (yyval.d) = 0.;
      Free((yyvsp[(3) - (6)].c)); Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 514:
#line 5603 "Gmsh.y"
    {
      (yyval.d) = strlen((yyvsp[(3) - (4)].c));
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 515:
#line 5608 "Gmsh.y"
    {
      (yyval.d) = strcmp((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].c));
      Free((yyvsp[(3) - (6)].c)); Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 516:
#line 5613 "Gmsh.y"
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

  case 517:
#line 5640 "Gmsh.y"
    { (yyval.d) = 0.; ;}
    break;

  case 518:
#line 5642 "Gmsh.y"
    { (yyval.d) = (yyvsp[(2) - (2)].d);;}
    break;

  case 519:
#line 5647 "Gmsh.y"
    { (yyval.c) = nullptr; ;}
    break;

  case 520:
#line 5649 "Gmsh.y"
    { (yyval.c) = (yyvsp[(2) - (2)].c);;}
    break;

  case 521:
#line 5654 "Gmsh.y"
    {
      std::string struct_namespace((yyvsp[(2) - (3)].c2).char1? (yyvsp[(2) - (3)].c2).char1 : std::string("")),
        struct_name((yyvsp[(2) - (3)].c2).char2);
      init_options
        (gmsh_yynamespaces.getMember_ValMax(struct_namespace, struct_name));
    ;}
    break;

  case 522:
#line 5661 "Gmsh.y"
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

  case 523:
#line 5677 "Gmsh.y"
    { (yyval.c2).char1 = nullptr; (yyval.c2).char2 = (yyvsp[(1) - (1)].c); ;}
    break;

  case 524:
#line 5679 "Gmsh.y"
    { (yyval.c2).char1 = (yyvsp[(1) - (3)].c); (yyval.c2).char2 = (yyvsp[(3) - (3)].c); ;}
    break;

  case 525:
#line 5684 "Gmsh.y"
    { (yyval.i) = 99; ;}
    break;

  case 526:
#line 5686 "Gmsh.y"
    { (yyval.i) = (int)(yyvsp[(2) - (2)].d); ;}
    break;

  case 527:
#line 5691 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 528:
#line 5693 "Gmsh.y"
    { (yyval.i) = (yyvsp[(2) - (3)].i); ;}
    break;

  case 529:
#line 5698 "Gmsh.y"
    {
      memcpy((yyval.v), (yyvsp[(1) - (1)].v), 5 * sizeof(double));
    ;}
    break;

  case 530:
#line 5702 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = -(yyvsp[(2) - (2)].v)[i];
    ;}
    break;

  case 531:
#line 5706 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = (yyvsp[(2) - (2)].v)[i];
    ;}
    break;

  case 532:
#line 5710 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = (yyvsp[(1) - (3)].v)[i] - (yyvsp[(3) - (3)].v)[i];
    ;}
    break;

  case 533:
#line 5714 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = (yyvsp[(1) - (3)].v)[i] + (yyvsp[(3) - (3)].v)[i];
    ;}
    break;

  case 534:
#line 5721 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (11)].d);  (yyval.v)[1] = (yyvsp[(4) - (11)].d);  (yyval.v)[2] = (yyvsp[(6) - (11)].d);  (yyval.v)[3] = (yyvsp[(8) - (11)].d); (yyval.v)[4] = (yyvsp[(10) - (11)].d);
    ;}
    break;

  case 535:
#line 5725 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (9)].d);  (yyval.v)[1] = (yyvsp[(4) - (9)].d);  (yyval.v)[2] = (yyvsp[(6) - (9)].d);  (yyval.v)[3] = (yyvsp[(8) - (9)].d); (yyval.v)[4] = 1.0;
    ;}
    break;

  case 536:
#line 5729 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (7)].d);  (yyval.v)[1] = (yyvsp[(4) - (7)].d);  (yyval.v)[2] = (yyvsp[(6) - (7)].d);  (yyval.v)[3] = 0.0; (yyval.v)[4] = 1.0;
    ;}
    break;

  case 537:
#line 5733 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (7)].d);  (yyval.v)[1] = (yyvsp[(4) - (7)].d);  (yyval.v)[2] = (yyvsp[(6) - (7)].d);  (yyval.v)[3] = 0.0; (yyval.v)[4] = 1.0;
    ;}
    break;

  case 538:
#line 5740 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(List_T*));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].l)));
    ;}
    break;

  case 539:
#line 5745 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].l)));
    ;}
    break;

  case 540:
#line 5752 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].d)));
    ;}
    break;

  case 541:
#line 5757 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(1) - (1)].l);
    ;}
    break;

  case 542:
#line 5761 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
    ;}
    break;

  case 543:
#line 5765 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (3)].l);
    ;}
    break;

  case 544:
#line 5769 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) = - (*pd);
      }
    ;}
    break;

  case 545:
#line 5777 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(4) - (5)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) *= (yyvsp[(1) - (5)].d);
      }
    ;}
    break;

  case 546:
#line 5788 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
    ;}
    break;

  case 547:
#line 5792 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (3)].l);
    ;}
    break;

  case 548:
#line 5796 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) = - (*pd);
      }
    ;}
    break;

  case 549:
#line 5807 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(1) - (1)].l);
    ;}
    break;

  case 550:
#line 5811 "Gmsh.y"
    {
      (yyval.l) = 0;
    ;}
    break;

  case 551:
#line 5815 "Gmsh.y"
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

  case 552:
#line 5829 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (2)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) = - (*pd);
      }
    ;}
    break;

  case 553:
#line 5837 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (3)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) *= (yyvsp[(1) - (3)].d);
      }
    ;}
    break;

  case 554:
#line 5845 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      for(double d = (yyvsp[(1) - (3)].d); ((yyvsp[(1) - (3)].d) < (yyvsp[(3) - (3)].d)) ? (d <= (yyvsp[(3) - (3)].d)) : (d >= (yyvsp[(3) - (3)].d));
          ((yyvsp[(1) - (3)].d) < (yyvsp[(3) - (3)].d)) ? (d += 1.) : (d -= 1.))
	List_Add((yyval.l), &d);
    ;}
    break;

  case 555:
#line 5852 "Gmsh.y"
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

  case 556:
#line 5862 "Gmsh.y"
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

  case 557:
#line 5885 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags(0, (yyval.l));
    ;}
    break;

  case 558:
#line 5890 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags(0, (yyval.l));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 559:
#line 5896 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags((yyvsp[(1) - (4)].i), (yyval.l));
    ;}
    break;

  case 560:
#line 5901 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags((yyvsp[(1) - (2)].i), (yyval.l));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 561:
#line 5907 "Gmsh.y"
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

  case 562:
#line 5918 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getElementaryTagsForPhysicalNames((yyvsp[(2) - (5)].i), (yyvsp[(4) - (5)].l), (yyval.l));
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 563:
#line 5924 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getParentTags((yyvsp[(2) - (3)].i), (yyvsp[(3) - (3)].l), (yyval.l));
      List_Delete((yyvsp[(3) - (3)].l));
    ;}
    break;

  case 564:
#line 5930 "Gmsh.y"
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

  case 565:
#line 5944 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getBoundingBox((yyvsp[(2) - (5)].i), (yyvsp[(4) - (5)].l), (yyval.l));
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 566:
#line 5950 "Gmsh.y"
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

  case 567:
#line 5962 "Gmsh.y"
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

  case 568:
#line 5976 "Gmsh.y"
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

  case 569:
#line 5989 "Gmsh.y"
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

  case 570:
#line 6015 "Gmsh.y"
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

  case 571:
#line 6034 "Gmsh.y"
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

  case 572:
#line 6050 "Gmsh.y"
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

  case 573:
#line 6065 "Gmsh.y"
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

  case 574:
#line 6081 "Gmsh.y"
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

  case 575:
#line 6098 "Gmsh.y"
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

  case 576:
#line 6108 "Gmsh.y"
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

  case 577:
#line 6118 "Gmsh.y"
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

  case 578:
#line 6128 "Gmsh.y"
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

  case 579:
#line 6140 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfFloat(nullptr, (yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c));
    ;}
    break;

  case 580:
#line 6144 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfFloat((yyvsp[(1) - (7)].c), (yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].c));
    ;}
    break;

  case 581:
#line 6149 "Gmsh.y"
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

  case 582:
#line 6161 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
    ;}
    break;

  case 583:
#line 6165 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
    ;}
    break;

  case 584:
#line 6169 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(4) - (6)].l);
    ;}
    break;

  case 585:
#line 6173 "Gmsh.y"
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

  case 586:
#line 6191 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(double));
      for(int i = 0; i < (int)(yyvsp[(7) - (8)].d); i++) {
	double d = (yyvsp[(3) - (8)].d) + ((yyvsp[(5) - (8)].d)-(yyvsp[(3) - (8)].d))*(double)i/((yyvsp[(7) - (8)].d)-1);
	List_Add((yyval.l), &d);
      }
    ;}
    break;

  case 587:
#line 6199 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(double));
      for(int i = 0; i < (int)(yyvsp[(7) - (8)].d); i++) {
	double d = pow(10,(yyvsp[(3) - (8)].d) + ((yyvsp[(5) - (8)].d)-(yyvsp[(3) - (8)].d))*(double)i/((yyvsp[(7) - (8)].d)-1));
	List_Add((yyval.l), &d);
      }
    ;}
    break;

  case 588:
#line 6207 "Gmsh.y"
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

  case 589:
#line 6236 "Gmsh.y"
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

  case 590:
#line 6246 "Gmsh.y"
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

  case 591:
#line 6262 "Gmsh.y"
    {
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
        double *d = (double*)List_Pointer((yyvsp[(3) - (4)].l), i);
        *d = std::abs(*d);
      }
      (yyval.l) = (yyvsp[(3) - (4)].l);
    ;}
    break;

  case 592:
#line 6273 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].d)));
    ;}
    break;

  case 593:
#line 6278 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(1) - (1)].l);
    ;}
    break;

  case 594:
#line 6282 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].d)));
    ;}
    break;

  case 595:
#line 6286 "Gmsh.y"
    {
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (3)].l)); i++){
	double d;
	List_Read((yyvsp[(3) - (3)].l), i, &d);
	List_Add((yyval.l), &d);
      }
      List_Delete((yyvsp[(3) - (3)].l));
    ;}
    break;

  case 596:
#line 6298 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(char*));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].c)));
    ;}
    break;

  case 597:
#line 6303 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].c)));
    ;}
    break;

  case 598:
#line 6310 "Gmsh.y"
    {
      (yyval.u) = CTX::instance()->packColor((int)(yyvsp[(2) - (9)].d), (int)(yyvsp[(4) - (9)].d), (int)(yyvsp[(6) - (9)].d), (int)(yyvsp[(8) - (9)].d));
    ;}
    break;

  case 599:
#line 6314 "Gmsh.y"
    {
      (yyval.u) = CTX::instance()->packColor((int)(yyvsp[(2) - (7)].d), (int)(yyvsp[(4) - (7)].d), (int)(yyvsp[(6) - (7)].d), 255);
    ;}
    break;

  case 600:
#line 6326 "Gmsh.y"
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

  case 601:
#line 6343 "Gmsh.y"
    {
      unsigned int val = 0;
      ColorOption(GMSH_GET, (yyvsp[(1) - (5)].c), 0, (yyvsp[(5) - (5)].c), val);
      (yyval.u) = val;
      Free((yyvsp[(1) - (5)].c)); Free((yyvsp[(5) - (5)].c));
    ;}
    break;

  case 602:
#line 6353 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (3)].l);
    ;}
    break;

  case 603:
#line 6357 "Gmsh.y"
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

  case 604:
#line 6372 "Gmsh.y"
    {
      (yyval.l) = List_Create(256, 10, sizeof(unsigned int));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].u)));
    ;}
    break;

  case 605:
#line 6377 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].u)));
    ;}
    break;

  case 606:
#line 6384 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(1) - (1)].c);
    ;}
    break;

  case 607:
#line 6388 "Gmsh.y"
    {
      // No need to extend to Struct_FullName (a Tag is not a String)
      (yyval.c) = treat_Struct_FullName_String(nullptr, (yyvsp[(1) - (1)].c));
    ;}
    break;

  case 608:
#line 6393 "Gmsh.y"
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

  case 609:
#line 6407 "Gmsh.y"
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

  case 610:
#line 6421 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String(nullptr, (yyvsp[(1) - (3)].c), (yyvsp[(3) - (3)].c));
    ;}
    break;

  case 611:
#line 6425 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String((yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c), (yyvsp[(5) - (5)].c));
    ;}
    break;

  case 612:
#line 6429 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String(nullptr, (yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].c), (int)(yyvsp[(5) - (6)].d));
    ;}
    break;

  case 613:
#line 6433 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String((yyvsp[(1) - (8)].c), (yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].c), (int)(yyvsp[(7) - (8)].d));
    ;}
    break;

  case 614:
#line 6437 "Gmsh.y"
    {
      std::string out;
      StringOption(GMSH_GET, (yyvsp[(1) - (6)].c), (int)(yyvsp[(3) - (6)].d), (yyvsp[(6) - (6)].c), out);
      (yyval.c) = (char*)Malloc((out.size() + 1) * sizeof(char));
      strcpy((yyval.c), out.c_str());
      Free((yyvsp[(1) - (6)].c)); Free((yyvsp[(6) - (6)].c));
    ;}
    break;

  case 615:
#line 6445 "Gmsh.y"
    {
      std::string name = GModel::current()->getElementaryName((yyvsp[(1) - (4)].i), (int)(yyvsp[(3) - (4)].d));
      (yyval.c) = (char*)Malloc((name.size() + 1) * sizeof(char));
      strcpy((yyval.c), name.c_str());
    ;}
    break;

  case 616:
#line 6451 "Gmsh.y"
    {
      std::string name = GModel::current()->getPhysicalName((yyvsp[(2) - (5)].i), (int)(yyvsp[(4) - (5)].d));
      (yyval.c) = (char*)Malloc((name.size() + 1) * sizeof(char));
      strcpy((yyval.c), name.c_str());
    ;}
    break;

  case 617:
#line 6460 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(1) - (1)].c);
    ;}
    break;

  case 618:
#line 6464 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 619:
#line 6468 "Gmsh.y"
    {
      (yyval.c) = (char *)Malloc(32 * sizeof(char));
      time_t now;
      time(&now);
      strcpy((yyval.c), ctime(&now));
      (yyval.c)[strlen((yyval.c)) - 1] = '\0';
    ;}
    break;

  case 620:
#line 6476 "Gmsh.y"
    {
      std::string exe = Msg::GetExecutableName();
      (yyval.c) = (char *)Malloc(exe.size() + 1);
      strcpy((yyval.c), exe.c_str());
    ;}
    break;

  case 621:
#line 6482 "Gmsh.y"
    {
      std::string action = Msg::GetOnelabAction();
      (yyval.c) = (char *)Malloc(action.size() + 1);
      strcpy((yyval.c), action.c_str());
    ;}
    break;

  case 622:
#line 6488 "Gmsh.y"
    {
      (yyval.c) = strsave((char*)"Gmsh");
    ;}
    break;

  case 623:
#line 6492 "Gmsh.y"
    {
      std::string env = GetEnvironmentVar((yyvsp[(3) - (4)].c));
      (yyval.c) = (char *)Malloc((env.size() + 1) * sizeof(char));
      strcpy((yyval.c), env.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 624:
#line 6499 "Gmsh.y"
    {
      std::string s = Msg::GetString((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].c));
      (yyval.c) = (char *)Malloc((s.size() + 1) * sizeof(char));
      strcpy((yyval.c), s.c_str());
      Free((yyvsp[(3) - (6)].c));
      Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 625:
#line 6507 "Gmsh.y"
    {
      std::string s = Msg::GetOnelabString((yyvsp[(3) - (4)].c));
      (yyval.c) = (char *)Malloc((s.size() + 1) * sizeof(char));
      strcpy((yyval.c), s.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 626:
#line 6514 "Gmsh.y"
    {
      std::string s = Msg::GetOnelabString((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].c));
      (yyval.c) = (char *)Malloc((s.size() + 1) * sizeof(char));
      strcpy((yyval.c), s.c_str());
      Free((yyvsp[(3) - (6)].c));
      Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 627:
#line 6523 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_String(nullptr, (yyvsp[(3) - (5)].c2).char2, 1, 0, (yyvsp[(4) - (5)].c), 2);
    ;}
    break;

  case 628:
#line 6527 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String((yyvsp[(3) - (7)].c2).char1, (yyvsp[(3) - (7)].c2).char2, (yyvsp[(5) - (7)].c), 0, (yyvsp[(6) - (7)].c), 2);
    ;}
    break;

  case 629:
#line 6531 "Gmsh.y"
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

  case 630:
#line 6546 "Gmsh.y"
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

  case 631:
#line 6560 "Gmsh.y"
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

  case 632:
#line 6574 "Gmsh.y"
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

  case 633:
#line 6586 "Gmsh.y"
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

  case 634:
#line 6602 "Gmsh.y"
    {
      int i = 0;
      while ((yyvsp[(3) - (4)].c)[i]) {
        (yyvsp[(3) - (4)].c)[i] = toupper((yyvsp[(3) - (4)].c)[i]);
        i++;
      }
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 635:
#line 6611 "Gmsh.y"
    {
      int i = 0;
      while ((yyvsp[(3) - (4)].c)[i]) {
        (yyvsp[(3) - (4)].c)[i] = tolower((yyvsp[(3) - (4)].c)[i]);
        i++;
      }
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 636:
#line 6620 "Gmsh.y"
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

  case 637:
#line 6630 "Gmsh.y"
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

  case 638:
#line 6641 "Gmsh.y"
    {
      std::string in = (yyvsp[(3) - (8)].c);
      std::string out = in.substr((int)(yyvsp[(5) - (8)].d), (int)(yyvsp[(7) - (8)].d));
      (yyval.c) = (char *)Malloc((out.size() + 1) * sizeof(char));
      strcpy((yyval.c), out.c_str());
      Free((yyvsp[(3) - (8)].c));
    ;}
    break;

  case 639:
#line 6649 "Gmsh.y"
    {
      std::string in = (yyvsp[(3) - (6)].c);
      std::string out = in.substr((int)(yyvsp[(5) - (6)].d), std::string::npos);
      (yyval.c) = (char *)Malloc((out.size() + 1) * sizeof(char));
      strcpy((yyval.c), out.c_str());
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 640:
#line 6657 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 641:
#line 6661 "Gmsh.y"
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

  case 642:
#line 6679 "Gmsh.y"
    {
      std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(3) - (4)].c));
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 643:
#line 6686 "Gmsh.y"
    {
      std::string tmp = SplitFileName(GetAbsolutePath(gmsh_yyname))[0];
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
    ;}
    break;

  case 644:
#line 6692 "Gmsh.y"
    {
      std::string tmp = GetFileNameWithoutPath(gmsh_yyname);
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
    ;}
    break;

  case 645:
#line 6698 "Gmsh.y"
    {
      std::string tmp = SplitFileName((yyvsp[(3) - (4)].c))[0];
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 646:
#line 6705 "Gmsh.y"
    {
      std::string tmp = GetAbsolutePath((yyvsp[(3) - (4)].c));
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 647:
#line 6712 "Gmsh.y"
    { init_options(); ;}
    break;

  case 648:
#line 6714 "Gmsh.y"
    {
      std::string val((yyvsp[(3) - (6)].c));
      Msg::ExchangeOnelabParameter("", val, floatOptions, charOptions);
      (yyval.c) = (char*)Malloc((val.size() + 1) * sizeof(char));
      strcpy((yyval.c), val.c_str());
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 649:
#line 6722 "Gmsh.y"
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

  case 650:
#line 6746 "Gmsh.y"
    { struct_namespace = std::string(""); (yyval.d) = (yyvsp[(2) - (2)].d); ;}
    break;

  case 651:
#line 6748 "Gmsh.y"
    { struct_namespace = (yyvsp[(1) - (4)].c); Free((yyvsp[(1) - (4)].c)); (yyval.d) = (yyvsp[(4) - (4)].d); ;}
    break;

  case 652:
#line 6754 "Gmsh.y"
    { (yyval.l) = (yyvsp[(3) - (4)].l); ;}
    break;

  case 653:
#line 6759 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 654:
#line 6761 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 655:
#line 6766 "Gmsh.y"
    { (yyval.l) = (yyvsp[(2) - (3)].l); ;}
    break;

  case 656:
#line 6771 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(char*));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].c)));
    ;}
    break;

  case 657:
#line 6776 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 658:
#line 6778 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].c)));
    ;}
    break;

  case 659:
#line 6782 "Gmsh.y"
    {
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (3)].l)); i++){
	char* c;
	List_Read((yyvsp[(3) - (3)].l), i, &c);
	List_Add((yyval.l), &c);
      }
      List_Delete((yyvsp[(3) - (3)].l));
    ;}
    break;

  case 660:
#line 6794 "Gmsh.y"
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

  case 661:
#line 6808 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfString(nullptr, (yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c));
    ;}
    break;

  case 662:
#line 6812 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfString((yyvsp[(1) - (7)].c), (yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].c));
    ;}
    break;

  case 663:
#line 6819 "Gmsh.y"
    {
      char tmpstr[256];
      sprintf(tmpstr, "_%d", (int)(yyvsp[(4) - (5)].d));
      (yyval.c) = (char *)Malloc((strlen((yyvsp[(1) - (5)].c))+strlen(tmpstr) + 1) * sizeof(char));
      strcpy((yyval.c), (yyvsp[(1) - (5)].c)); strcat((yyval.c), tmpstr);
      Free((yyvsp[(1) - (5)].c));
    ;}
    break;

  case 664:
#line 6827 "Gmsh.y"
    {
      char tmpstr[256];
      sprintf(tmpstr, "_%d", (int)(yyvsp[(4) - (5)].d));
      (yyval.c) = (char *)Malloc((strlen((yyvsp[(1) - (5)].c))+strlen(tmpstr) + 1) * sizeof(char)) ;
      strcpy((yyval.c), (yyvsp[(1) - (5)].c)) ; strcat((yyval.c), tmpstr) ;
      Free((yyvsp[(1) - (5)].c));
    ;}
    break;

  case 665:
#line 6835 "Gmsh.y"
    {
      char tmpstr[256];
      sprintf(tmpstr, "_%d", (int)(yyvsp[(7) - (8)].d));
      (yyval.c) = (char *)Malloc((strlen((yyvsp[(3) - (8)].c))+strlen(tmpstr) + 1) * sizeof(char));
      strcpy((yyval.c), (yyvsp[(3) - (8)].c)); strcat((yyval.c), tmpstr);
      Free((yyvsp[(3) - (8)].c));
    ;}
    break;

  case 666:
#line 6846 "Gmsh.y"
    { (yyval.c) = (yyvsp[(1) - (1)].c); ;}
    break;

  case 667:
#line 6848 "Gmsh.y"
    { (yyval.c) = (yyvsp[(1) - (1)].c); ;}
    break;

  case 668:
#line 6851 "Gmsh.y"
    { (yyval.c) = (yyvsp[(3) - (4)].c); ;}
    break;


/* Line 1267 of yacc.c.  */
#line 15370 "Gmsh.tab.cpp"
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


#line 6854 "Gmsh.y"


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

