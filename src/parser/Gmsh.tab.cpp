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
     tIntersect = 429,
     tMeshAlgorithm = 430,
     tReverseMesh = 431,
     tMeshSize = 432,
     tMeshSizeFromBoundary = 433,
     tLayers = 434,
     tScaleLast = 435,
     tHole = 436,
     tAlias = 437,
     tAliasWithOptions = 438,
     tCopyOptions = 439,
     tQuadTriAddVerts = 440,
     tQuadTriNoNewVerts = 441,
     tRecombLaterals = 442,
     tTransfQuadTri = 443,
     tText2D = 444,
     tText3D = 445,
     tInterpolationScheme = 446,
     tTime = 447,
     tCombine = 448,
     tBSpline = 449,
     tBezier = 450,
     tNurbs = 451,
     tNurbsOrder = 452,
     tNurbsKnots = 453,
     tColor = 454,
     tColorTable = 455,
     tFor = 456,
     tIn = 457,
     tEndFor = 458,
     tIf = 459,
     tElseIf = 460,
     tElse = 461,
     tEndIf = 462,
     tExit = 463,
     tAbort = 464,
     tField = 465,
     tReturn = 466,
     tCall = 467,
     tSlide = 468,
     tMacro = 469,
     tShow = 470,
     tHide = 471,
     tGetValue = 472,
     tGetStringValue = 473,
     tGetEnv = 474,
     tGetString = 475,
     tGetNumber = 476,
     tUnique = 477,
     tSetMaxTag = 478,
     tHomology = 479,
     tCohomology = 480,
     tBetti = 481,
     tExists = 482,
     tFileExists = 483,
     tGetForced = 484,
     tGetForcedStr = 485,
     tGMSH_MAJOR_VERSION = 486,
     tGMSH_MINOR_VERSION = 487,
     tGMSH_PATCH_VERSION = 488,
     tGmshExecutableName = 489,
     tSetPartition = 490,
     tNameToString = 491,
     tStringToName = 492,
     tUnsplitWindow = 493,
     tAFFECTDIVIDE = 494,
     tAFFECTTIMES = 495,
     tAFFECTMINUS = 496,
     tAFFECTPLUS = 497,
     tOR = 498,
     tAND = 499,
     tNOTEQUAL = 500,
     tEQUAL = 501,
     tGREATERGREATER = 502,
     tLESSLESS = 503,
     tGREATEROREQUAL = 504,
     tLESSOREQUAL = 505,
     UNARYPREC = 506,
     tMINUSMINUS = 507,
     tPLUSPLUS = 508,
     NOUSING = 509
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
#define tIntersect 429
#define tMeshAlgorithm 430
#define tReverseMesh 431
#define tMeshSize 432
#define tMeshSizeFromBoundary 433
#define tLayers 434
#define tScaleLast 435
#define tHole 436
#define tAlias 437
#define tAliasWithOptions 438
#define tCopyOptions 439
#define tQuadTriAddVerts 440
#define tQuadTriNoNewVerts 441
#define tRecombLaterals 442
#define tTransfQuadTri 443
#define tText2D 444
#define tText3D 445
#define tInterpolationScheme 446
#define tTime 447
#define tCombine 448
#define tBSpline 449
#define tBezier 450
#define tNurbs 451
#define tNurbsOrder 452
#define tNurbsKnots 453
#define tColor 454
#define tColorTable 455
#define tFor 456
#define tIn 457
#define tEndFor 458
#define tIf 459
#define tElseIf 460
#define tElse 461
#define tEndIf 462
#define tExit 463
#define tAbort 464
#define tField 465
#define tReturn 466
#define tCall 467
#define tSlide 468
#define tMacro 469
#define tShow 470
#define tHide 471
#define tGetValue 472
#define tGetStringValue 473
#define tGetEnv 474
#define tGetString 475
#define tGetNumber 476
#define tUnique 477
#define tSetMaxTag 478
#define tHomology 479
#define tCohomology 480
#define tBetti 481
#define tExists 482
#define tFileExists 483
#define tGetForced 484
#define tGetForcedStr 485
#define tGMSH_MAJOR_VERSION 486
#define tGMSH_MINOR_VERSION 487
#define tGMSH_PATCH_VERSION 488
#define tGmshExecutableName 489
#define tSetPartition 490
#define tNameToString 491
#define tStringToName 492
#define tUnsplitWindow 493
#define tAFFECTDIVIDE 494
#define tAFFECTTIMES 495
#define tAFFECTMINUS 496
#define tAFFECTPLUS 497
#define tOR 498
#define tAND 499
#define tNOTEQUAL 500
#define tEQUAL 501
#define tGREATERGREATER 502
#define tLESSLESS 503
#define tGREATEROREQUAL 504
#define tLESSOREQUAL 505
#define UNARYPREC 506
#define tMINUSMINUS 507
#define tPLUSPLUS 508
#define NOUSING 509




/* Copy the first part of user declarations.  */
#line 1 "Gmsh.y"

// Gmsh - Copyright (C) 1997-2026 C. Geuzaine, J.-F. Remacle
//
// See the LICENSE.txt file in the Gmsh root directory for license information.
// Please report all issues on https://gitlab.onelab.info/gmsh/gmsh/issues.

#include <sstream>
#include <map>
#include <string.h>
#include <ctype.h>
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
  if(extr.mesh.Size > 0.)
    yymsg(0, "MeshSize{} only applies to the automatic extrusion of volumes");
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
#line 243 "Gmsh.y"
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
#line 865 "Gmsh.tab.cpp"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif



/* Copy the second part of user declarations.  */


/* Line 216 of yacc.c.  */
#line 878 "Gmsh.tab.cpp"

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
#define YYLAST   18796

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  277
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  118
/* YYNRULES -- Number of rules.  */
#define YYNRULES  666
/* YYNRULES -- Number of states.  */
#define YYNSTATES  2313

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
       2,     2,     2,   261,     2,   273,     2,   258,   260,     2,
     266,   267,   256,   254,   276,   255,   272,   257,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     248,     2,   249,   243,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,   268,     2,   269,   265,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,   270,   259,   271,   274,     2,     2,     2,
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
     235,   236,   237,   238,   239,   240,   241,   242,   244,   245,
     246,   247,   250,   251,   252,   253,   262,   263,   264,   275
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
    1622,  1627,  1629,  1631,  1632,  1640,  1641,  1655,  1656,  1672,
    1673,  1681,  1691,  1701,  1704,  1708,  1719,  1733,  1734,  1740,
    1746,  1748,  1751,  1752,  1754,  1760,  1768,  1774,  1777,  1780,
    1784,  1787,  1791,  1801,  1808,  1810,  1812,  1814,  1816,  1818,
    1819,  1822,  1826,  1830,  1835,  1845,  1850,  1858,  1868,  1875,
    1884,  1895,  1910,  1911,  1915,  1916,  1918,  1920,  1922,  1923,
    1926,  1927,  1930,  1931,  1934,  1940,  1947,  1955,  1962,  1968,
    1975,  1979,  1988,  1995,  2004,  2013,  2019,  2024,  2031,  2043,
    2055,  2074,  2093,  2106,  2119,  2132,  2143,  2148,  2153,  2158,
    2163,  2168,  2175,  2178,  2182,  2189,  2198,  2204,  2210,  2219,
    2222,  2224,  2226,  2228,  2231,  2237,  2245,  2256,  2258,  2262,
    2265,  2268,  2271,  2275,  2279,  2283,  2287,  2291,  2295,  2299,
    2303,  2307,  2311,  2315,  2319,  2323,  2327,  2331,  2335,  2339,
    2343,  2349,  2354,  2359,  2364,  2369,  2374,  2379,  2384,  2389,
    2394,  2399,  2404,  2411,  2416,  2421,  2426,  2431,  2436,  2441,
    2446,  2451,  2458,  2465,  2472,  2477,  2484,  2491,  2493,  2495,
    2497,  2499,  2501,  2503,  2505,  2507,  2509,  2511,  2513,  2514,
    2521,  2523,  2528,  2535,  2537,  2542,  2547,  2552,  2559,  2565,
    2573,  2582,  2593,  2598,  2603,  2610,  2615,  2619,  2622,  2628,
    2634,  2638,  2644,  2651,  2660,  2667,  2676,  2683,  2688,  2696,
    2703,  2710,  2717,  2722,  2729,  2734,  2735,  2738,  2739,  2742,
    2743,  2751,  2753,  2757,  2759,  2762,  2763,  2767,  2769,  2772,
    2775,  2779,  2783,  2795,  2805,  2813,  2821,  2823,  2827,  2829,
    2831,  2834,  2838,  2843,  2849,  2852,  2856,  2861,  2863,  2867,
    2869,  2872,  2876,  2880,  2886,  2891,  2896,  2899,  2904,  2907,
    2911,  2917,  2921,  2926,  2932,  2938,  2944,  2950,  2957,  2969,
    2981,  2991,  3002,  3008,  3010,  3012,  3014,  3018,  3024,  3032,
    3037,  3042,  3047,  3054,  3061,  3070,  3079,  3084,  3099,  3104,
    3109,  3111,  3113,  3117,  3121,  3123,  3127,  3137,  3145,  3147,
    3153,  3157,  3164,  3166,  3170,  3172,  3174,  3179,  3184,  3188,
    3194,  3201,  3210,  3217,  3222,  3228,  3230,  3235,  3237,  3239,
    3241,  3243,  3248,  3255,  3260,  3267,  3273,  3281,  3286,  3291,
    3296,  3305,  3310,  3315,  3320,  3325,  3334,  3343,  3350,  3355,
    3362,  3367,  3369,  3371,  3376,  3381,  3382,  3389,  3394,  3397,
    3402,  3407,  3409,  3411,  3415,  3417,  3419,  3423,  3427,  3431,
    3437,  3445,  3451,  3457,  3466,  3468,  3470
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int16 yyrhs[] =
{
     278,     0,    -1,   279,    -1,     1,     6,    -1,    -1,   279,
     280,    -1,   282,    -1,   283,    -1,   304,    -1,   137,   266,
     384,   267,     6,    -1,   323,    -1,   329,    -1,   329,     6,
      -1,   332,    -1,   332,     6,    -1,   333,    -1,   334,    -1,
     335,    -1,   335,     6,    -1,   339,    -1,   339,     6,    -1,
     350,    -1,   350,     6,    -1,   351,    -1,   358,    -1,   359,
      -1,   338,    -1,   337,    -1,   336,    -1,   361,    -1,   249,
      -1,   250,    -1,    47,   266,   384,   267,     6,    -1,    49,
     266,   384,   267,     6,    -1,    48,   266,   384,   267,     6,
      -1,    47,   266,   384,   267,   281,   384,     6,    -1,    47,
     266,   384,   276,   379,   267,     6,    -1,    49,   266,   384,
     276,   379,   267,     6,    -1,    48,   266,   384,   276,   379,
     267,     6,    -1,    47,   266,   384,   276,   379,   267,   281,
     384,     6,    -1,   394,   384,   270,   284,   271,     6,    -1,
     182,     4,   268,   362,   269,     6,    -1,   183,     4,   268,
     362,   269,     6,    -1,   184,     4,   268,   362,   276,   362,
     269,     6,    -1,    -1,   284,   287,    -1,   284,   291,    -1,
     284,   294,    -1,   284,   296,    -1,   284,   297,    -1,   284,
     338,    -1,   362,    -1,   285,   276,   362,    -1,   362,    -1,
     286,   276,   362,    -1,    -1,    -1,     4,   288,   266,   285,
     267,   289,   270,   286,   271,     6,    -1,   384,    -1,   290,
     276,   384,    -1,    -1,   189,   266,   362,   276,   362,   276,
     362,   267,   292,   270,   290,   271,     6,    -1,   384,    -1,
     293,   276,   384,    -1,    -1,   190,   266,   362,   276,   362,
     276,   362,   276,   362,   267,   295,   270,   293,   271,     6,
      -1,   191,   270,   374,   271,   270,   374,   271,     6,    -1,
     191,   270,   374,   271,   270,   374,   271,   270,   374,   271,
     270,   374,   271,     6,    -1,    -1,   192,   298,   270,   286,
     271,     6,    -1,     7,    -1,   242,    -1,   241,    -1,   240,
      -1,   239,    -1,   264,    -1,   263,    -1,   266,    -1,   268,
      -1,   267,    -1,   269,    -1,     4,    -1,    37,    -1,    38,
      -1,    26,    -1,   114,    -1,   115,    -1,    94,   268,   306,
     269,     6,    -1,    95,   268,   310,   269,     6,    -1,   367,
       6,    -1,   102,   301,   385,   276,   362,   302,     6,    -1,
     104,   301,   385,   276,   385,   302,     6,    -1,   394,   299,
     375,     6,    -1,   394,   300,     6,    -1,   394,   301,   302,
     299,   375,     6,    -1,   394,   301,   270,   379,   271,   302,
     299,   375,     6,    -1,   394,   268,   362,   269,   299,   362,
       6,    -1,   394,   268,   362,   269,   300,     6,    -1,   394,
     266,   362,   267,   299,   362,     6,    -1,   394,   266,   362,
     267,   300,     6,    -1,   394,     7,   385,     6,    -1,   394,
     301,   302,     7,    50,   301,   302,     6,    -1,   394,   301,
     302,     7,    50,   301,   389,   302,     6,    -1,   394,   301,
     302,   242,    50,   301,   389,   302,     6,    -1,   394,   272,
     303,     7,   385,     6,    -1,   394,   268,   362,   269,   272,
     303,     7,   385,     6,    -1,   394,   272,   303,   299,   362,
       6,    -1,   394,   268,   362,   269,   272,   303,   299,   362,
       6,    -1,   394,   272,   303,   300,     6,    -1,   394,   268,
     362,   269,   272,   303,   300,     6,    -1,   394,   272,   199,
     272,   303,     7,   381,     6,    -1,   394,   268,   362,   269,
     272,   199,   272,   303,     7,   381,     6,    -1,   394,   272,
     200,     7,   382,     6,    -1,   394,   268,   362,   269,   272,
     200,     7,   382,     6,    -1,   394,   210,     7,   375,     6,
      -1,   210,   268,   362,   269,     7,   303,     6,    -1,   210,
     268,   362,   269,   272,   303,     7,   362,     6,    -1,   210,
     268,   362,   269,   272,   303,     7,   385,     6,    -1,   210,
     268,   362,   269,   272,   303,     7,   376,     6,    -1,   210,
     268,   362,   269,   272,   303,     6,    -1,   150,   266,     4,
     267,   272,   303,     7,   375,     6,    -1,   150,   266,     4,
     267,   272,   303,     7,   385,     6,    -1,    -1,   276,    -1,
      -1,   306,   305,   394,    -1,   306,   305,   394,     7,   362,
      -1,    -1,   306,   305,   394,     7,   270,   375,   307,   312,
     271,    -1,    -1,   306,   305,   394,   301,   302,     7,   270,
     375,   308,   312,   271,    -1,   306,   305,   394,     7,   385,
      -1,    -1,   306,   305,   394,     7,   270,   385,   309,   316,
     271,    -1,    -1,   310,   305,   384,    -1,   362,     7,   385,
      -1,   311,   276,   362,     7,   385,    -1,   378,     7,   394,
     266,   267,    -1,    -1,   276,   314,    -1,    -1,   314,    -1,
     315,    -1,   314,   276,   315,    -1,     4,   375,    -1,    37,
     362,    -1,    38,   362,    -1,    26,   362,    -1,     4,    -1,
       4,   270,   311,   271,    -1,     4,   385,    -1,     4,   388,
      -1,    -1,   276,   317,    -1,   318,    -1,   317,   276,   318,
      -1,     4,   362,    -1,     4,   385,    -1,   214,   385,    -1,
       4,   390,    -1,     4,   388,    -1,   362,    -1,   385,    -1,
     385,   276,   362,    -1,    -1,   202,   109,   270,   362,   271,
      -1,   149,   105,   270,   379,   271,    -1,   149,   124,   270,
     379,   271,    -1,    -1,   142,   372,    -1,    -1,   149,   153,
      -1,   105,   266,   362,   267,     7,   372,     6,    -1,   108,
     266,   362,   267,     7,   375,     6,    -1,   112,   266,   362,
     267,     7,   375,     6,    -1,   146,   112,   266,   362,   267,
       7,   375,   149,   362,     6,    -1,   146,   194,   266,   362,
     267,     7,   375,   149,   362,     6,    -1,   106,   266,   362,
     267,     7,   375,   321,     6,    -1,   107,   266,   362,   267,
       7,   375,   321,     6,    -1,   194,   266,   362,   267,     7,
     375,     6,    -1,   195,   266,   362,   267,     7,   375,     6,
      -1,   196,   266,   362,   267,     7,   375,   198,   375,   197,
     362,     6,    -1,   123,   266,   362,   267,     7,   375,     6,
      -1,   108,     4,   266,   362,   267,     7,   375,     6,    -1,
     142,   111,   266,   362,   267,     7,   375,     6,    -1,   111,
     266,   362,   267,     7,   375,   320,     6,    -1,   143,   111,
     266,   362,   267,     7,   375,   320,     6,    -1,   194,   111,
     266,   362,   267,     7,   375,     6,    -1,   195,   111,   266,
     362,   267,     7,   375,     6,    -1,    13,    14,     6,    -1,
      14,   111,   362,     6,    -1,   129,   111,   266,   362,   267,
       7,     5,     5,     5,     6,    -1,   109,   266,   362,   267,
       7,   375,     6,    -1,   110,   266,   362,   267,     7,   375,
       6,    -1,   114,   266,   362,   267,     7,   375,     6,    -1,
     117,   266,   362,   267,     7,   375,     6,    -1,   121,   266,
     362,   267,     7,   375,     6,    -1,   122,   266,   362,   267,
       7,   375,     6,    -1,   115,   266,   362,   267,     7,   375,
       6,    -1,   116,   266,   362,   267,     7,   375,     6,    -1,
     139,   266,   362,   267,     7,   375,     6,    -1,   166,   266,
     362,   267,     7,   375,     6,    -1,   111,     4,   266,   362,
     267,     7,   375,   322,     6,    -1,   113,   266,   362,   267,
       7,   375,     6,    -1,   138,   266,   362,   267,     7,   375,
       6,    -1,   143,   138,   266,   362,   267,     7,   375,     6,
      -1,   146,   326,   266,   362,   267,     7,   375,     6,    -1,
     146,   326,   266,   362,   267,     7,   375,     4,   270,   374,
     271,     6,    -1,    -1,   145,   325,   324,   266,   319,   267,
     299,   375,     6,    -1,   105,    -1,   108,    -1,   111,    -1,
     113,    -1,   124,   270,   362,   271,    -1,   108,    -1,   111,
      -1,   113,    -1,   124,   270,   362,   271,    -1,   108,    -1,
     111,    -1,   124,   270,   362,   271,    -1,   105,    -1,   108,
      -1,   111,    -1,   124,   270,   362,   271,    -1,   155,   372,
     270,   330,   271,    -1,   154,   270,   372,   276,   372,   276,
     362,   271,   270,   330,   271,    -1,   156,   372,   270,   330,
     271,    -1,   157,   270,   372,   276,   362,   271,   270,   330,
     271,    -1,   157,   270,   372,   276,   372,   271,   270,   330,
     271,    -1,   159,   270,   379,   271,   270,   330,   271,    -1,
     160,   270,   379,   271,   270,   330,   271,    -1,     4,   270,
     330,   271,    -1,   174,   108,   270,   379,   271,   111,   270,
     362,   271,    -1,   169,   108,   270,   362,   271,   105,   270,
     379,   271,     6,    -1,   169,   108,   266,   362,   267,   270,
     379,   271,     6,    -1,   331,    -1,   329,    -1,    -1,   331,
     323,    -1,   331,   325,   270,   379,   271,     6,    -1,   331,
     145,   325,   270,   379,   271,     6,    -1,   331,   145,   325,
     270,   380,   271,     6,    -1,   331,   148,   325,   270,   379,
     271,     6,    -1,   331,   325,   270,     8,   271,     6,    -1,
     331,   145,   325,   270,     8,   271,     6,    -1,   170,   270,
     331,   271,    -1,   152,   170,   270,   331,   271,    -1,   170,
       4,   270,   331,   271,    -1,   170,   210,   268,   362,   269,
       6,    -1,   170,     4,   268,   362,   269,     6,    -1,   170,
     394,     6,    -1,   170,     4,     4,     6,    -1,   170,    97,
       6,    -1,   199,   381,   270,   331,   271,    -1,   152,   199,
     381,   270,   331,   271,    -1,   235,   362,   270,   331,   271,
      -1,   215,   270,     8,   271,    -1,   215,     5,     6,    -1,
     216,   270,     8,   271,    -1,   216,     5,     6,    -1,   215,
     270,   331,   271,    -1,   152,   215,   270,   331,   271,    -1,
     216,   270,   331,   271,    -1,   152,   216,   270,   331,   271,
      -1,   394,   385,     6,    -1,    81,   266,   391,   267,     6,
      -1,   394,   394,   268,   362,   269,   384,     6,    -1,   394,
     394,   394,   268,   362,   269,     6,    -1,   394,   362,     6,
      -1,   238,     6,    -1,   150,   266,     4,   267,   272,     4,
       6,    -1,   193,     4,     6,    -1,   208,     6,    -1,   208,
     362,     6,    -1,   209,     6,    -1,    75,     6,    -1,    76,
       6,    -1,    68,     6,    -1,    68,   270,   362,   276,   362,
     276,   362,   276,   362,   276,   362,   276,   362,   271,     6,
      -1,    69,     6,    -1,    70,     6,    -1,    86,   270,   362,
     276,   362,   271,     6,    -1,    86,     6,    -1,    88,   270,
     362,   276,   362,   276,   362,   271,     6,    -1,    88,   270,
     362,   276,   362,   276,   362,   276,   362,   271,     6,    -1,
      87,     6,    -1,    87,   270,   331,   271,    -1,    89,     6,
      -1,    90,     6,    -1,    91,     6,    -1,    92,     6,    -1,
     131,     6,    -1,   132,     6,    -1,   134,   270,   379,   271,
       6,    -1,   134,   270,   379,   271,   270,   330,   271,     6,
      -1,   213,   266,   270,   379,   271,   276,   385,   276,   385,
     267,     6,    -1,   201,   266,   362,     8,   362,   267,    -1,
     201,   266,   362,     8,   362,     8,   362,   267,    -1,   201,
       4,   202,   270,   362,     8,   362,   271,    -1,   201,     4,
     202,   270,   362,     8,   362,     8,   362,   271,    -1,   203,
      -1,   214,     4,    -1,   214,   385,    -1,   211,    -1,   212,
     394,     6,    -1,   212,   385,     6,    -1,   204,   266,   362,
     267,    -1,   205,   266,   362,   267,    -1,   206,    -1,   207,
      -1,    -1,   158,   372,   270,   331,   340,   346,   271,    -1,
      -1,   158,   270,   372,   276,   372,   276,   362,   271,   270,
     331,   341,   346,   271,    -1,    -1,   158,   270,   372,   276,
     372,   276,   372,   276,   362,   271,   270,   331,   342,   346,
     271,    -1,    -1,   158,   270,   331,   343,   345,   271,   344,
      -1,   158,   270,   331,   271,   149,   125,   270,   362,   271,
      -1,   158,   270,   331,   271,   149,   123,   270,   362,   271,
      -1,   138,   375,    -1,   143,   138,   375,    -1,   140,   270,
     379,   271,   270,   379,   271,   270,   379,   271,    -1,   141,
     270,   379,   271,   270,   379,   271,   270,   379,   271,   270,
     379,   271,    -1,    -1,   149,   123,   270,   362,   271,    -1,
     149,   125,   270,   362,   271,    -1,   347,    -1,   345,   347,
      -1,    -1,   345,    -1,   179,   270,   362,   271,     6,    -1,
     179,   270,   375,   276,   375,   271,     6,    -1,   177,   270,
     362,   271,     6,    -1,   180,     6,    -1,   167,     6,    -1,
     167,   362,     6,    -1,   354,     6,    -1,   354,   187,     6,
      -1,   181,   266,   362,   267,     7,   375,   149,   362,     6,
      -1,   149,     4,   268,   362,   269,     6,    -1,   161,    -1,
     162,    -1,   163,    -1,   164,    -1,   165,    -1,    -1,   170,
       6,    -1,   152,   170,     6,    -1,   170,   362,     6,    -1,
     152,   170,   362,     6,    -1,   348,   270,   331,   349,   271,
     270,   331,   349,   271,    -1,   120,   266,   384,   267,    -1,
      88,   270,   331,   271,   270,   362,   271,    -1,    88,   270,
     331,   271,   270,   362,   276,   362,   271,    -1,   120,   266,
     384,   276,   362,   267,    -1,   120,   266,   384,   276,   362,
     276,   362,   267,    -1,   120,   266,   384,   276,   362,   276,
     362,   276,   362,   267,    -1,   348,   266,   362,   267,     7,
     270,   331,   349,   271,   270,   331,   349,   271,     6,    -1,
      -1,   149,     4,   362,    -1,    -1,     4,    -1,   185,    -1,
     186,    -1,    -1,     7,   375,    -1,    -1,     7,   362,    -1,
      -1,   159,   375,    -1,   177,   377,     7,   362,     6,    -1,
     127,   128,   377,     7,   362,     6,    -1,   144,   108,   377,
       7,   362,   352,     6,    -1,   144,   111,   377,   355,   353,
       6,    -1,   144,   113,   377,   355,     6,    -1,   144,   270,
     331,   271,   355,     6,    -1,   188,   377,     6,    -1,   103,
     325,   266,   362,   276,   362,   267,     6,    -1,   223,   325,
     266,   362,   267,     6,    -1,   175,   111,   270,   379,   271,
       7,   362,     6,    -1,   178,   111,   270,   379,   271,     7,
     362,     6,    -1,   167,   111,   377,   356,     6,    -1,   167,
     113,   377,     6,    -1,   168,   111,   377,     7,   362,     6,
      -1,   147,   108,   270,   379,   271,     7,   270,   379,   271,
     357,     6,    -1,   147,   111,   270,   379,   271,     7,   270,
     379,   271,   357,     6,    -1,   147,   108,   270,   379,   271,
       7,   270,   379,   271,   154,   270,   372,   276,   372,   276,
     362,   271,     6,    -1,   147,   111,   270,   379,   271,     7,
     270,   379,   271,   154,   270,   372,   276,   372,   276,   362,
     271,     6,    -1,   147,   108,   270,   379,   271,     7,   270,
     379,   271,   155,   372,     6,    -1,   147,   111,   270,   379,
     271,     7,   270,   379,   271,   155,   372,     6,    -1,   147,
     111,   362,   270,   379,   271,     7,   362,   270,   379,   271,
       6,    -1,   325,   270,   379,   271,   202,   325,   270,   362,
     271,     6,    -1,   176,   327,   377,     6,    -1,   135,   328,
     377,     6,    -1,   136,   113,   375,     6,    -1,   151,   108,
     375,     6,    -1,   146,   326,   375,     6,    -1,   146,   326,
     375,   175,   362,     6,    -1,   171,     6,    -1,   171,     4,
       6,    -1,   171,   105,   270,   379,   271,     6,    -1,   172,
     270,   331,   271,   270,   362,   271,     6,    -1,   172,   270,
     331,   271,     6,    -1,   173,   270,   331,   271,     6,    -1,
     173,   270,   331,   271,   270,   362,   271,     6,    -1,   172,
       6,    -1,   224,    -1,   225,    -1,   226,    -1,   360,     6,
      -1,   360,   270,   375,   271,     6,    -1,   360,   270,   375,
     276,   375,   271,     6,    -1,   360,   266,   375,   267,   270,
     375,   276,   375,   271,     6,    -1,   363,    -1,   266,   362,
     267,    -1,   255,   362,    -1,   254,   362,    -1,   261,   362,
      -1,   362,   255,   362,    -1,   362,   254,   362,    -1,   362,
     256,   362,    -1,   362,   257,   362,    -1,   362,   259,   362,
      -1,   362,   260,   362,    -1,   362,   258,   362,    -1,   362,
     265,   362,    -1,   362,   248,   362,    -1,   362,   249,   362,
      -1,   362,   253,   362,    -1,   362,   252,   362,    -1,   362,
     247,   362,    -1,   362,   246,   362,    -1,   362,   245,   362,
      -1,   362,   244,   362,    -1,   362,   250,   362,    -1,   362,
     251,   362,    -1,   362,   243,   362,     8,   362,    -1,    26,
     301,   362,   302,    -1,    16,   301,   362,   302,    -1,    17,
     301,   362,   302,    -1,    18,   301,   362,   302,    -1,    19,
     301,   362,   302,    -1,    20,   301,   362,   302,    -1,    21,
     301,   362,   302,    -1,    22,   301,   362,   302,    -1,    23,
     301,   362,   302,    -1,    24,   301,   362,   302,    -1,    27,
     301,   362,   302,    -1,    28,   301,   362,   276,   362,   302,
      -1,    29,   301,   362,   302,    -1,    30,   301,   362,   302,
      -1,    31,   301,   362,   302,    -1,    32,   301,   362,   302,
      -1,    33,   301,   362,   302,    -1,    34,   301,   362,   302,
      -1,    35,   301,   362,   302,    -1,    36,   301,   362,   302,
      -1,    39,   301,   362,   276,   362,   302,    -1,    40,   301,
     362,   276,   362,   302,    -1,    41,   301,   362,   276,   362,
     302,    -1,    25,   301,   362,   302,    -1,    38,   301,   362,
     276,   362,   302,    -1,    37,   301,   362,   276,   362,   302,
      -1,     3,    -1,    10,    -1,    15,    -1,    11,    -1,    12,
      -1,   231,    -1,   232,    -1,   233,    -1,    83,    -1,    84,
      -1,    85,    -1,    -1,    96,   301,   362,   364,   312,   302,
      -1,   367,    -1,   221,   301,   384,   302,    -1,   221,   301,
     384,   276,   362,   302,    -1,   369,    -1,   394,   268,   362,
     269,    -1,   394,   266,   362,   267,    -1,   227,   266,   369,
     267,    -1,   227,   266,   369,   272,   303,   267,    -1,   229,
     266,   369,   365,   267,    -1,   229,   266,   369,   272,   303,
     365,   267,    -1,   229,   266,   369,   301,   362,   302,   365,
     267,    -1,   229,   266,   369,   272,   303,   301,   362,   302,
     365,   267,    -1,   228,   266,   385,   267,    -1,   273,   394,
     301,   302,    -1,   273,   369,   272,   303,   301,   302,    -1,
      99,   301,   394,   302,    -1,    99,   301,   302,    -1,   394,
     300,    -1,   394,   268,   362,   269,   300,    -1,   394,   266,
     362,   267,   300,    -1,   394,   272,   303,    -1,   394,     9,
     394,   272,   303,    -1,   394,   272,   303,   266,   362,   267,
      -1,   394,     9,   394,   272,   303,   266,   362,   267,    -1,
     394,   272,   303,   268,   362,   269,    -1,   394,     9,   394,
     272,   303,   268,   362,   269,    -1,   394,   268,   362,   269,
     272,   303,    -1,   394,   272,   303,   300,    -1,   394,   268,
     362,   269,   272,   303,   300,    -1,   217,   266,   384,   276,
     362,   267,    -1,    60,   266,   375,   276,   375,   267,    -1,
      61,   301,   384,   276,   384,   302,    -1,    59,   301,   384,
     302,    -1,    62,   301,   384,   276,   384,   302,    -1,    67,
     266,   391,   267,    -1,    -1,   276,   362,    -1,    -1,   276,
     384,    -1,    -1,    97,   369,   371,   368,   268,   313,   269,
      -1,   394,    -1,   394,     9,   394,    -1,   100,    -1,   100,
     362,    -1,    -1,   266,   370,   267,    -1,   373,    -1,   255,
     372,    -1,   254,   372,    -1,   372,   255,   372,    -1,   372,
     254,   372,    -1,   270,   362,   276,   362,   276,   362,   276,
     362,   276,   362,   271,    -1,   270,   362,   276,   362,   276,
     362,   276,   362,   271,    -1,   270,   362,   276,   362,   276,
     362,   271,    -1,   266,   362,   276,   362,   276,   362,   267,
      -1,   375,    -1,   374,   276,   375,    -1,   362,    -1,   378,
      -1,   270,   271,    -1,   270,   379,   271,    -1,   255,   270,
     379,   271,    -1,   362,   256,   270,   379,   271,    -1,   270,
     271,    -1,   270,   379,   271,    -1,   255,   270,   379,   271,
      -1,   375,    -1,   270,     8,   271,    -1,     5,    -1,   255,
     378,    -1,   362,   256,   378,    -1,   362,     8,   362,    -1,
     362,     8,   362,     8,   362,    -1,   105,   270,   362,   271,
      -1,   105,   270,     8,   271,    -1,   105,     5,    -1,   326,
     270,     8,   271,    -1,   326,     5,    -1,   145,   325,   377,
      -1,   145,   325,   270,   380,   271,    -1,   148,   325,   375,
      -1,   325,   202,    68,   375,    -1,    68,   325,   270,   379,
     271,    -1,    77,   326,   270,   362,   271,    -1,    78,   326,
     270,   362,   271,    -1,    79,   326,   270,   362,   271,    -1,
     129,    68,   327,   270,   362,   271,    -1,   125,   111,   270,
     362,   271,   129,   270,   362,   276,   362,   271,    -1,   126,
     111,   270,   362,   271,   129,   270,   362,   276,   362,   271,
      -1,   126,   108,   270,   362,   271,   129,   270,   362,   271,
      -1,   129,   105,   270,   362,   271,   202,   111,   270,   362,
     271,    -1,   199,   326,   270,   362,   271,    -1,   329,    -1,
     339,    -1,   350,    -1,   394,   301,   302,    -1,   394,   272,
     303,   301,   302,    -1,   394,     9,   394,   272,   303,   301,
     302,    -1,    42,   268,   394,   269,    -1,    42,   268,   378,
     269,    -1,    42,   266,   378,   267,    -1,    42,   301,   270,
     379,   271,   302,    -1,   394,   301,   270,   379,   271,   302,
      -1,    43,   301,   362,   276,   362,   276,   362,   302,    -1,
      44,   301,   362,   276,   362,   276,   362,   302,    -1,    45,
     301,   384,   302,    -1,    46,   301,   362,   276,   362,   276,
     362,   276,   362,   276,   362,   276,   362,   302,    -1,   222,
     301,   378,   302,    -1,    33,   301,   378,   302,    -1,   362,
      -1,   378,    -1,   379,   276,   362,    -1,   379,   276,   378,
      -1,   385,    -1,   380,   276,   385,    -1,   270,   362,   276,
     362,   276,   362,   276,   362,   271,    -1,   270,   362,   276,
     362,   276,   362,   271,    -1,   394,    -1,     4,   272,   199,
     272,     4,    -1,   270,   383,   271,    -1,   394,   268,   362,
     269,   272,   200,    -1,   381,    -1,   383,   276,   381,    -1,
     385,    -1,   394,    -1,   394,   268,   362,   269,    -1,   394,
     266,   362,   267,    -1,   394,   272,   303,    -1,   394,     9,
     394,   272,   303,    -1,   394,   272,   303,   266,   362,   267,
      -1,   394,     9,   394,   272,   303,   266,   362,   267,    -1,
     394,   268,   362,   269,   272,     4,    -1,   325,   270,   362,
     271,    -1,   145,   325,   270,   362,   271,    -1,     5,    -1,
     236,   268,   394,   269,    -1,    71,    -1,   234,    -1,    80,
      -1,    82,    -1,   219,   266,   384,   267,    -1,   218,   266,
     384,   276,   384,   267,    -1,   220,   301,   384,   302,    -1,
     220,   301,   384,   276,   384,   302,    -1,   230,   266,   369,
     366,   267,    -1,   230,   266,   369,   272,   303,   366,   267,
      -1,    52,   301,   391,   302,    -1,    53,   266,   384,   267,
      -1,    54,   266,   384,   267,    -1,    55,   266,   384,   276,
     384,   276,   384,   267,    -1,    50,   301,   391,   302,    -1,
      64,   301,   384,   302,    -1,    65,   301,   384,   302,    -1,
      66,   301,   384,   302,    -1,    63,   301,   362,   276,   384,
     276,   384,   302,    -1,    58,   301,   384,   276,   362,   276,
     362,   302,    -1,    58,   301,   384,   276,   362,   302,    -1,
      51,   301,   384,   302,    -1,    51,   301,   384,   276,   379,
     302,    -1,    72,   301,   384,   302,    -1,    73,    -1,    74,
      -1,    57,   301,   384,   302,    -1,    56,   301,   384,   302,
      -1,    -1,   101,   301,   385,   386,   316,   302,    -1,    98,
     301,   387,   302,    -1,   273,   362,    -1,   394,     9,   273,
     362,    -1,    50,   301,   390,   302,    -1,   391,    -1,   390,
      -1,   270,   391,   271,    -1,   384,    -1,   392,    -1,   391,
     276,   384,    -1,   391,   276,   392,    -1,   394,   266,   267,
      -1,   394,   272,   303,   266,   267,    -1,   394,     9,   394,
     272,   303,   266,   267,    -1,     4,   274,   270,   362,   271,
      -1,   393,   274,   270,   362,   271,    -1,   237,   268,   384,
     269,   274,   270,   362,   271,    -1,     4,    -1,   393,    -1,
     237,   268,   384,   269,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   353,   353,   354,   359,   361,   365,   366,   367,   368,
     399,   403,   404,   405,   406,   407,   408,   410,   411,   412,
     413,   414,   415,   416,   417,   418,   419,   420,   421,   422,
     426,   430,   437,   442,   447,   452,   466,   479,   492,   505,
     533,   547,   560,   573,   592,   597,   598,   599,   600,   601,
     602,   606,   608,   613,   615,   621,   640,   620,   653,   658,
     667,   666,   679,   684,   693,   692,   705,   722,   745,   744,
     762,   763,   764,   765,   766,   770,   771,   777,   777,   779,
     779,   784,   785,   786,   787,   788,   789,   795,   796,   797,
     798,   803,   809,   870,   885,   913,   922,   927,   935,   940,
     948,   957,   962,   974,   991,   997,  1006,  1024,  1042,  1051,
    1063,  1068,  1076,  1096,  1119,  1139,  1147,  1164,  1182,  1220,
    1241,  1263,  1277,  1277,  1279,  1281,  1290,  1300,  1299,  1320,
    1319,  1337,  1347,  1346,  1360,  1362,  1370,  1376,  1381,  1408,
    1410,  1413,  1415,  1419,  1420,  1424,  1436,  1440,  1444,  1448,
    1461,  1475,  1483,  1496,  1498,  1502,  1503,  1508,  1516,  1525,
    1533,  1547,  1565,  1569,  1580,  1589,  1592,  1600,  1604,  1616,
    1619,  1626,  1629,  1635,  1658,  1674,  1690,  1707,  1724,  1761,
    1805,  1821,  1837,  1869,  1885,  1906,  1922,  1972,  1986,  2007,
    2028,  2034,  2040,  2047,  2087,  2102,  2133,  2166,  2198,  2232,
    2266,  2300,  2324,  2350,  2370,  2386,  2404,  2422,  2434,  2448,
    2447,  2477,  2479,  2481,  2483,  2485,  2493,  2495,  2497,  2499,
    2507,  2509,  2511,  2519,  2521,  2523,  2525,  2535,  2557,  2580,
    2603,  2626,  2649,  2676,  2702,  2747,  2768,  2789,  2815,  2816,
    2821,  2824,  2828,  2845,  2865,  2885,  2905,  2924,  2951,  2983,
    3015,  3027,  3033,  3048,  3079,  3091,  3100,  3107,  3119,  3139,
    3143,  3148,  3152,  3157,  3164,  3171,  3178,  3190,  3251,  3269,
    3294,  3309,  3348,  3352,  3364,  3396,  3400,  3404,  3409,  3417,
    3422,  3428,  3433,  3439,  3447,  3458,  3466,  3470,  3474,  3478,
    3485,  3489,  3493,  3497,  3501,  3509,  3514,  3534,  3560,  3576,
    3593,  3610,  3632,  3654,  3689,  3697,  3705,  3711,  3718,  3725,
    3745,  3771,  3783,  3795,  3794,  3815,  3814,  3837,  3836,  3857,
    3856,  3913,  3929,  3945,  3962,  3979,  4015,  4044,  4048,  4052,
    4059,  4062,  4068,  4071,  4078,  4086,  4105,  4112,  4116,  4120,
    4124,  4128,  4132,  4141,  4159,  4160,  4161,  4162,  4163,  4167,
    4168,  4169,  4170,  4171,  4174,  4216,  4243,  4249,  4255,  4261,
    4267,  4276,  4316,  4319,  4332,  4335,  4343,  4344,  4348,  4351,
    4357,  4360,  4367,  4370,  4377,  4400,  4419,  4463,  4508,  4548,
    4568,  4573,  4580,  4591,  4606,  4621,  4649,  4673,  4697,  4729,
    4757,  4783,  4809,  4835,  4861,  4883,  4895,  4941,  4991,  5002,
    5014,  5020,  5032,  5039,  5054,  5063,  5085,  5118,  5123,  5128,
    5158,  5159,  5160,  5164,  5170,  5182,  5200,  5228,  5229,  5230,
    5231,  5232,  5233,  5234,  5235,  5236,  5243,  5244,  5245,  5246,
    5247,  5248,  5249,  5250,  5251,  5252,  5253,  5254,  5255,  5256,
    5257,  5258,  5259,  5260,  5261,  5262,  5263,  5264,  5265,  5266,
    5267,  5268,  5269,  5270,  5271,  5272,  5273,  5274,  5275,  5276,
    5277,  5278,  5279,  5280,  5281,  5282,  5283,  5292,  5293,  5294,
    5295,  5296,  5297,  5298,  5299,  5300,  5301,  5302,  5307,  5306,
    5314,  5318,  5323,  5328,  5332,  5336,  5340,  5344,  5348,  5352,
    5356,  5360,  5364,  5370,  5385,  5389,  5395,  5400,  5419,  5439,
    5460,  5464,  5468,  5472,  5476,  5480,  5484,  5489,  5499,  5509,
    5514,  5525,  5534,  5539,  5544,  5572,  5573,  5579,  5580,  5586,
    5585,  5608,  5610,  5615,  5617,  5623,  5624,  5629,  5633,  5637,
    5641,  5645,  5652,  5656,  5660,  5664,  5671,  5676,  5683,  5688,
    5692,  5696,  5700,  5708,  5719,  5723,  5727,  5738,  5742,  5746,
    5760,  5768,  5776,  5783,  5793,  5816,  5821,  5827,  5832,  5838,
    5849,  5855,  5861,  5875,  5881,  5893,  5907,  5920,  5946,  5965,
    5981,  5996,  6012,  6029,  6039,  6049,  6059,  6071,  6075,  6080,
    6092,  6096,  6100,  6104,  6122,  6130,  6138,  6167,  6177,  6193,
    6204,  6209,  6213,  6217,  6229,  6234,  6241,  6245,  6257,  6274,
    6284,  6288,  6303,  6308,  6315,  6319,  6324,  6338,  6352,  6356,
    6360,  6364,  6368,  6376,  6382,  6391,  6395,  6399,  6407,  6413,
    6419,  6423,  6430,  6438,  6445,  6454,  6458,  6462,  6477,  6491,
    6505,  6517,  6533,  6542,  6551,  6561,  6572,  6580,  6588,  6592,
    6610,  6617,  6623,  6629,  6636,  6644,  6643,  6653,  6677,  6679,
    6685,  6690,  6692,  6697,  6702,  6707,  6709,  6713,  6725,  6739,
    6743,  6750,  6758,  6766,  6777,  6779,  6782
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
  "tRecognizeShapes", "tIntersect", "tMeshAlgorithm", "tReverseMesh",
  "tMeshSize", "tMeshSizeFromBoundary", "tLayers", "tScaleLast", "tHole",
  "tAlias", "tAliasWithOptions", "tCopyOptions", "tQuadTriAddVerts",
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
     495,   496,   497,    63,   498,   499,   500,   501,    60,    62,
     502,   503,   504,   505,    43,    45,    42,    47,    37,   124,
      38,    33,   506,   507,   508,    94,    40,    41,    91,    93,
     123,   125,    46,    35,   126,   509,    44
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
     338,   338,   338,   340,   339,   341,   339,   342,   339,   343,
     339,   339,   339,   339,   339,   339,   339,   344,   344,   344,
     345,   345,   346,   346,   347,   347,   347,   347,   347,   347,
     347,   347,   347,   347,   348,   348,   348,   348,   348,   349,
     349,   349,   349,   349,   350,   350,   350,   350,   350,   350,
     350,   351,   352,   352,   353,   353,   354,   354,   355,   355,
     356,   356,   357,   357,   358,   358,   358,   358,   358,   358,
     358,   358,   358,   358,   358,   358,   358,   358,   358,   358,
     358,   358,   358,   358,   358,   358,   358,   358,   358,   358,
     358,   358,   359,   359,   359,   359,   359,   359,   359,   359,
     360,   360,   360,   361,   361,   361,   361,   362,   362,   362,
     362,   362,   362,   362,   362,   362,   362,   362,   362,   362,
     362,   362,   362,   362,   362,   362,   362,   362,   362,   362,
     362,   362,   362,   362,   362,   362,   362,   362,   362,   362,
     362,   362,   362,   362,   362,   362,   362,   362,   362,   362,
     362,   362,   362,   362,   362,   362,   362,   363,   363,   363,
     363,   363,   363,   363,   363,   363,   363,   363,   364,   363,
     363,   363,   363,   363,   363,   363,   363,   363,   363,   363,
     363,   363,   363,   363,   363,   363,   363,   363,   363,   363,
     363,   363,   363,   363,   363,   363,   363,   363,   363,   363,
     363,   363,   363,   363,   363,   365,   365,   366,   366,   368,
     367,   369,   369,   370,   370,   371,   371,   372,   372,   372,
     372,   372,   373,   373,   373,   373,   374,   374,   375,   375,
     375,   375,   375,   375,   376,   376,   376,   377,   377,   377,
     378,   378,   378,   378,   378,   378,   378,   378,   378,   378,
     378,   378,   378,   378,   378,   378,   378,   378,   378,   378,
     378,   378,   378,   378,   378,   378,   378,   378,   378,   378,
     378,   378,   378,   378,   378,   378,   378,   378,   378,   378,
     379,   379,   379,   379,   380,   380,   381,   381,   381,   381,
     382,   382,   383,   383,   384,   384,   384,   384,   384,   384,
     384,   384,   384,   384,   384,   385,   385,   385,   385,   385,
     385,   385,   385,   385,   385,   385,   385,   385,   385,   385,
     385,   385,   385,   385,   385,   385,   385,   385,   385,   385,
     385,   385,   385,   385,   385,   386,   385,   385,   387,   387,
     388,   389,   389,   390,   391,   391,   391,   391,   392,   392,
     392,   393,   393,   393,   394,   394,   394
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
       4,     1,     1,     0,     7,     0,    13,     0,    15,     0,
       7,     9,     9,     2,     3,    10,    13,     0,     5,     5,
       1,     2,     0,     1,     5,     7,     5,     2,     2,     3,
       2,     3,     9,     6,     1,     1,     1,     1,     1,     0,
       2,     3,     3,     4,     9,     4,     7,     9,     6,     8,
      10,    14,     0,     3,     0,     1,     1,     1,     0,     2,
       0,     2,     0,     2,     5,     6,     7,     6,     5,     6,
       3,     8,     6,     8,     8,     5,     4,     6,    11,    11,
      18,    18,    12,    12,    12,    10,     4,     4,     4,     4,
       4,     6,     2,     3,     6,     8,     5,     5,     8,     2,
       1,     1,     1,     2,     5,     7,    10,     1,     3,     2,
       2,     2,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       5,     4,     4,     4,     4,     4,     4,     4,     4,     4,
       4,     4,     6,     4,     4,     4,     4,     4,     4,     4,
       4,     6,     6,     6,     4,     6,     6,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     0,     6,
       1,     4,     6,     1,     4,     4,     4,     6,     5,     7,
       8,    10,     4,     4,     6,     4,     3,     2,     5,     5,
       3,     5,     6,     8,     6,     8,     6,     4,     7,     6,
       6,     6,     4,     6,     4,     0,     2,     0,     2,     0,
       7,     1,     3,     1,     2,     0,     3,     1,     2,     2,
       3,     3,    11,     9,     7,     7,     1,     3,     1,     1,
       2,     3,     4,     5,     2,     3,     4,     1,     3,     1,
       2,     3,     3,     5,     4,     4,     2,     4,     2,     3,
       5,     3,     4,     5,     5,     5,     5,     6,    11,    11,
       9,    10,     5,     1,     1,     1,     3,     5,     7,     4,
       4,     4,     6,     6,     8,     8,     4,    14,     4,     4,
       1,     1,     3,     3,     1,     3,     9,     7,     1,     5,
       3,     6,     1,     3,     1,     1,     4,     4,     3,     5,
       6,     8,     6,     4,     5,     1,     4,     1,     1,     1,
       1,     4,     6,     4,     6,     5,     7,     4,     4,     4,
       8,     4,     4,     4,     4,     8,     8,     6,     4,     6,
       4,     1,     1,     4,     4,     0,     6,     4,     2,     4,
       4,     1,     1,     3,     1,     1,     3,     3,     3,     5,
       7,     5,     5,     8,     1,     1,     4
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       0,     0,     0,     2,     3,     1,   664,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   211,     0,     0,   212,     0,     0,   213,     0,   214,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   344,   345,   346,
     347,   348,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   303,     0,     0,   311,   312,
       0,     0,     0,   306,     0,     0,     0,     0,     0,     0,
     410,   411,   412,     0,     0,     0,     5,     6,     7,     8,
      10,     0,    11,    13,    15,    16,    17,    28,    27,    26,
      19,     0,    21,    23,    24,    25,     0,    29,     0,   665,
       0,   240,     0,     0,     0,     0,     0,     0,   280,     0,
     282,   283,   278,   279,     0,   285,     0,   288,   240,   240,
     290,   291,   292,   293,   124,   134,   664,   525,   521,    77,
      78,     0,   211,   212,   213,   214,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     294,   295,     0,   223,   224,   225,     0,     0,     0,     0,
     467,   468,   470,   471,   469,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   475,   476,   477,     0,     0,
       0,   211,   216,   217,   218,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     472,   473,   474,     0,     0,     0,     0,     0,     0,     0,
       0,   573,   574,     0,   575,   538,   417,   480,   483,   323,
     539,   521,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   240,   209,   216,   217,     0,   218,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   527,     0,     0,   240,     0,     0,
       0,     0,     0,     0,     0,     0,   664,     0,     0,   240,
       0,     0,   402,     0,   409,   240,   240,     0,     0,   220,
     221,     0,     0,   549,     0,     0,   547,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   664,
       0,     0,   598,     0,     0,     0,     0,   275,     0,     0,
       0,   521,   277,     0,   615,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   617,     0,
     641,   642,   619,   620,     0,     0,     0,     0,     0,     0,
     618,     0,     0,     0,     0,   304,   305,     0,   240,     0,
     240,     0,     0,     0,   272,     0,    12,    14,    18,    20,
       0,   240,    22,   413,     0,     0,    89,     0,    70,     0,
       0,    74,    73,    72,    71,    76,    75,    77,    78,     0,
       0,     0,     0,     0,     0,     0,   604,   521,     0,   239,
       0,   238,     0,   190,     0,     0,   604,   605,     0,     0,
       0,   654,     0,   655,   605,     0,     0,     0,     0,   122,
     122,     0,   519,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     590,   591,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    77,    78,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   240,
       0,     0,   556,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     420,     0,   419,   550,   421,     0,   540,     0,     0,   521,
       0,   558,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    77,    78,     0,   497,     0,     0,
       0,     0,     0,     0,     0,   324,     0,   368,   368,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   240,     0,   240,   240,     0,   529,   528,     0,     0,
       0,     0,   240,   240,     0,     0,     0,     0,   319,     0,
     240,     0,     0,     0,   370,     0,     0,     0,     0,     0,
       0,   240,   255,     0,     0,   253,   403,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   380,   274,     0,     0,     0,     0,     0,     0,     0,
     240,     0,     0,     0,     0,     0,   419,   276,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   308,   307,     0,   260,     0,
       0,   262,     0,     0,     0,   240,     0,     0,     0,   349,
       0,     0,     0,     0,     0,     0,     0,     0,    81,    84,
      82,    83,    85,    86,     0,     0,     0,     0,    93,    79,
      80,     0,     0,     0,   271,    44,   267,     0,     0,     0,
       0,     0,   234,     0,     0,     0,     0,     0,   241,     0,
       0,   191,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   289,
       0,     0,     0,   123,     0,     0,     0,   523,     0,     0,
     522,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   355,
       0,     0,     0,     0,   215,     0,     0,     0,     0,     0,
       0,   397,   398,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   521,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   478,
     496,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   559,   561,     0,     0,     0,     0,     0,     0,   515,
       0,   418,   541,     0,     0,     0,     0,   552,     0,   437,
     436,   435,   434,   430,   431,   438,   439,   433,   432,   423,
     422,     0,   424,   551,   425,   428,   426,   427,   429,   522,
       0,     0,   500,     0,   576,     0,     0,     0,     0,     0,
       0,     0,     0,   364,     0,   368,     0,     0,     0,     0,
       0,   400,     0,     0,     0,     0,     0,   399,     0,   240,
       0,     0,     0,     0,     0,   531,   530,     0,     0,     0,
       0,     0,     0,     0,   313,     0,     0,     0,     0,     0,
     386,     0,     0,     0,   254,     0,     0,     0,   248,     0,
       0,     0,     0,     0,     0,   396,   418,   548,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   309,   310,     0,   424,   522,   500,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   645,     0,     0,
       0,   517,     0,     0,   259,   263,   261,   265,     0,     0,
     666,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     100,     0,     0,   418,     0,     0,     0,    70,     0,     0,
      92,     0,    70,    71,     0,     0,     0,   522,     0,     0,
     500,     0,     0,     0,   209,     0,     0,     0,   661,    32,
      30,    31,     0,     0,     0,     0,     0,   608,    34,     0,
      33,     0,     0,   268,   656,   657,     0,   658,   608,     0,
       0,     0,    87,   125,    88,   135,   524,   526,   141,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   296,   240,   592,   593,   226,     9,   442,
     443,   444,   445,   446,   447,   448,   449,   450,   464,   441,
     451,     0,   453,   454,   455,   456,   457,   589,   458,   459,
     460,     0,     0,     0,     0,     0,   581,   580,   579,     0,
       0,     0,   586,     0,   512,     0,     0,     0,   514,     0,
       0,     0,     0,   139,   495,   555,   554,   219,     0,     0,
       0,     0,     0,     0,   594,     0,     0,     0,   481,   588,
     486,     0,   492,     0,     0,     0,     0,   542,     0,     0,
     493,   562,   557,     0,     0,     0,     0,   485,   484,    77,
      78,   507,     0,     0,     0,     0,     0,     0,     0,   418,
     362,   369,   365,     0,   378,     0,     0,   162,   163,     0,
     219,     0,   418,     0,     0,     0,     0,     0,   249,     0,
     264,   266,     0,     0,     0,   227,   229,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   366,   367,     0,   330,
       0,     0,   332,   240,   240,     0,   371,   385,     0,     0,
       0,     0,   250,     0,     0,   406,     0,   407,     0,     0,
       0,   222,   374,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   256,     0,     0,     0,     0,     0,
       0,     0,   631,     0,   638,   627,   628,   629,     0,   644,
     643,     0,     0,   632,   633,   634,   640,   648,   647,     0,
     153,     0,   621,     0,   623,     0,     0,     0,   616,     0,
       0,   258,     0,     0,     0,     0,   350,     0,     0,     0,
     414,     0,   662,     0,   114,    70,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   108,     0,     0,
       0,     0,   613,    55,     0,     0,     0,    68,     0,    45,
      46,    47,    48,    49,    50,     0,   485,   484,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     607,   606,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   149,     0,     0,     0,     0,   142,   143,
       0,     0,     0,     0,   169,   169,     0,     0,     0,     0,
       0,   165,     0,     0,     0,     0,     0,     0,   358,     0,
       0,     0,     0,   375,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   563,
     564,   565,   566,     0,     0,     0,     0,     0,     0,     0,
     560,     0,   572,     0,     0,     0,   515,   516,     0,   488,
       0,     0,   553,   440,   543,   501,   499,     0,   498,     0,
       0,   577,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   377,   379,     0,     0,     0,     0,     0,   401,     0,
       0,     0,    81,     0,   257,     0,     0,     0,     0,     0,
       0,     0,     0,   338,     0,     0,     0,   337,     0,   327,
     331,   340,     0,     0,   333,     0,     0,     0,     0,   387,
       0,     0,   252,   251,   404,     0,     0,     0,     0,     0,
      41,    42,     0,     0,     0,     0,     0,     0,   599,     0,
       0,     0,   299,   501,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   517,   518,   625,     0,   382,
       0,     0,   240,   351,     0,   352,   240,     0,     0,   614,
       0,    99,     0,     0,     0,     0,    97,     0,   602,     0,
     112,     0,   104,   106,     0,     0,     0,    94,     0,     0,
       0,     0,     0,    40,   501,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    35,    36,
       0,   609,     0,     0,    38,    37,     0,   609,   659,   284,
     356,     0,     0,     0,   126,   131,     0,     0,     0,   145,
     151,   152,   148,   146,   147,   520,     0,    90,     0,    91,
     173,     0,     0,     0,     0,   174,   193,   194,   171,     0,
       0,     0,   175,   204,   195,   199,   200,   196,     0,   197,
     198,   183,     0,     0,   452,   466,   465,   461,   462,   463,
     582,     0,     0,     0,   510,   511,   513,   140,   479,     0,
       0,     0,   567,     0,   595,   509,   482,   487,     0,     0,
     515,   205,   494,    77,    78,     0,   506,   502,   504,   583,
     201,     0,     0,     0,   165,     0,     0,   376,     0,   164,
       0,     0,     0,     0,     0,     0,   273,     0,     0,     0,
       0,   240,   240,     0,     0,     0,   339,     0,   538,     0,
       0,     0,   320,   341,     0,     0,   314,   232,   233,   202,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   180,
       0,   181,     0,     0,     0,     0,     0,     0,   115,   119,
       0,   639,     0,     0,   637,     0,   649,     0,     0,   154,
     155,   646,   622,   624,     0,     0,     0,     0,   349,   353,
     349,     0,   415,    98,     0,     0,    70,     0,     0,    96,
       0,   600,     0,     0,     0,     0,     0,     0,   652,   651,
       0,     0,     0,     0,     0,   536,     0,     0,    81,   269,
     502,   270,     0,     0,     0,     0,     0,     0,   246,   242,
       0,     0,   612,   610,     0,     0,     0,     0,     0,   127,
     132,     0,     0,     0,   590,   591,   144,   381,   170,   178,
     179,   184,     0,     0,     0,     0,     0,   186,   359,     0,
       0,   297,     0,     0,     0,     0,     0,     0,     0,     0,
     489,     0,     0,     0,   578,   508,     0,     0,   185,     0,
     206,   363,     0,     0,     0,     0,   207,     0,     0,     0,
       0,     0,     0,   535,   534,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   405,   408,     0,   383,   384,    43,   188,   189,     0,
     597,     0,     0,   301,   300,     0,     0,     0,     0,     0,
       0,     0,     0,   157,   158,   161,   160,   159,     0,   626,
       0,   663,     0,     0,     0,     0,     0,     0,     0,     0,
     109,   110,   603,     0,     0,     0,   101,     0,     0,     0,
      51,     0,     0,     0,     0,     0,    53,     0,   247,   243,
     244,   245,    39,     0,     0,   660,   357,   286,     0,   139,
     153,     0,     0,   150,     0,     0,     0,   172,   203,     0,
       0,     0,     0,     0,   584,   585,     0,     0,     0,     0,
       0,   515,   490,   503,   505,     0,     0,   187,   210,     0,
       0,     0,   372,   372,     0,   120,   121,   240,     0,   230,
     231,   322,   321,     0,   336,   334,     0,     0,     0,     0,
     240,     0,   237,     0,   235,     0,     0,     0,     0,   544,
       0,   116,   118,   117,   630,   636,   635,   156,     0,     0,
       0,   354,     0,     0,   113,   105,   107,     0,    95,   653,
     102,   103,    56,     0,     0,     0,     0,   537,     0,     0,
     503,   611,     0,     0,     0,     0,   129,   650,     0,   136,
       0,     0,     0,     0,   360,   192,     0,     0,   570,     0,
       0,     0,   325,     0,   176,   177,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   533,     0,   343,     0,
       0,     0,     0,   315,     0,   236,     0,   596,   302,     0,
     545,     0,   395,   240,   416,     0,   601,     0,    52,     0,
       0,     0,    69,    54,     0,   287,   128,   133,   139,     0,
       0,   167,   168,   166,     0,     0,     0,   571,   491,     0,
       0,     0,     0,   373,   388,     0,     0,   389,     0,   228,
       0,   335,     0,   328,   329,   332,   240,   182,   546,   298,
     349,   111,     0,     0,     0,     0,     0,     0,   137,   138,
       0,   568,   569,     0,   208,     0,   392,     0,   393,   394,
     532,     0,     0,   317,     0,     0,    60,     0,    66,     0,
       0,   130,     0,   326,     0,     0,   342,   316,   332,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   361,
      57,     0,    64,     0,   281,   587,     0,     0,   318,     0,
      58,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    61,    59,     0,    62,     0,   390,   391,     0,     0,
      67,    65,    63
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,     2,     3,   126,  1132,   127,   128,  1116,  2019,  2025,
    1429,  1658,  2187,  2289,  1430,  2271,  2303,  1431,  2291,  1432,
    1433,  1662,   470,   637,   638,  1206,  1766,   129,   834,   499,
    2039,  2198,  2040,   500,  1903,  1514,  1467,  1468,  1469,  1622,
    1839,  1840,  1286,  1721,  1712,  1913,   808,   650,   299,   300,
     372,   217,   301,   480,   481,   133,   134,   135,   136,   137,
     138,   139,   302,  1322,  2225,  2268,  1012,  1802,  1584,  1585,
    1319,   303,  1095,   304,   143,  1550,  1283,  1320,   983,  1019,
    2160,   144,   145,   146,   147,   305,   306,  1233,  1256,  1387,
     307,   839,   308,   838,   502,   666,   344,  1874,   376,  1988,
     377,   310,   607,  1243,   391,  1413,  1649,   491,   486,  1380,
    1075,  1701,  1867,  1868,  1060,   493,   149,   401
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -2154
static const yytype_int16 yypact[] =
{
   14204,    67,    94, 14418, -2154, -2154,    97,    92,   -61,  -147,
    -129,   -73,    16,   168,   207,   248,   269,    52,    42,    49,
     -64,   342,   354,   364,   388,    -7,   136,    29,  -180,   442,
    -180,   203,   262,   272,    72,   286,   298,    73,   307,   402,
     433,   440,   462,   513,   531,   534,   537,   551,   377,   564,
     645,   820,   826,   573,   451,   737,   601,  7730,   619,   684,
     695,   835,   -53,   -46,   442,    59,   396,   717,   882,   229,
     728,  -130,  -130,   739,   -58,   741,   742, -2154, -2154, -2154,
   -2154, -2154,   733,   484,   896,   905,    23,    40,    50,   744,
     907,   906,   319,  6938,   908,  1012,  1014,  1016,  6938,  1017,
     -71,   -59,   756,     8,    78, -2154,   757,   759, -2154, -2154,
    5187,  1020,   760, -2154,  1960,   763,  2748,    31,    36,   442,
   -2154, -2154, -2154, 12843,   767,  1025, -2154, -2154, -2154, -2154,
   -2154,   766,  1032,  1033, -2154, -2154,  1034, -2154, -2154, -2154,
    1036,   389,  1037, -2154, -2154, -2154,    43, -2154,  1038,   771,
    6672,   380,   777,  1040, 12843, 14611, 14611, 14611, -2154, 12843,
   -2154, -2154, -2154, -2154, 14611, -2154, 12843, -2154, -2154, 12843,
   -2154, -2154, -2154, -2154, -2154, -2154,   774,   783,  1041, -2154,
   -2154, 14675, -2154, -2154, -2154, -2154,   786, 14675, 12843, 12843,
   12843,   787, 12843, 12843, 12843,   788, 12843, 12843, 12843, 12843,
   12843, 12843, 12843, 14611, 12843, 12843, 12843, 12843,  6938,   789,
   -2154, -2154, 10101, -2154, -2154, -2154,   807,  6938,  7994, 14611,
   -2154, -2154, -2154, -2154, -2154,  -180,  -180,  -180,  -180,  -180,
    -180,  -180,  -180,  -180,  -180,  -180,  -180,  -180,  -180,  -180,
    -180,  -180,  -180,  -180,  -180,  -180,  -180,  -180,  -180,  -180,
    -180,   403,  -180,  -180,  -180,  -180,  -180,   790,  -180,  -180,
     791,   442,   131,   131,   131, -2154, -2154, -2154,   809,  -180,
    -180,    37,   880,   884,   885,   814,   977,   468,   -21,  7994,
     951,   442,   442,   131,   824,  -180,  -180,   825,   827,   828,
   -2154, -2154, -2154, 12843,  8258, 12843, 12843,  8522,    29,   890,
      38, -2154, -2154,   829, -2154,  5227, -2154, -2154, -2154, -2154,
   -2154,   124, 12843, 10101, 10101,   831,   832,  8786,  6938,  6938,
    6938, -2154, -2154, -2154, -2154,   834, -2154,   836,   838,  9050,
     837, 11081,  1097,  7994,   839,     8,   840,   842,  -130,  -130,
    -130, 12843, 12843,  -174, -2154,    -5,  -130, 11171,   195, 10101,
   10101, 12843,  6938,  6938,  6938,   641,    13,  1096,   845, -2154,
    1099,  1102, -2154,   844, -2154, -2154, -2154,   846,   847, -2154,
   -2154,   848,  6938, -2154, 12843,  7202, -2154,  1108,   849,   853,
     854,   855,  1121,  1122,   864, 12843,   865, 12843, 12843,   455,
   12843,   866, -2154,   932, 12843, 12843, 12843, -2154,  -180, 12843,
     431,   137, -2154, 12843, -2154,  -180,  -180,  -180,   869,   871,
     873,  -180,  -180,  -180,  -180,  -180,  -180,  -180, -2154,  -180,
   -2154, -2154, -2154, -2154,  -180,  -180,   874,   875,  -180,   876,
   -2154,   878,  1137,  1138,   879, -2154, -2154,  1139,  1140,  1141,
    1142,   886, 16538, 14611, -2154, 10101, -2154, -2154, -2154, -2154,
   12843, -2154, -2154, -2154,  7994,  7994, -2154,   887, 14675,   442,
    1146, -2154, -2154, -2154, -2154, -2154, -2154, 12843, 12843,   776,
    7994,  1148,   353,   892,   465,   904,  1149,    65,   909, -2154,
     895, 14809, 12843, -2154,   982,  -210, -2154,   113,  -128,   -88,
    4770, -2154,   -57, -2154,   123,  8190,   653,  1808,  8454,  -155,
    -138,  1056, -2154,    29,   902, 12843,   928, 17054, 17079, 17104,
   12843, 17129, 17154, 17179, 12843, 17204, 17229, 17254, 17279, 17304,
   17329, 17354,   -19, 17379, 17404, 17429,  5582,  1173, 12843, 10101,
    5250, -2154,   -84, 12843,  1175,  1176,   916, 12843, 12843, 12843,
   12843, 12843, 12843, 12843, 12843, 12843, 12843, 12843, 12843, 12843,
   12843, 12843, 12843, 12843, 10101, 12843, 12843, 12843, 12843, 12843,
   12843, 12843, 12843, 10101, 10101,   935, 12843, 12843, 14611, 12843,
   14611,  7994, 14611, 14611, 14611,   936,   937,   939,   941, -2154,
   12843,    30, -2154, 11435, 12843,   942,   944,   945,   319,   946,
    7994,  7466,  7994,   947, 14611, 14611, 10101,    29, 14675,    29,
     948, 10101,   948, -2154,   948, 17454, -2154,   -30,   949,    93,
    1150, -2154,  1211, 12843, 12843, 12843, 12843, 12843, 12843, 12843,
   12843, 12843, 12843, 12843, 12843, 12843, 12843,  9314, 12843, 12843,
   12843, 12843, 12843,    29, 12843, 12843,    66, -2154,   724, 17479,
     142,   170, 12843, 12843, 12843, -2154,  1213,  1236,  1236,  5217,
     978, 12843, 12843, 12843, 12843,    47, 10101, 10101, 16566,   981,
    1239, -2154,   979, -2154, -2154,  -111, -2154, -2154,  8718,  8982,
    -130,  -130,   380,   380,   -98, 11171, 11171, 12843, 13026,   -92,
   -2154,   270,   287, 17504,  1243,  1245,  1246, 12843, 12843,  1248,
   12843, -2154, -2154, 12843, 13088, -2154, -2154, 10101, 13194, 13256,
   10101, 10101, 12843,  1268, 17529,  1005, 12843, 10101, 12843, 12843,
   12843, -2154, -2154, 12843, 17554, 12843, 17579, 17604,  1053,  9246,
   -2154,  1007,  5772, 17629, 17654, 12843,   948, -2154, 12843,    29,
   12843, 12843,    66, 16649, 14611, 14611, 14611, 14611, 14611, 14611,
   14611, 14611, 14611, 12843, 14611, 14611, 14611, 14611,    15, 14675,
   14611, 14611, 14611,    29,    29, -2154, -2154, 10101, -2154,  1008,
   13362, -2154,  1009, 13424, 12843, -2154,  1013,   306, 17679, 14673,
    1011,   309, 12843,  1275,  1015,  7994, 17704, 16676, -2154, -2154,
   -2154, -2154, -2154, -2154,  1018,  1276,   175,  1280, -2154, -2154,
   -2154, 10101,   214, 12843, -2154, -2154, -2154,    29, 12843, 12843,
      66,  1019, -2154,  1022,   -33,   442,    59,   442, -2154,  1021,
   15175, -2154,    20, 10101,    29, 12843, 12843,    66,  1283, 10101,
    1286, 10101, 12843,  1287, 14611,    29, 11525,    66, 12843, -2154,
    1024, 12843,  1289, -2154,    29,  1291, 14611, 12843,  1031,  1035,
   -2154, 12843,  9510, 14675,  1292,  1297,  1298, 17729,  1299,  1300,
    1301, 17754,  1302,  1303,  1304,  1305,  1307,  1308,  1309, -2154,
   12843,  1310,  1311,  1312, -2154, 12843, 17779, 10101,    53, 10101,
   15204, -2154, -2154,  1315, 16622, 16622, 16622, 16622, 16622, 16622,
   16622, 16622, 16622, 16622, 16622, 16622,  9769, 16622, 16622, 16622,
   16622,   816,   697, 16622, 16622, 16622, 10033, 10391, 10754, 11028,
   11113,  5250,  1058,  1057,   114, 10101, 11382, 11467,   697, 11738,
     697,  1051,  1052,  1054,     1, 10101, 12843, 12843, 12843,  4840,
   -2154,   697,  1060, 15233, 15262, 12843, 12843, 12843,  1059, 12843,
    5533, -2154, -2154, 12843,  1061,   243,   697,   359,  1065,   384,
     372,  1326, -2154,    66,   697,  7994,  1063,  6067,  6340,  1265,
    1010,   680,   680,   381,   381,   381,   381,   381,   381,   405,
     405, 10101,   249, -2154,   249,   249,   948,   948,   948,  1066,
   17804, 16703,   437, 10101, -2154,  1328,  1069,  1070, 17829, 17854,
   17879, 12843,  7994,  1337,  1336,  1236, 10822, 17904, 15291, 17929,
   17954, -2154, 12843,   502,   533, 10101,  1071, -2154, 13530, -2154,
   13592, 13698,  -130, 12843, 12843, -2154, -2154,  1073,  1075, 11171,
    6554,  1200,   344,  -130, 14809,  1080,  1081,  1345, 12843,  1347,
   -2154, 12843, 17979, 15320, -2154, 16730, 13760, 16757, -2154,   536,
      54,    55,   549,   552, 15349, -2154, -2154, -2154,  1473,   558,
   16784, 16811, 11815, 18004,  1348, 18029,  1349,  1350,  1082, 12843,
   13866, 12843, 12843, -2154, -2154, 16622,   249,  1087,   489,    28,
     314,   426,   314,  1094,  1095,  1088,   697,   697,  1090, 12087,
     697,   697,   697,   697, 12843,   697,  1354, -2154,  1091,  1101,
     514,   681,  1103,   559, -2154, -2154, -2154, -2154, 18054, 13928,
    1105,  1168,  1364,  1205, 11784,  1106,  1111,  1370,  7994, 15378,
   -2154, 12843,  1376,   184,   134,    66,    14, 14675, 12843,  1378,
   -2154,   565,  1335,  1338,  7994, 15407,   151,  1114, 18079, 16838,
     200, 12843, 12843,  1123,  1117,  1124,  1125,  9578, -2154, -2154,
   -2154, -2154, 14611,    69,  1119, 18104, 16865,  1126, -2154,   255,
   -2154,   266, 12172, -2154, -2154, -2154,  1127, -2154,  1128, 15436,
   12843, 12436, -2154,   100, -2154, -2154,  4840, -2154,   138, 16622,
   12843,   697,  -130,  7994,  7994,  1386,  7994,  7994,  7994,  1390,
    7994,  7994,  7994,  7994,  7994,  7994,  7994,  6618,  7994,  7994,
    7994,  1500,  1391, -2154,   380,  5250, -2154, -2154, -2154, -2154,
   -2154, -2154, -2154, -2154, -2154, -2154, -2154, -2154, -2154, -2154,
   -2154, 12843, -2154, -2154, -2154, -2154, -2154, -2154, -2154, -2154,
   -2154, 12843, 12843, 12843, 12843, 12843, -2154, -2154, -2154,   569,
   12843, 12843, -2154, 12843, -2154,  7994, 14611, 14611, -2154,   581,
   15465, 15494, 15523,  1129, -2154, -2154, -2154,  1198, 15552, 15581,
   15610, 12843, 15639,   583, -2154, 15668, 12843, 12843, -2154, -2154,
   -2154,    66, -2154,    66, 12843, 12843,  1134, -2154,  7994,  -180,
   -2154, -2154, -2154, 12843, 12843,   585,    66,   157,   -95, 12843,
   12843, -2154,   697,   587,  7994, 10101, 10101,  1395,  1396,  1397,
    1741, -2154, -2154,  1400, -2154,  1401,  1143,  4840,  1132,  1405,
   -2154,  1406,  1407,  2076,  1408,  1409,   589,    71, -2154, 14034,
   -2154, -2154,   -20, 12521, 12776, -2154, -2154, 15697,  -105,   857,
    1413, 11881,  1153,  1154,  1412,  1159, -2154, -2154,   -51, -2154,
      45,   -18,   344,   380,   380,  7994,  4840, -2154,  2158,  1156,
    1314,  1414, -2154,  1421,  1422, -2154, 12843, -2154, 12843,  1318,
    1423, -2154, -2154,  1424,  1426,  1427, 12843,  1428,  7994,  1429,
    7994,  7994,  1434, 13852, -2154,  6593,   943,    66, 12843, 12843,
      66,    66, -2154, 10101, -2154, -2154, -2154, -2154, 14611, -2154,
   -2154, 12843, 14611, -2154, -2154, -2154, -2154,  4840, -2154,  1167,
    1166, 14611, -2154, 14611, -2154,    66, 14611,  1177, -2154,  1170,
    1437, -2154,  1178,   442,  1182, 12140, -2154,  2226,  1183,  7994,
   -2154,  1184, -2154, 15726, -2154, -2154, 12843,  1448,   801, 12843,
    1451,  1452,     8,  1455,  1190,  1456,  2337, -2154,   697,  -180,
    -180,  1457, -2154, -2154,  1199,  1201,  1194, -2154,  1460, -2154,
   -2154, -2154, -2154, -2154, -2154,    66,   355,  2454, 12843, 16892,
   18129, 12843,  5840, 12843, 10101,  1197,   598,  1463,    22,    66,
   -2154,  1202, 12843,  1464,  1469, 12843,    66, 12230,  1470,  5871,
   12843, 10360,   697,  6134, 12843, 12843, 12843,  1209,  1204, -2154,
    1475, 18154,  1476,    19,  1341,  1341,  7994,  1479,  1481,  1483,
    7994,   -85,  1484,  1485,  1486,  1489,  1490,  1491, -2154, 12843,
    1492,  1493,  1494, -2154,  1496,  1231, 16622, 16622, 16622, 16622,
   16622, 16622,   697, 13989, 14203, 14606,  1237,   697,   697, -2154,
   -2154, -2154, -2154,   138,   697,  1374,  1379,  1398, 15755,  1327,
   -2154, 14675, -2154, 18179, 16622,  1264,  -177,  4840, 16622, -2154,
    1526,   697,  4840,  4840, -2154,   729, -2154,    66, -2154, 18204,
   16919, -2154,   697,  1527,   599,   600,  7994,  7994,  7994,  1530,
    1529, -2154, -2154,   220, 12843,  7994,  7994,  7994, -2154,  1266,
    1267,  1532,  1534,  1535, -2154, 12843, 12843, 12843,  1277,  1278,
    1279,  1281,  1282, -2154,  2629, 12843,  7994, -2154, 12843,  1411,
   -2154, -2154,  1540, 11171,   344,  1285,  1290,  1293,  1552, -2154,
   10101,  1296, -2154, -2154, -2154, 15784, 15813,  1313, 12843, 12843,
   -2154, -2154, 16946,  7994,  1556,  7994,  1557,  1369, -2154, 12843,
   12843, 12843, -2154,   736,  1562,   626,   539,  1294,  5466,  1306,
   12843,    33,   697,  1317,   697,  1316, -2154, -2154, 14675, -2154,
   12843,  1319, -2154, -2154,  3277, -2154, -2154,  1320,  1563, -2154,
    3374, -2154,  1321,  1565,   194,  3444, -2154,     8, -2154,   602,
   -2154, 12843, -2154, -2154,   220, 12893,  4166, -2154,  1322, 12843,
   12843,  7994,  1324, -2154,   576,    75,  1568, 18229,  1571,  1326,
   18254,  1330,   606,   608, 18279,   610,  1572,  1573, -2154, -2154,
   14611,  1325,  1576, 18304, -2154, -2154, 14733,  1329, -2154, -2154,
   -2154, 12843,  6870,  6408,  4840, -2154,  1574,  -180,  8522, -2154,
   -2154, -2154,  4840,  4840,  4840, -2154,   138, -2154,  1579, -2154,
   -2154,  -130,  1580,  1584,  1591, -2154, -2154, -2154,  1449,   -37,
    1495,  1593, -2154, -2154, -2154, -2154, -2154, -2154,  7135, -2154,
   -2154, -2154,  1598,  1599, -2154, -2154, -2154, -2154, -2154, -2154,
   -2154, 12843, 12843, 12843, -2154, -2154, -2154,  1204, -2154,  1339,
    1340,  1355, -2154,  1497, -2154, -2154, -2154, -2154, 12843,  1353,
    1331, -2154, -2154, 12843, 12843,   697,   157, -2154, -2154, -2154,
   -2154,  1356,  1360,  1600,   -85,  1626, 12843, -2154,  7994,  4840,
    1487,  1498,   999, 10101, 10101, 12843, -2154,  6408, 15842, 18329,
    7398,   380,   380, 12843, 12843, 12843, -2154, 15871,   232,  1357,
   18354,   883, -2154, -2154, 15900,   156, -2154, -2154, -2154, -2154,
     612, 10101,  1628,  1629, 12843,  3535,  3795,  1633,  1635, -2154,
    1636, -2154,  7994,  7662,   356, 18379, 12843, 12843, -2154, -2154,
   10459, -2154, 14611, 12843, -2154, 14611,  4840, 10723, 14675,  1362,
   -2154, -2154, -2154, -2154,  1381,  1367, 15929, 12843, 14673, -2154,
   14673,  7994, -2154, -2154,    66,    14, 14675, 12843,  1639, -2154,
    1643, -2154,     8, 16973,  7994, 14611,  1644,   697, -2154,  1375,
     697, 12843, 14767, 14801,   618, -2154, 12843, 12843,  1384, -2154,
    1385, -2154,  1397,  1650,  1651,  1653,  1407,  1654, -2154, -2154,
    1655, 12843, -2154, -2154, 12843, 12489, 15958,  1656, 12843, -2154,
   -2154,  1393,  4166,   621,  4927,  1657, -2154, -2154,   532, -2154,
   -2154, -2154,  1512,  1660,  1403,  1404,  1410, -2154, -2154, 12843,
    1662, -2154, 16622, 16622, 14835, 12843, 12843, 12843,  1415, 16622,
   -2154,  1416, 18404, 17000, -2154, -2154, 10101, 10101, -2154,  1664,
   -2154,  4840,  1665, 12843, 12843,  1417, -2154,   622,   624, 16594,
    1669,  1670,  1418, -2154, -2154, 12843,  1420,  1425, 15987, 16016,
   17027,  1672,  1673,  7994,  1661,  1419,  1430,  1432, 12843,  1675,
     625, -2154, -2154, 16045, -2154, -2154, -2154, -2154, -2154,  1501,
   -2154, 12843, 12843, -2154, -2154, 12579,  9837,  3819,  1680,  1686,
    1438, 16622,   697,  4840, -2154, -2154, -2154, -2154,    33, -2154,
   14675, -2154, 16074,  1433,  1435,  1436,  1687,  1691,  1693,  4403,
   -2154, -2154, -2154,  1439,  1702,   632, -2154,  1703,  1704,   281,
    4840, 12843, 12843,  1442,  7994,   633,  4840, 18429, -2154, -2154,
   -2154, -2154, -2154, 18454, 14869, -2154, -2154, -2154, 16103,  1129,
    1166,  7994,   697, -2154, 12843, 14675,    29, -2154, -2154, 10101,
   10101, 12843, 18479,  1708, -2154, -2154, 12843, 14903, 16132, 14937,
   12843,  1331, -2154, -2154, -2154,   634,   642, -2154, -2154,  4491,
    4527,  7994,   490,   630, 10101, -2154, -2154,   380,  7926, -2154,
   -2154, -2154, -2154,  1709, -2154, -2154,  1465,  7994, 12843, 12843,
   -2154, 16161, -2154,  1728, -2154, 12843, 16190, 16219, 10101, -2154,
     643, -2154, -2154, -2154, -2154, -2154, -2154, -2154,  1468,  1733,
    1471, -2154,  1734,     8, -2154, -2154, -2154,  1561, -2154, -2154,
   -2154, -2154, -2154, 12843, 14971, 15005,  7994, -2154,  1756, 12843,
    1499, -2154, 12843,  1757,  1502,  1503, -2154, -2154,  5141, -2154,
    1504,   646,   649, 16248, -2154, -2154, 15039, 12843, -2154, 12843,
   16277,  1505, -2154,  1506, -2154, -2154,   650,  1507,  -130,  7994,
    1758,  1508,  -130,  1760,   672,  1514, -2154, 12843, -2154,  1761,
    1544, 16306, 16335, 14809,  1513, -2154,  4603, -2154, -2154,   673,
   -2154,  1762, -2154, -2154, -2154,  1765, -2154,  1516,  4840, 12843,
   12843,   676, -2154,  4840, 15073, -2154, -2154, -2154,  1129, 14675,
    1523, -2154, -2154, -2154, 12843, 16364, 16393, -2154, -2154, 10101,
    1787,  -130,    25, -2154, -2154,  -130,   153, -2154,  1788, -2154,
   16422, -2154, 12843, -2154, -2154,   344, -2154, -2154, -2154, -2154,
   14673, -2154, 12843, 18504, 15107,    57, 12843,  1524, -2154, -2154,
   15141, -2154, -2154,   679, -2154,   218, -2154,   241, -2154, -2154,
   -2154,  4673,  1525, 14809,  1528,   685, -2154, 12843, -2154,  7994,
   16451, -2154, 12843, -2154,  -130,  -130, -2154, -2154,   344,  1791,
    1792,  1531, 18529,   701,  1794, 16622,   244,   251,  1533, -2154,
   -2154, 14611, -2154,  1536, -2154, -2154, 12843, 12843, -2154,   702,
   -2154,  1537,  7994, 16480, 16509,  1796, 14611, 14611,   710,  1797,
    1799, -2154, -2154,   713, -2154,  1803, -2154, -2154,  1804, 14611,
   -2154, -2154, -2154
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -2154, -2154, -2154, -2154,   363, -2154, -2154, -2154, -2154,  -420,
   -2154, -2154, -2154, -2154, -2154, -2154, -2154, -2154, -2154, -2154,
   -2154, -2154,  -782,  -135,  4882,  3540,  -398, -2154,  1323, -2154,
   -2154, -2154, -2154, -2154, -2154, -2000, -2154,   300,   108,  -225,
   -2154,  -182, -2154,    46,   343, -2154,  1814, -2154,   877,   -60,
    1238, -2154,     0,  -666,  -148, -2154, -2154, -2154, -2154, -2154,
   -2154,   708,  1822, -2154, -2154, -2154, -2154, -2154,   815, -2153,
   -1295,  1825, -1837,  1827, -2154, -2154, -2154, -2154,  -632, -2154,
    -240, -2154, -2154, -2154, -2154,  2747, -2154, -2154, -1517,   209,
    1833, -2154,   -13, -2154, -2154,   -42, -2154, -2033,   967, -2154,
     -90,  2050,  2892,   395,  -334,   -17, -2154,  1632,    44, -2154,
   -2154,     2,   185, -1792,  -162,  1023, -2154,    -3
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -613
static const yytype_int16 yytable[] =
{
     150,   662,   492,   132,  1108,   329,  1007,  1008,   382,  1759,
    1114,  2003,   389,  2004,   177,   471,   984,   689,   176,   176,
     496,   497,   158,  1580,   178,  1710,  1129,   356,  1679,   343,
     345,  2246,   348,   176,   176,  1360,   437,  1837,  2156,  2134,
     384,   439,   582,   611,   361,  1996,   362,   588,   165,   453,
     154,  1581,   386,   991,   311,   167,   364,   812,   316,  1183,
    1335,  1337,   318,  2258,  1719,   319,   813,   320,  1914,   176,
     778,   786,  2252,     4,   797,  1562,   191,   195,   316,  1878,
     670,   671,   393,   360,   589,   317,   179,  1915,   180,   179,
     311,   180,   779,  2191,     5,   311,   672,   779,  1310,  1254,
     392,   779,   503,   780,   781,  1123,   153,  1461,   780,   781,
    2042,   433,   780,   781,   832,  2278,  1311,  1720,   527,   155,
     357,   833,   814,   633,   339,   340,  1312,   534,  1313,  1314,
    1315,   835,   825,   633,  1316,  1317,   341,   156,   833,   818,
     342,  1405,  1463,   670,   671,   363,   729,   477,   819,   670,
     671,   479,   487,   487,   487,  1423,   670,   671,   432,  2248,
     436,   494,   670,   671,  1464,  1002,  1569,   323,   465,   466,
     324,   325,   326,   649,   160,  1465,  1466,  1537,  1009,   820,
     782,   783,  1107,   327,  1013,   782,   783,   868,   821,   782,
     783,  1405,   869,   157,   476,   385,   339,   340,  2237,   678,
     487,  1856,   576,   577,   578,   311,   169,   387,   341,   311,
     823,   694,   347,   161,   311,   311,   487,   698,   699,   824,
    1579,  1112,   992,   593,   321,   504,  2273,  1405,   646,   647,
     648,   506,  1582,   358,   670,   671,   670,   671,   972,   323,
     613,   942,   324,  1931,   326,   124,   869,  1838,   859,   670,
     671,   124,   124,   328,   162,   327,  1565,   860,  1583,  2298,
     124,   174,   684,   685,   686,   673,   124,   124,  1228,  1130,
    1131,  1130,  1131,   670,   671,   163,   311,   824,   390,   670,
     671,   690,   703,   691,  1412,   608,   159,   152,  1074,  1580,
     760,   311,   763,   359,   311,   609,   665,   789,   667,   790,
    1361,   438,   124,   769,   674,   679,   440,   583,   612,   454,
     311,   311,   166,   455,   311,   311,   311,   311,   164,   168,
     365,  1406,  1409,  1184,  1336,  1338,   311,  2259,   465,   466,
     311,   798,   392,   799,  1058,  -605,  1448,   800,   192,   196,
    1424,  1425,  1426,  1427,   394,   869,   311,   311,   170,   311,
     311,   311,   104,  1285,   105,   106,   107,   108,   109,   179,
     171,   180,   113,   114,  1982,   116,   179,   151,   180,   311,
     172,   152,   311,   461,   462,   463,   464,   465,   466,   815,
     634,   816,   635,  1218,   478,   817,   636,   465,   466,   826,
     634,   816,   635,  2254,   173,   827,   636,   465,   466,   334,
     465,   466,  1120,   730,   175,   731,  1408,   670,   671,   732,
     670,   671,   914,   976,   461,   462,   463,   464,   869,  1137,
     465,   466,  1428,   461,   462,   463,   464,   369,   335,  1148,
     370,   497,  1968,   461,   462,   463,   464,   727,   465,   466,
     487,   977,   311,   371,   336,   337,   869,   465,   466,   670,
     671,   311,   311,   461,   462,   463,  1113,   465,   466,   461,
     462,   463,   464,   465,   466,   680,  1438,   311,  1359,   188,
    -608,   794,   670,   671,   801,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   627,   628,
     629,   630,   631,  1310,  2264,   670,   671,   632,   670,   671,
     840,   931,   773,  1962,   330,   670,   671,   331,   630,   631,
     789,  1311,   790,   998,   632,  1000,  1001,  2265,  1495,  1247,
    2286,  1312,  1453,  1313,  1314,  1315,   311,  2287,   189,  1316,
    1317,   869,  1014,  1454,    70,    71,    72,    73,   190,    75,
      76,  1015,   869,  1026,  2151,  1259,   869,   182,  2122,    85,
     183,   311,   193,   184,    90,   185,   213,  2123,  1016,   214,
     311,   904,   215,   869,   194,   487,    48,   487,   311,   487,
     487,   494,  1050,   197,  1062,   216,   586,  1091,   921,   587,
    1097,   789,   869,   790,   937,  1098,   939,   311,   311,   311,
     824,   487,   487,   311,   178,   352,   178,   353,   311,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,  1089,   465,   466,
     789,   632,   790,   791,   311,  -607,  1250,  1983,  1005,  1006,
     969,  1251,  1829,  1830,   667,   625,   626,   728,   628,   629,
     630,   631,   938,  1257,  2157,  2158,   632,   207,   869,  2159,
     179,  1109,   180,   311,   311,   450,  1253,  1586,  1587,   451,
    1254,   728,   628,   629,   630,   631,     7,     8,   198,   563,
     632,   564,   479,   479,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,   208,   789,   311,   790,   632,   311,   311,   199,
     465,   466,  1363,  1269,   311,  1270,   200,  1411,   614,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   728,   628,   629,   630,   631,  1057,   718,   201,   152,
     632,   494,   487,   494,   487,   487,   487,   487,   487,   487,
    1081,   487,   487,   487,   487,  1076,  1125,   487,   487,   487,
     178,  1082,   465,   466,   311,  1358,   209,  1359,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,  1778,   311,  1294,    45,    46,    47,    48,   869,   202,
     778,   789,    50,   790,  2161,  2162,   670,   671,   311,  2159,
    1383,   803,    58,  1077,  1117,    61,   804,   203,   805,   806,
     204,   807,   779,   205,  1295,   778,   789,  1334,   790,   869,
     311,  1134,   869,   780,   781,   869,   311,   206,   311,    82,
    1339,   494,  1146,  1340,   613,   869,   210,   779,   869,  1343,
    1389,  1153,   211,   487,   869,   869,  1418,  1271,   780,   781,
    1502,   869,  1877,   212,  1827,   869,  -609,   100,   101,   102,
     218,  1299,  1509,  1525,  1520,  1526,  1534,   869,  1542,  1521,
    1561,   869,  1857,   869,   311,   869,   311,   219,  1535,  1677,
    1771,  1772,  1864,  1861,   869,   869,   869,  1884,  1862,  1885,
     131,  1887,   869,  1969,  1521,   312,   869,  1161,   869,  2023,
     782,   783,  2043,  2072,  2024,  2073,  2093,  2044,   869,  1563,
     869,   869,   311,  2119,  2128,  2152,   186,   687,   824,  2129,
     869,   688,   311,  2153,  2180,   782,   783,  2201,   869,   869,
    2202,  2210,   869,  1271,   829,   869,  2024,   311,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,   322,   311,  2218,  2228,   632,   315,  2235,   869,   869,
    2263,  1611,  2024,  1385,   313,   869,  2270,  1386,   311,  1613,
    1302,  2129,  1614,  1615,   789,   314,   790,  1308,  1407,  1410,
     311,  1321,  2283,  2295,  1244,   784,   785,  2024,  2296,   311,
    1570,  2305,  1571,   332,  2308,  1271,  2024,  1625,   811,  2309,
     333,   789,   311,   790,   973,  1763,   441,  1764,   338,   351,
    1642,  1643,  1826,  1945,  1827,  1946,  1965,   354,  1966,   346,
    1644,   349,   350,   355,   366,   367,   379,   368,   380,   378,
     381,   383,   388,   395,   309,   396,   402,   473,   403,   434,
    1288,   444,   473,   473,   473,   443,   445,  1664,   446,   447,
     448,   473,   449,   452,   456,   457,   483,   482,   152,   501,
     503,  1681,   505,   510,   514,   528,   571,   574,  1687,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   867,   628,   629,   630,   631,   533,  1648,   579,
     473,   632,  -212,   789,   584,   790,  -213,  -214,   585,   590,
     594,   597,   610,   598,   599,   311,   473,   642,   643,   451,
     651,   659,   692,  1414,   653,   695,   652,   656,   696,   661,
     663,   311,   664,   693,   697,   706,   700,   701,   702,   707,
    1473,   708,   709,   710,   311,  1956,  1957,   711,   712,   487,
     713,   715,  1536,  1538,   721,   737,   720,   738,   575,   739,
     750,   751,   753,   755,   756,   758,   754,   761,   759,   757,
     762,  1415,   764,   775,   788,   796,   837,   772,   591,   592,
     311,   311,   793,   311,   311,   311,   802,   311,   311,   311,
     311,   311,   311,   311,   795,   311,   311,   311,   841,   151,
     865,   871,   872,   873,   479,   535,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,   843,   905,   915,   916,   632,   917,
    1612,   918,   925,   632,   926,   927,   929,   933,   945,   946,
     981,   943,   311,   487,   487,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   728,   628,
     629,   630,   631,   982,   986,   997,   309,   632,   996,   999,
    1018,  1020,  1048,  1021,  1024,   311,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,   311,   311,   311,  1035,   632,  1037,  1051,  1096,  1084,
    1086,  1100,  1090,  1106,   645,  1101,  1110,  1121,  1122,  1138,
    1105,  1127,  1140,  1143,  1150,  1152,   655,  1154,  1157,  1162,
     660,  1536,  1538,  1158,  1163,  1164,  1166,  1167,  1168,  1170,
    1171,  1172,  1173,  1860,  1174,  1175,  1176,  1178,  1179,  1180,
     473,  1188,   311,   479,   479,  1216,  1217,  1225,  1226,  1241,
    1227,  1235,  1252,  1258,  1262,  1274,   774,  1246,  1266,  1275,
    1276,  1282,  1284,  1297,  1305,   311,  1306,   311,   311,  1309,
    1323,  1324,  1325,  1327,  1352,  1348,  1350,  1351,   809,  1357,
     311,  1366,  1367,  1379,  1368,   487,  1371,  1381,  1382,   487,
    1393,  1394,  1388,   809,   809,  1395,  1400,  1398,   487,  1392,
     487,  1399,  1404,   487,  1417,  1419,  1435,  1442,  1420,  1441,
    1443,  1449,  1452,  1476,  1457,  1444,   311,  1480,  1494,  1456,
    -215,  1529,  1546,  1547,  1548,  1513,  1551,  1552,  1554,   392,
    1553,  2165,  1555,  1556,  1557,  1559,  1560,  1572,  1577,  1591,
    1592,   770,   771,  1575,  1576,  1578,  1590,  1593,  1594,  1597,
    1598,  1599,  1600,  1601,   487,  1603,  1605,   787,  1608,   311,
    1620,   311,  1621,  1629,  1627,   473,  1628,   473,  1630,   473,
     473,   473,  1632,  1636,  1641,  1638,  2006,  1646,  1651,  1647,
     311,  1650,  1652,  1657,  1661,  1659,  1663,  1660,  1676,  1678,
    1684,   473,   473,   311,  1682,  1685,  1689,   311,  1705,  1342,
    1706,  1707,  1709,  1711,  1848,  1715,  1244,  1716,  1850,  1717,
    1722,  1723,  1724,  1869,  1869,  1725,  1726,  1727,  1729,  1730,
    1731,  1732,  1733,  1749,  1744,  1695,  1493,  1700,  1750,  1858,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   728,   628,   629,   630,   631,   809,  1751,  2012,  1753,
     632,  1757,  1761,  1770,  1776,  1777,  1783,  1784,   911,  1785,
    1786,  1805,  1787,   311,   311,   311,  1803,  1791,  1792,  1793,
    1795,  1794,   311,   311,   311,   809,  1806,   645,  1809,   932,
    1801,  1807,  1819,  1821,  1808,  1754,  1811,  1822,  1828,  1852,
    1832,   809,  1855,   311,  1879,   809,   809,  1881,  1888,  1889,
    1892,  1901,  1835,  1814,  1842,  1907,  1909,   311,  1871,  1847,
    1910,  1891,  1386,  1854,  1876,  1895,  1851,  1911,  1912,  1917,
     311,  1883,   311,  1920,  1916,  1921,  1938,  1254,  1928,  1925,
    1926,   473,   473,   473,   473,   473,   473,   473,   473,   473,
    1930,   473,   473,   473,   473,  1927,  1936,   473,   473,   473,
    1937,  1935,  1940,  1963,  1971,  1972,  1943,   809,  1998,  1976,
     809,  1977,  1978,  2000,   392,  2010,   809,  1944,  1999,  2011,
    2016,   824,   494,   494,  -612,  -610,  2028,  2029,   311,  2030,
    2031,  2032,  2037,  2041,  2046,  2047,  2048,  2053,  2087,  1908,
    2067,  2068,  1845,  2049,  2050,  2075,  2076,   487,  2084,  2085,
    2051,  2092,  1124,  2062,  1126,  2060,  2102,  2071,  2077,  2088,
     311,  2079,  2103,  2222,  2113,   311,  2080,  2114,  2095,  2115,
    2089,   473,  2090,  2015,  2110,  2104,  2111,  2112,  2118,  2120,
    2121,  2117,  2126,   473,  2145,  2168,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,  2175,  2181,  2169,  1900,   632,  2182,
    2184,  2183,  1102,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,  2186,  2192,  2195,  2214,   632,  2217,  2221,  2229,  -611,
    2200,  2231,  2208,  2196,  2197,   311,  2209,  2211,  2215,  2185,
     311,   311,   475,  2226,   311,  2219,  2232,   485,   488,   489,
    2239,   479,   479,  2244,  2249,  2261,  2267,  2279,  2280,  2269,
    2284,  2281,  2301,  2306,  2288,  2307,  2292,  2297,   311,  2310,
    2311,  1680,  2255,  1747,  1906,  2135,  2107,   130,  1713,   311,
    1939,     7,     8,   836,  1434,   140,   928,  1318,   141,   487,
     142,  1951,   487,  2163,  1844,   522,   148,  1673,  2007,  1995,
       0,  1870,     0,     0,     0,     0,     0,  1145,   311,     0,
       0,   536,  1414,     0,     0,     0,     0,     0,     0,   392,
       0,   311,   494,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1989,   809,     0,   809,   809,     0,
       0,  1994,  1997,     0,     0,     0,     0,     0,     0,     0,
    1549,   809,     0,     0,     0,     0,     0,     0,     0,   494,
    2008,     0,     0,   809,     0,     0,     0,     0,     0,     0,
       0,     0,  1261,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,     0,   809,     0,    45,
      46,    47,    48,   311,   311,     0,     0,    50,     0,     0,
       0,     0,  2173,     0,     0,     0,   803,    58,     0,  1281,
      61,   804,     0,   805,   806,     0,   807,     0,     0,     0,
     311,     0,     0,     0,   176,   404,   809,     0,     0,     0,
       0,     0,     0,     0,    82,     0,     0,     0,     0,     0,
       0,     0,     0,   311,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,   100,   101,   102,     0,   632,     0,     0,   473,
     405,   406,   407,   408,   409,   410,   411,   412,   413,     0,
       0,   311,     0,   414,   415,   416,   417,     0,     0,     0,
       0,   418,   419,   420,   421,  2230,     0,     0,   311,     0,
     422,     0,   423,  2140,  2108,     0,   311,   311,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   424,     0,
       0,   425,     0,     0,     0,  1401,     0,     0,   311,     0,
       0,   311,     0,     0,     0,   766,     0,   479,  2253,   830,
       0,  1421,  1558,     0,   311,     0,     0,     0,     0,  2139,
       0,     0,     0,     0,     0,   311,     0,     0,     0,     0,
       0,     0,     0,   473,   473,     0,     0,     0,     0,     0,
     392,     0,     0,     0,     0,     0,  2212,     0,     0,     0,
    2216,     0,     0,   311,     0,     0,     0,     0,     0,     0,
    1474,  1475,     0,  1477,  1478,  1479,     0,  1481,  1482,  1483,
    1484,  1485,  1486,  1487,     0,  1490,  1491,  1492,     0,     0,
       0,     0,     0,     0,     0,     0,   311,     0,     0,     0,
       0,     0,     0,     0,  1589,     0,     0,     0,     0,  2245,
       0,     0,     0,  2247,     0,     0,   809,     0,   426,   427,
     428,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     429,     0,  1506,     0,   430,     0,   431,   124,     0,     0,
     908,     0,   910,     0,   912,   913,   311,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  2276,  2277,     0,  1530,   934,   935,     0,     0,
       0,     0,  1635,     0,     0,     0,     0,     0,     0,     0,
       0,  1543,     0,  2238,     0,   473,     0,     0,     0,   473,
       0,     0,     0,     0,     0,     0,   311,     0,   473,     0,
     473,     0,   531,   473,     0,     0,     0,     0,     0,     0,
    1631,     0,     0,     0,     0,     0,     0,     0,   487,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   311,
       0,     0,  1588,   487,   487,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   487,     0,     0,     0,
       0,     0,     0,     0,   473,  1604,     0,  1606,  1607,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,     0,     0,     0,
       0,   632,     0,  1653,   603,     0,     0,   531,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   531,   531,     0,  1637,  1061,     0,  1063,
    1064,  1065,  1066,  1067,  1068,     0,  1070,  1071,  1072,  1073,
       0,     0,  1078,  1079,  1080,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   531,
     531,   614,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   728,   628,   629,   630,   631,     0,
       0,     0,     0,   632,     0,   531,     0,     0,     0,     0,
    1699,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1714,     0,     0,     0,  1718,     0,     0,
       0,     0,     0,     0,     0,     0,  1144,     0,   176,   404,
       0,     0,     0,     0,     0,     0,     0,     0,  1155,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,     0,     0,     0,
       0,   632,     0,     0,     0,   531,     0,     0,     0,     0,
       0,     0,     0,     0,   405,   406,   407,   408,   409,   410,
     411,   412,   413,  1773,  1774,  1775,     0,   414,   415,   416,
     417,     0,  1780,  1781,  1782,   418,   419,   420,   421,     0,
       0,     0,   473,   473,   422,     0,   423,     0,     0,     0,
       0,     0,     0,  1799,     0,     0,     0,     0,     0,     0,
       0,     0,   424,     0,     0,   425,     0,   473,     0,   182,
       0,     0,   183,     0,     0,   184,     0,   185,     0,     0,
    1818,     0,  1820,     0,     0,     0,     0,     0,    48,   603,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   728,   628,   629,   630,   631,     0,   459,
       0,     0,   632,     0,   892,     0,     0,     0,     0,     0,
       0,     0,     0,   902,   903,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1875,     0,
       0,     0,     0,     0,     0,  1796,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   936,     0,     0,     0,
       0,   531,     0,     0,     0,     0,     0,     0,     0,     0,
    1899,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   426,   427,   428,     0,     0,   963,     0,     0,
       0,     0,     0,     0,   429,     0,     0,     0,   430,     0,
     431,   124,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   531,   531,     0,   473,
       0,     0,   473,     0,     0,     0,     0,   465,   466,     0,
       0,     0,     0,     0,  -606,   809,  1665,   809,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   473,     0,     0,  1942,     0,   531,     0,     0,
     531,   531,   435,   404,  1950,     0,     0,   531,     0,     0,
       0,     0,     0,     0,  1447,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   473,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1979,
       0,     0,     0,     0,     0,     0,     0,     0,   405,   406,
     407,   408,   409,   410,   411,   412,   413,   531,     0,     0,
       0,   414,   415,   416,   417,     0,     0,     0,  2005,   418,
     419,   420,   421,     0,     0,     0,     0,     0,   422,     0,
     423,  2014,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   531,     0,     0,     0,     0,   424,     0,     0,   425,
       0,     0,     0,     0,     0,     0,     0,   400,  1507,  1508,
       0,     0,     0,   531,     0,     0,     0,     0,     0,   531,
     442,   531,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,     0,   474,     0,     0,
       0,   484,     0,     0,     0,     0,   490,     0,     0,     0,
       0,     0,     0,   495,     0,     0,   498,   963,     0,  1186,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2086,     0,     0,     0,     0,   507,   508,   509,     0,   511,
     512,   513,     0,   515,   516,   517,   518,   519,   520,   521,
       0,   523,   524,   525,   526,   531,     0,     0,     0,   530,
       0,     0,     0,     0,     0,   531,   426,   427,   428,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   429,     0,
     531,     0,   430,     0,   431,     0,     0,     0,     0,     0,
       0,  2127,     0,     0,     0,     0,     0,     0,     0,     0,
    1617,     0,     0,     0,  1619,     0,     0,     0,  2136,     0,
       0,   531,     0,  1623,     0,  1624,     0,     0,  1626,     0,
       0,     0,     0,   531,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1875,     0,
     600,   602,   604,   605,   530,   531,     0,     0,     0,     0,
     809,     0,     0,     0,  2170,     0,     0,     0,     0,   639,
     530,   530,     0,     0,     0,     0,     0,     0,     0,  1666,
       0,     0,     0,     0,     0,     0,     0,     0,   658,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   668,   669,
       0,     0,     0,  1875,   669,     0,   530,   530,   683,     0,
       0,     0,     0,     0,   532,     0,     0,   809,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   704,   530,     0,     0,     0,  2213,     0,     0,     0,
     809,     0,   714,     0,   716,   717,     0,   719,     0,     0,
       0,   722,   723,   724,     0,     0,   726,     0,     0,     0,
     733,     0,     0,     0,     0,     0,     0,     0,   473,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   473,   473,     0,     0,   531,     0,     0,
       0,     0,     0,     0,     0,     0,   473,     0,     0,     0,
       0,     0,   530,     0,     0,     0,     0,   768,     0,     0,
       0,     0,     0,     0,     0,   640,   641,     0,     0,     0,
       0,     0,     0,     0,   776,   777,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1875,     0,     0,   810,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   681,   682,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   842,     0,     0,     0,     0,   847,     0,  1875,
       0,   851,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   866,   602,     0,     0,     0,
     870,     0,     0,  1849,   874,   875,   876,   877,   878,   879,
     880,   881,   882,   883,   884,   885,   886,   887,   888,   889,
     890,   891,   893,   894,   895,   896,   897,   898,   899,   900,
     901,   901,  1890,   906,   907,     0,   909,     0,     0,     0,
       0,     0,     0,     0,     0,   531,   531,   919,     0,     0,
     923,   924,     0,     0,     0,     0,     0,   767,     0,     0,
       0,     0,     0,   901,     0,     0,     0,     0,   530,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     947,   948,   949,   950,   951,   952,   953,   954,   955,   956,
     957,   958,   959,   960,   962,   964,   965,   966,   967,   968,
    1853,   970,   971,     0,     0,     0,     0,     0,     0,   978,
     979,   980,     0,     0,     0,     0,     0,     0,   987,   988,
     989,   990,     0,   530,   530,     0,     0,     0,     0,     0,
       0,     0,     0,   531,     0,     0,     0,     0,     0,     0,
       0,     0,   600,   726,  1010,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1022,  1023,     0,  1025,     0,     0,
    1027,     0,     0,     0,   530,     0,     0,   530,   530,  1034,
    1859,     0,     0,  1038,   530,  1040,  1041,  1042,     0,     0,
    1043,     0,  1045,     0,  1990,     0,     0,  1992,     0,     0,
       0,     0,  1055,     0,     0,  1056,     0,   970,   971,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1069,     0,   531,   940,   531,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   530,     0,     0,     0,     0,     0,
       0,  1088,     0,     0,     0,     0,     0,     0,     0,  1099,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   728,   628,   629,   630,   631,   530,     0,
    1115,  1974,   632,     0,     0,  1118,  1119,     0,   993,   994,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     530,     0,  1135,  1136,     0,     0,   530,     0,   530,  1142,
       0,     0,     0,  1135,     0,  1149,     0,     0,  1151,     0,
       0,     0,     0,     0,  1156,     0,     0,     0,  1159,  1029,
       0,     0,  1032,  1033,     0,     0,     0,     0,     0,  1039,
       0,     0,     0,     0,     0,     0,     0,  1177,     0,     0,
       0,     0,  1181,     0,   962,     0,  1185,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
     531,     0,     0,     0,     0,     0,     0,     0,     0,  1083,
       0,     0,   530,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   530,  1230,  1231,  1232,     0,     0,     0,     0,
       0,     0,  1238,  1239,  1240,     0,  1242,   530,     0,     0,
    1245,     0,     0,  1111,     0,     0,     0,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,  1133,     0,     0,   530,   632,
       0,  1139,     0,  1141,     0,     0,     0,     0,     0,     0,
     530,     0,     0,     0,     0,     0,     0,     0,  1280,     0,
       0,     0,     0,  1287,     0,     0,     0,     0,     0,  1293,
       0,     0,   530,     0,     0,     0,     0,     0,  1905,     0,
    1303,  1304,     0,     0,     0,     0,  1307,     0,     0,     0,
       0,     0,     0,     0,     0,  1326,     0,     0,  1328,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   614,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   728,   628,   629,   630,   631,  1353,  1219,  1355,  1356,
     632,  1975,     0,     0,     0,     0,     0,  1229,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1377,     0,     0,     0,  2101,     0,     0,     0,     0,
       0,     0,     0,   531,   531,     0,     0,     0,     0,     0,
       0,  1397,     0,     0,     0,     0,     0,     0,  1403,     0,
       0,     0,     0,  1265,     0,  1416,     0,     0,     0,     0,
       0,   531,     0,     0,     0,  1273,     0,     0,  1439,  1440,
       0,     0,     0,     0,   530,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1296,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1459,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1471,     0,     0,
       0,     0,     0,  2290,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2302,  2304,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2312,     0,     0,     0,     0,     0,     0,  1496,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1497,  1498,
    1499,  1500,  1501,     0,     0,     0,     0,  1503,  1504,     0,
    1505,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   531,   531,  1518,     0,
       0,     0,     0,  1523,  1524,     0,     0,     0,     0,     0,
       0,  1527,  1528,     0,     0,     0,     0,     0,     0,     0,
    1532,  1533,   792,     0,     0,     0,  1539,  1540,     0,  1446,
       0,     0,   530,   530,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   531,     0,   614,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   728,   628,   629,   630,   631,     0,     0,  1574,     0,
     632,     0,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,  1595,   632,  1596,     0,     0,     0,     0,
       0,     0,     0,  1602,     0,     0,     0,     0,     0,   531,
     531,     0,     0,     0,     0,  1539,  1540,     0,     0,     0,
     530,     0,     0,     0,     0,     0,     0,     0,  1618,     0,
       0,   920,     0,     0,   531,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1634,     0,     0,     0,     0,     0,   531,     0,
       0,     0,     0,  1640,     0,     0,  1645,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1544,  1545,     0,
     176,   404,     0,     0,     0,     0,     0,     0,   974,     0,
       0,     0,     0,     0,     0,  1667,     0,     0,  1670,   530,
    1674,   530,     0,     0,     0,     0,     0,     0,     0,  1683,
       0,     0,  1686,     0,  1683,     0,     0,  1692,  1694,     0,
       0,  1702,  1703,  1704,     0,     0,   405,   406,   407,   408,
     409,   410,   411,   412,   413,     0,     0,     0,     0,   414,
     415,   416,   417,     0,     0,     0,  1728,   418,   419,   420,
     421,     0,     0,     0,     0,     0,   422,     0,   423,     0,
       0,     0,     0,     0,     0,  1616,     0,     0,     0,   531,
       0,     0,     0,     0,   424,     0,     0,   425,     0,     0,
       0,   182,     0,     0,   183,     0,     0,   184,     0,   185,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      48,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1779,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   459,  1788,  1789,  1790,     0,     0,     0,     0,     0,
       0,     0,  1797,  1798,     0,  1800,     0,     0,     0,     0,
    1804,     0,     0,     0,  1672,     0,  1675,   530,     0,     0,
       0,     0,     0,     0,     0,  1815,  1816,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1823,  1824,  1825,     0,
       0,     0,     0,     0,     0,     0,     0,  1836,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1846,     0,     0,
       0,     0,     0,     0,   426,   427,   428,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   429,     0,  1863,     0,
     430,     0,   431,   124,     0,     0,  1872,  1873,     0,  2116,
       0,     0,     0,     0,  1189,  1190,  1191,  1192,  1193,  1194,
    1195,  1196,  1197,  1198,  1199,  1200,     0,  1202,  1203,  1204,
    1205,     0,  1207,  1208,  1209,  1210,  1865,     0,  1896,     0,
       0,     0,     0,     0,     0,  1904,     0,     0,  1222,     0,
    1224,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1234,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1248,  1249,     0,     0,     0,
       0,     0,  1810,     0,  1260,     0,     0,     0,  1922,  1923,
    1924,     0,     0,     0,     0,     0,     0,  2154,     0,     0,
       0,     0,     0,     0,     0,  1929,     0,     0,     0,     0,
    1932,  1933,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1941,     0,     0,     0,     0,     0,     0,
     530,   530,  1949,  2155,     0,     0,     0,     0,     0,     0,
    1958,  1959,  1960,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   530,     0,
       0,  1973,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1932,  1933,     0,     0,  1987,     0,     0,
    1991,     0,     0,     0,  1993,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2002,     0,     0,     0,     0,     0,
    1362,  1364,  1365,     0,  2009,     0,  1369,  1370,     0,  2227,
    1373,  1374,  1375,  1376,     0,  1378,     0,     0,  2020,     0,
    1384,     0,     0,  2026,  2027,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2033,     0,
       0,  2034,  2033,     0,     0,  2038,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     0,  2052,     0,   632,     0,
       0,     0,  2057,  2058,  2059,  1947,  1948,     0,     0,  2266,
       0,     0,     0,   530,   530,     0,     0,     0,     0,     0,
    2069,  2070,     0,     0,     0,     0,     0,     0,     0,  1470,
       0,  1472,  2078,  1970,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2091,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2096,  2097,
       0,     0,   726,   530,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,     0,     0,     0,     0,   632,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2124,  2125,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   728,   628,   629,   630,   631,     0,     0,
       0,  2138,   632,     0,     0,     0,   530,   530,  2143,     0,
       0,     0,     0,  2146,     0,     0,     0,  2150,     0,     0,
       0,     0,  1541,     0,     0,     0,     0,     0,     0,     0,
       0,   530,     0,     0,     0,     0,     0,     0,  2065,  2066,
       0,     0,     0,     0,     0,  2171,  2172,     0,     0,     0,
       0,     0,  2176,     0,     0,   530,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     0,     0,     0,   632,     0,
    2188,     0,     0,     0,     0,     0,  2193,     0,  2100,  2194,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2205,     0,  2206,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     181,     0,   187,     0,  2220,     0,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,  2045,   613,  2233,  2234,   632,     0,
       0,  2141,  2142,     0,     0,     0,     0,     0,     0,     0,
       0,  2240,     0,     0,     0,     0,   530,     0,  1654,     0,
       0,     0,     0,     0,     0,     0,  2164,     0,     0,  2251,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2026,
       0,     0,     0,  2260,     0,     0,     0,     0,     0,     0,
    2179,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1696,     0,  2272,     0,     0,     0,     0,  2275,
       0,     0,     0,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,     0,   472,  2293,  2294,   632,  1734,  1735,  1736,  1737,
    1738,  1739,  1740,     0,     0,     0,   822,  1745,  1746,     0,
       0,     0,     0,     0,  1748,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1756,     0,     0,     0,  1760,     0,
       0,  1762,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1769,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,  2243,     0,     0,     0,   632,     0,   537,   538,   539,
     540,   541,   542,   543,   544,   545,   546,   547,   548,   549,
     550,   551,   552,   553,   554,   555,   556,   557,   558,   559,
     560,   561,   562,   565,   566,   567,   568,   569,   570,     0,
     572,   573,     0,     0,     0,     0,     0,     0,  2199,     0,
       0,   580,   581,     0,     0,     0,  1831,     0,  1834,     0,
       0,     0,  1841,     0,  1843,     0,     0,   595,   596,     0,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   867,   628,   629,   630,   631,     0,     0,
     220,   176,   632,   397,     0,  1866,     0,   221,   222,   223,
       0,     0,   224,   225,   226,   227,   228,   229,   230,   231,
     232,   233,   234,   235,   236,   237,   238,   239,   240,   241,
     398,   243,   244,   245,   246,   247,   248,   249,   250,     0,
       7,     8,     0,     0,     0,   613,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   256,   257,   258,   259,
       0,     0,     0,     0,   260,     0,     0,     0,   613,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     265,   266,   267,     0,     0,     0,     0,     0,     0,     0,
     725,     0,     0,   269,    27,     0,   270,   734,   735,   736,
       0,     0,     0,   740,   741,   742,   743,   744,   745,   746,
       0,   747,     0,     0,     0,  1934,   748,   749,     0,     0,
     752,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,     0,     0,     0,    45,    46,
      47,    48,     0,     0,     0,     0,    50,     0,     0,     0,
       0,     0,     0,     0,     0,   803,    58,     0,     0,    61,
     804,     0,   805,   806,     0,   807,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    82,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,     0,     0,   284,     0,   632,  2017,   285,     0,
    2018,   100,   101,   102,   287,   288,   289,     0,   290,   291,
     292,     0,     0,     0,   124,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   293,   399,     0,     0,     0,     0,     0,   295,     0,
       0,     0,     0,   374,     0,     0,     0,     0,     0,     0,
     298,     0,  2054,  2055,     0,     0,     0,     0,     0,  2061,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   629,   630,   631,   985,     0,
       0,   944,   632,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   867,   628,   629,   630,
     631,     0,     0,     0,     0,   632,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2105,  2106,     0,     0,     0,   220,     6,   404,     0,
       0,   705,     0,   221,   222,   223,     0,     0,   224,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
       0,     0,  2137,   405,   406,   407,   408,   409,   410,   411,
     412,   413,   256,   257,   258,   259,   414,   415,   416,   417,
     260,   261,     0,     0,   418,   419,   420,   421,     0,     0,
     262,   263,   264,   422,     0,   423,   265,   266,   267,     0,
       0,   268,     0,     0,     0,     0,     0,     0,     0,   269,
      27,   424,   270,     0,   425,     0,     0,     0,   271,     0,
       0,   272,     0,     0,   273,     0,   274,     0,     0,     0,
       0,     0,     0,    44,     0,     0,     0,   275,   276,   277,
       0,     0,   278,     0,     0,     0,     0,     0,     0,     0,
       0,   279,     0,    59,    60,     0,   280,     0,   281,     0,
       0,   282,     0,     0,     0,     0,     0,    70,    71,    72,
      73,    74,    75,    76,    77,    78,    79,    80,    81,     0,
       0,     0,    85,     0,     0,     0,     0,    90,     0,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,     0,     0,     0,
       0,   632,   283,   789,     0,   790,     0,     0,     0,     0,
       0,     0,  1833,     0,     0,     0,     0,     0,     0,     0,
     284,   426,   427,   428,   285,   286,     0,     0,     0,     0,
     287,   288,   289,   429,   290,   291,   292,   430,     0,   431,
     124,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1052,     0,     0,     0,     0,     0,     0,   293,   529,     0,
       0,     0,     0,     0,   295,     0,     0,     0,     0,   374,
       0,     0,     0,     0,   606,     0,   298,     0,     0,     0,
       0,     0,     0,     0,     0,  2285,     0,     0,     0,     0,
       0,  1255,     0,     0,     0,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   728,   628,
     629,   630,   631,   220,     6,   404,     0,   632,  1671,     0,
     221,   222,   223,   864,  1272,   224,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,     0,     0,     0,
     405,   406,   407,   408,   409,   410,   411,   412,   413,   256,
     257,   258,   259,   414,   415,   416,   417,   260,   261,     0,
       0,   418,   419,   420,   421,     0,     0,   262,   263,   264,
     422,     0,   423,   265,   266,   267,     0,     0,   268,     0,
       0,     0,     0,     0,     0,     0,   269,    27,   424,   270,
       0,   425,     0,     0,     0,   271,     0,     0,   272,     0,
       0,   273,     0,   274,     0,     0,     0,     0,     0,     0,
      44,     0,     0,     0,   275,   276,   277,     0,     0,   278,
       0,     0,     0,     0,     0,     0,     0,     0,   279,     0,
      59,    60,     0,   280,     0,   281,     0,     0,   282,     0,
       0,     0,     0,     0,    70,    71,    72,    73,    74,    75,
      76,    77,    78,    79,    80,    81,     0,     0,     0,    85,
       0,     0,     0,     0,    90,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   728,   628,
     629,   630,   631,     0,     0,  1462,     0,   632,     0,   283,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   284,   426,   427,
     428,   285,   286,     0,     0,     0,     0,   287,   288,   289,
     429,   290,   291,   292,   430,  1263,   431,   124,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   293,   529,     0,     0,     0,     0,
       0,   295,     0,     0,     0,     0,   374,     0,     0,     0,
       0,     0,     0,   298,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,     0,     0,     0,     0,   632,   220,     6,   404,
       0,  1531,  1690,     0,   221,   222,   223,  1691,     0,   224,
     225,   226,   227,   228,   229,   230,   231,   232,   233,   234,
     235,   236,   237,   238,   239,   240,   241,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,     0,     0,     0,  1697,   406,   407,   408,   409,   410,
     411,   412,   413,   256,   257,   258,   259,   414,   415,   416,
     417,   260,   261,     0,     0,   418,   419,   420,   421,     0,
       0,   262,   263,   264,   422,     0,   423,   265,   266,   267,
       0,     0,   268,     0,     0,     0,     0,     0,     0,     0,
     269,    27,   424,   270,     0,   425,     0,     0,     0,   271,
       0,     0,   272,     0,     0,   273,     0,   274,     0,     0,
       0,     0,     0,     0,    44,     0,     0,     0,   275,   276,
     277,     0,     0,   278,     0,     0,     0,     0,     0,     0,
       0,     0,   279,     0,    59,    60,     0,   280,     0,   281,
       0,     0,   282,     0,     0,     0,     0,     0,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
       0,  1655,  1656,    85,     0,     0,     0,     0,    90,     0,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   728,   628,   629,   630,   631,     0,     0,
       0,     0,   632,   283,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1264,     0,
       0,   284,   426,   427,   428,   285,   286,     0,     0,     0,
       0,   287,   288,   289,   429,   290,   291,   292,   430,     0,
     431,   124,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   293,   294,
       0,     0,     0,     0,     0,   295,     0,     0,     0,     0,
     374,     0,     0,     0,  1698,     0,     0,   298,  1758,     0,
       0,   220,     6,   404,     0,     0,     0,  1765,   221,   222,
     223,     0,     0,   224,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,     0,     0,     0,   405,   406,
     407,   408,   409,   410,   411,   412,   413,   256,   257,   258,
     259,   414,   415,   416,   417,   260,   261,     0,     0,   418,
     419,   420,   421,     0,     0,   262,   263,   264,   422,     0,
     423,   265,   266,   267,     0,     0,   268,     0,     0,     0,
       0,     0,     0,     0,   269,    27,   424,   270,     0,   425,
       0,     0,     0,   271,     0,     0,   272,     0,     0,   273,
       0,   274,     0,     0,     0,     0,     0,     0,    44,     0,
       0,     0,   275,   276,   277,     0,     0,   278,     0,     0,
       0,     0,     0,     0,     0,     0,   279,     0,    59,    60,
       0,   280,     0,   281,     0,     0,   282,     0,     0,     0,
       0,     0,    70,    71,    72,    73,    74,    75,    76,    77,
      78,    79,    80,    81,     0,     0,     0,    85,     0,  1902,
       0,     0,    90,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,  1610,     0,     0,     0,   632,     0,   283,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   284,   426,   427,   428,   285,
     286,     0,     0,     0,     0,   287,   288,   289,   429,   290,
     291,   292,   430,     0,   431,   124,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   293,   294,     0,     0,     0,     0,     0,   295,
       0,     0,     0,     0,   374,   220,   176,   404,   297,   458,
       0,   298,   221,   222,   223,     0,     0,   224,   225,   226,
     227,   228,   229,   230,   231,   232,   233,   234,   235,   236,
     237,   238,   239,   240,   241,   398,   243,   244,   245,   246,
     247,   248,   249,   250,     0,     0,     0,     0,     0,     0,
       0,     0,   405,   406,   407,   408,   409,   410,   411,   412,
     413,   256,   257,   258,   259,   414,   415,   416,   417,   260,
       0,     0,     0,   418,   419,   420,   421,     0,     0,     0,
       0,     0,   422,     0,   423,   265,   266,   267,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   269,    27,
     424,   270,     0,   425,     0,     0,     0,   182,     0,     0,
     183,     0,     0,   184,     0,   185,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    48,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,   459,     0,   632,
       0,  1036,     0,     0,     0,     0,     0,     0,     0,     0,
    1003,     0,     0,     0,     0,     0,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     0,     0,     0,   632,     0,
       0,   614,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   728,   628,   629,   630,   631,     0,
       0,     0,   460,   632,     0,  1488,     0,     0,     0,   284,
     426,   427,   428,   285,  1489,     0,     0,     0,     0,   287,
     288,   289,   429,   290,   291,   292,   430,     0,   431,   124,
       0,   461,   462,   463,   464,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   293,   399,     0,     0,
       0,     0,     0,   295,     0,   465,   466,     0,   467,     0,
     468,   220,     6,   373,   469,   298,     0,     0,   221,   222,
     223,     0,     0,   224,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   256,   257,   258,
     259,     0,     0,     0,     0,   260,   261,     0,     0,     0,
       0,     0,     0,     0,     0,   262,   263,   264,     0,     0,
       0,   265,   266,   267,     0,     0,   268,     0,     0,     0,
       0,     0,     0,     0,   269,    27,     0,   270,     0,     0,
       0,     0,     0,   271,     0,     0,   272,     0,     0,   273,
       0,   274,     0,     0,     0,     0,     0,     0,    44,     0,
       0,     0,   275,   276,   277,     0,     0,   278,     0,     0,
       0,     0,     0,     0,     0,     0,   279,     0,    59,    60,
       0,   280,     0,   281,     0,     0,   282,     0,     0,     0,
       0,     0,    70,    71,    72,    73,    74,    75,    76,    77,
      78,    79,    80,    81,     0,     0,     0,    85,     0,     0,
       0,     0,    90,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,     0,     0,     0,     0,   632,     0,   283,     0,     0,
       0,  1897,     0,     0,     0,     0,  1898,     0,     0,     0,
       0,     0,     0,     0,     0,   284,     0,     0,     0,   285,
     286,     0,     0,     0,     0,   287,   288,   289,     0,   290,
     291,   292,     0,     0,     0,   124,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   293,   294,     0,     0,     0,     0,     0,   295,
       0,     0,     0,     0,   374,   220,     6,     0,   375,     0,
     705,   298,   221,   222,   223,     0,     0,   224,   225,   226,
     227,   228,   229,   230,   231,   232,   233,   234,   235,   236,
     237,   238,   239,   240,   241,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   256,   257,   258,   259,     0,     0,     0,     0,   260,
     261,     0,     0,     0,     0,     0,     0,     0,     0,   262,
     263,   264,     0,     0,     0,   265,   266,   267,     0,     0,
     268,     0,     0,     0,     0,     0,     0,     0,   269,    27,
       0,   270,     0,     0,     0,     0,     0,   271,     0,     0,
     272,     0,     0,   273,     0,   274,     0,     0,     0,     0,
       0,     0,    44,     0,     0,     0,   275,   276,   277,     0,
       0,   278,     0,     0,     0,     0,     0,     0,     0,     0,
     279,     0,    59,    60,     0,   280,     0,   281,     0,     0,
     282,     0,     0,     0,     0,     0,    70,    71,    72,    73,
      74,    75,    76,    77,    78,    79,    80,    81,     0,     0,
       0,    85,     0,     0,     0,     0,    90,     0,   614,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   728,   628,   629,   630,   631,     0,     0,     0,     0,
     632,   283,  1918,     0,     0,     0,     0,     0,     0,     0,
       0,  1919,     0,     0,     0,     0,     0,     0,     0,   284,
       0,     0,     0,   285,   286,     0,     0,     0,     0,   287,
     288,   289,     0,   290,   291,   292,     0,     0,     0,   124,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   293,   529,     0,     0,
       0,     0,     0,   295,     0,     0,     0,     0,   374,   220,
       6,   373,     0,   606,     0,   298,   221,   222,   223,     0,
       0,   224,   225,   226,   227,   228,   229,   230,   231,   232,
     233,   234,   235,   236,   237,   238,   239,   240,   241,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   256,   257,   258,   259,     0,
       0,     0,     0,   260,   261,     0,     0,     0,     0,     0,
       0,     0,     0,   262,   263,   264,     0,     0,     0,   265,
     266,   267,     0,     0,   268,     0,     0,     0,     0,     0,
       0,     0,   269,    27,     0,   270,     0,     0,     0,     0,
       0,   271,     0,     0,   272,     0,     0,   273,     0,   274,
       0,     0,     0,     0,     0,     0,    44,     0,     0,     0,
     275,   276,   277,     0,     0,   278,     0,     0,     0,     0,
       0,     0,     0,     0,   279,     0,    59,    60,     0,   280,
       0,   281,     0,     0,   282,     0,     0,     0,     0,     0,
      70,    71,    72,    73,    74,    75,    76,    77,    78,    79,
      80,    81,     0,     0,     0,    85,     0,     0,     0,     0,
      90,   614,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   728,   628,   629,   630,   631,     0,
       0,     0,     0,   632,     0,   283,     0,     0,     0,  1954,
       0,     0,     0,     0,  1955,     0,     0,     0,     0,     0,
       0,     0,     0,   284,     0,     0,     0,   285,   286,     0,
       0,     0,     0,   287,   288,   289,     0,   290,   291,   292,
       0,     0,     0,   124,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     293,   294,     0,     0,     0,     0,     0,   295,     0,     0,
       0,     0,   374,   220,     6,     0,   930,     0,     0,   298,
     221,   222,   223,     0,     0,   224,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   256,
     257,   258,   259,     0,     0,     0,     0,   260,   261,     0,
       0,     0,     0,     0,     0,     0,     0,   262,   263,   264,
       0,     0,     0,   265,   266,   267,     0,     0,   268,     0,
       0,     0,     0,     0,     0,     0,   269,    27,     0,   270,
       0,     0,     0,     0,     0,   271,     0,     0,   272,     0,
       0,   273,     0,   274,     0,     0,     0,     0,     0,     0,
      44,     0,     0,     0,   275,   276,   277,     0,     0,   278,
       0,     0,     0,     0,     0,     0,     0,     0,   279,     0,
      59,    60,     0,   280,     0,   281,     0,     0,   282,     0,
       0,     0,     0,     0,    70,    71,    72,    73,    74,    75,
      76,    77,    78,    79,    80,    81,     0,     0,     0,    85,
       0,     0,     0,     0,    90,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   728,   628,
     629,   630,   631,     0,     0,     0,     0,   632,     0,   283,
       0,     0,     0,  1980,     0,     0,     0,     0,  1981,     0,
       0,     0,     0,     0,     0,     0,     0,   284,     0,     0,
       0,   285,   286,     0,     0,     0,     0,   287,   288,   289,
       0,   290,   291,   292,     0,     0,     0,   124,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   293,   294,     0,     0,     0,     0,
       0,   295,     0,     0,     0,     0,   296,   220,     6,     0,
     297,     0,     0,   298,   221,   222,   223,     0,     0,   224,
     225,   226,   227,   228,   229,   230,   231,   232,   233,   234,
     235,   236,   237,   238,   239,   240,   241,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   256,   257,   258,   259,     0,     0,     0,
       0,   260,   261,     0,     0,     0,     0,     0,     0,     0,
       0,   262,   263,   264,     0,     0,     0,   265,   266,   267,
       0,     0,   268,     0,     0,     0,     0,     0,     0,     0,
     269,    27,     0,   270,     0,     0,     0,     0,     0,   271,
       0,     0,   272,     0,     0,   273,     0,   274,     0,     0,
       0,     0,     0,     0,    44,     0,     0,     0,   275,   276,
     277,     0,     0,   278,     0,     0,     0,     0,     0,     0,
       0,     0,   279,     0,    59,    60,     0,   280,     0,   281,
       0,     0,   282,     0,     0,     0,     0,     0,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
       0,     0,     0,    85,     0,     0,     0,     0,    90,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,     0,     0,     0,
       0,   632,     0,   283,     0,     0,     0,  2166,     0,     0,
       0,     0,  2167,     0,     0,     0,     0,     0,     0,     0,
       0,   284,     0,     0,     0,   285,   286,     0,     0,     0,
       0,   287,   288,   289,     0,   290,   291,   292,     0,     0,
       0,   124,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   293,   294,
       0,     0,     0,     0,     0,   295,     0,     0,     0,     0,
     374,   220,     6,     0,   297,     0,     0,   298,   221,   222,
     223,     0,     0,   224,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   256,   257,   258,
     259,     0,     0,     0,     0,   260,   261,     0,     0,     0,
       0,     0,     0,     0,     0,   262,   263,   264,     0,     0,
       0,   265,   266,   267,     0,     0,   268,     0,     0,     0,
       0,     0,     0,     0,   269,    27,     0,   270,     0,     0,
       0,     0,     0,   271,     0,     0,   272,     0,     0,   273,
       0,   274,     0,     0,     0,     0,     0,     0,    44,     0,
       0,     0,   275,   276,   277,     0,     0,   278,     0,     0,
       0,     0,     0,     0,     0,     0,   279,     0,    59,    60,
       0,   280,     0,   281,     0,     0,   282,     0,     0,     0,
       0,     0,    70,    71,    72,    73,    74,    75,    76,    77,
      78,    79,    80,    81,     0,     0,     0,    85,     0,     0,
       0,     0,    90,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,     0,     0,     0,     0,   632,     0,   283,     0,     0,
       0,     0,     0,     0,     0,     0,   828,     0,     0,     0,
       0,     0,     0,     0,     0,   284,     0,     0,     0,   285,
     286,     0,     0,     0,     0,   287,   288,   289,     0,   290,
     291,   292,     0,     0,     0,   124,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   293,   529,     0,     0,     0,     0,     0,   295,
       0,     0,     0,     0,   374,   220,     6,     0,   601,     0,
       0,   298,   221,   222,   223,     0,     0,   224,   225,   226,
     227,   228,   229,   230,   231,   232,   233,   234,   235,   236,
     237,   238,   239,   240,   241,   242,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   256,   257,   258,   259,     0,     0,     0,     0,   260,
     261,     0,     0,     0,     0,     0,     0,     0,     0,   262,
     263,   264,     0,     0,     0,   265,   266,   267,     0,     0,
     268,     0,     0,     0,     0,     0,     0,     0,   269,    27,
       0,   270,     0,     0,     0,     0,     0,   271,     0,     0,
     272,     0,     0,   273,     0,   274,     0,     0,     0,     0,
       0,     0,    44,     0,     0,     0,   275,   276,   277,     0,
       0,   278,     0,     0,     0,     0,     0,     0,     0,     0,
     279,     0,    59,    60,     0,   280,     0,   281,     0,     0,
     282,     0,     0,     0,     0,     0,    70,    71,    72,    73,
      74,    75,    76,    77,    78,    79,    80,    81,     0,     0,
       0,    85,     0,     0,     0,     0,    90,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,   283,     0,     0,     0,     0,     0,     0,     0,     0,
     831,     0,     0,     0,     0,     0,     0,     0,     0,   284,
       0,     0,     0,   285,   286,     0,     0,     0,     0,   287,
     288,   289,     0,   290,   291,   292,     0,     0,     0,   124,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   293,   529,     0,     0,
       0,     0,     0,   295,     0,     0,     0,     0,   374,   220,
       6,     0,     0,   606,     0,   298,   221,   222,   223,     0,
       0,   224,   225,   226,   227,   228,   229,   230,   231,   232,
     233,   234,   235,   236,   237,   238,   239,   240,   241,   242,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   256,   257,   258,   259,     0,
       0,     0,     0,   260,   261,     0,     0,     0,     0,     0,
       0,     0,     0,   262,   263,   264,     0,     0,     0,   265,
     266,   267,     0,     0,   268,     0,     0,     0,     0,     0,
       0,     0,   269,    27,     0,   270,     0,     0,     0,     0,
       0,   271,     0,     0,   272,     0,     0,   273,     0,   274,
       0,     0,     0,     0,     0,     0,    44,     0,     0,     0,
     275,   276,   277,     0,     0,   278,     0,     0,     0,     0,
       0,     0,     0,     0,   279,     0,    59,    60,     0,   280,
       0,   281,     0,     0,   282,     0,     0,     0,     0,     0,
      70,    71,    72,    73,    74,    75,    76,    77,    78,    79,
      80,    81,     0,     0,     0,    85,     0,     0,     0,     0,
      90,   614,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   728,   628,   629,   630,   631,     0,
       0,     0,     0,   632,     0,   283,     0,     0,     0,     0,
       0,     0,     0,     0,  1003,     0,     0,     0,     0,     0,
       0,     0,     0,   284,     0,     0,     0,   285,   286,     0,
       0,     0,     0,   287,   288,   289,     0,   290,   291,   292,
       0,     0,     0,   124,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     293,   294,     0,     0,     0,     0,     0,   295,     0,     0,
       0,     0,   644,   220,     6,     0,   297,     0,     0,   298,
     221,   222,   223,     0,     0,   224,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   242,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   256,
     257,   258,   259,     0,     0,     0,     0,   260,   261,     0,
       0,     0,     0,     0,     0,     0,     0,   262,   263,   264,
       0,     0,     0,   265,   266,   267,     0,     0,   268,     0,
       0,     0,     0,     0,     0,     0,   269,    27,     0,   270,
       0,     0,     0,     0,     0,   271,     0,     0,   272,     0,
       0,   273,     0,   274,     0,     0,     0,     0,     0,     0,
      44,     0,     0,     0,   275,   276,   277,     0,     0,   278,
       0,     0,     0,     0,     0,     0,     0,     0,   279,     0,
      59,    60,     0,   280,     0,   281,     0,     0,   282,     0,
       0,     0,     0,     0,    70,    71,    72,    73,    74,    75,
      76,    77,    78,    79,    80,    81,     0,     0,     0,    85,
       0,     0,     0,     0,    90,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   728,   628,
     629,   630,   631,     0,     0,     0,     0,   632,     0,   283,
       0,     0,     0,     0,     0,     0,     0,     0,  1004,     0,
       0,     0,     0,     0,     0,     0,     0,   284,     0,     0,
       0,   285,   286,     0,     0,     0,     0,   287,   288,   289,
       0,   290,   291,   292,     0,     0,     0,   124,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   293,   294,     0,     0,     0,     0,
       0,   295,     0,     0,     0,     0,   654,   220,     6,     0,
     297,     0,     0,   298,   221,   222,   223,     0,     0,   224,
     225,   226,   227,   228,   229,   230,   231,   232,   233,   234,
     235,   236,   237,   238,   239,   240,   241,   242,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   256,   257,   258,   259,     0,     0,     0,
       0,   260,   261,     0,     0,     0,     0,     0,     0,     0,
       0,   262,   263,   264,     0,     0,     0,   265,   266,   267,
       0,     0,   268,     0,     0,     0,     0,     0,     0,     0,
     269,    27,     0,   270,     0,     0,     0,     0,     0,   271,
       0,     0,   272,     0,     0,   273,     0,   274,     0,     0,
       0,     0,     0,     0,    44,     0,     0,     0,   275,   276,
     277,     0,     0,   278,     0,     0,     0,     0,     0,     0,
       0,     0,   279,     0,    59,    60,     0,   280,     0,   281,
       0,     0,   282,     0,     0,     0,     0,     0,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
       0,     0,     0,    85,     0,     0,     0,     0,    90,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,     0,     0,     0,
       0,   632,     0,   283,     0,     0,     0,     0,     0,     0,
       0,     0,  1049,     0,     0,     0,     0,     0,     0,     0,
       0,   284,     0,     0,     0,   285,   286,     0,     0,     0,
       0,   287,   288,   289,     0,   290,   291,   292,     0,     0,
       0,   124,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   293,   529,
       0,     0,     0,     0,     0,   295,     0,     0,     0,     0,
     374,   220,     6,     0,   961,     0,  1445,   298,   221,   222,
     223,     0,     0,   224,   225,   226,   227,   228,   229,   230,
     231,   232,   233,   234,   235,   236,   237,   238,   239,   240,
     241,   242,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   256,   257,   258,
     259,     0,     0,     0,     0,   260,   261,     0,     0,     0,
       0,     0,     0,     0,     0,   262,   263,   264,     0,     0,
       0,   265,   266,   267,     0,     0,   268,     0,     0,     0,
       0,     0,     0,     0,   269,    27,     0,   270,     0,     0,
       0,     0,     0,   271,     0,     0,   272,     0,     0,   273,
       0,   274,     0,     0,     0,     0,     0,     0,    44,     0,
       0,     0,   275,   276,   277,     0,     0,   278,     0,     0,
       0,     0,     0,     0,     0,     0,   279,     0,    59,    60,
       0,   280,     0,   281,     0,     0,   282,     0,     0,     0,
       0,     0,    70,    71,    72,    73,    74,    75,    76,    77,
      78,    79,    80,    81,     0,     0,     0,    85,     0,     0,
       0,     0,    90,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,     0,     0,     0,     0,   632,     0,   283,     0,     0,
       0,     0,     0,     0,     0,     0,  1160,     0,     0,     0,
       0,     0,     0,     0,     0,   284,     0,     0,     0,   285,
     286,     0,     0,     0,     0,   287,   288,   289,     0,   290,
     291,   292,     0,     0,     0,   124,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   293,   529,     0,     0,     0,     0,     0,   295,
     220,     6,     0,     0,   374,     0,     0,   221,   222,   223,
       0,   298,   224,   225,   226,   227,   228,   229,   230,   231,
     232,   233,   234,   235,   236,   237,   238,   239,   240,   241,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   256,   257,   258,   259,
       0,     0,     0,     0,   260,   261,     0,     0,     0,     0,
       0,     0,     0,     0,   262,   263,   264,     0,     0,     0,
     265,   266,   267,     0,     0,   268,     0,     0,     0,     0,
       0,     0,     0,   269,    27,     0,   270,     0,     0,     0,
       0,     0,   271,     0,     0,   272,     0,     0,   273,     0,
     274,     0,     0,     0,     0,     0,     0,    44,     0,     0,
       0,   275,   276,   277,     0,     0,   278,     0,     0,     0,
       0,     0,     0,     0,     0,   279,     0,    59,    60,     0,
     280,     0,   281,     0,     0,   282,     0,     0,     0,     0,
       0,    70,    71,    72,    73,    74,    75,    76,    77,    78,
      79,    80,    81,     0,     0,     0,    85,     0,     0,     0,
       0,    90,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,   283,     0,     0,     0,
       0,     0,     0,     0,     0,  1201,     0,     0,     0,     0,
       0,     0,     0,     0,   284,     0,     0,     0,   285,   286,
       0,     0,     0,     0,   287,   288,   289,     0,   290,   291,
     292,     0,     0,     0,   124,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   293,   529,     0,     0,     0,     0,     0,   295,     0,
       0,     0,     0,   374,   220,     6,     0,     0,  2099,     0,
     298,   221,   222,   223,     0,     0,   224,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   241,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     256,   257,   258,   259,     0,     0,     0,     0,   260,   261,
       0,     0,     0,     0,     0,     0,     0,     0,   262,   263,
     264,     0,     0,     0,   265,   266,   267,     0,     0,   268,
       0,     0,     0,     0,     0,     0,     0,   269,    27,     0,
     270,     0,     0,     0,     0,     0,   271,     0,     0,   272,
       0,     0,   273,     0,   274,     0,     0,     0,     0,     0,
       0,    44,     0,     0,     0,   275,   276,   277,     0,     0,
     278,     0,     0,     0,     0,     0,     0,     0,     0,   279,
       0,    59,    60,     0,   280,     0,   281,     0,     0,   282,
       0,     0,     0,     0,     0,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,     0,     0,     0,
      85,     0,     0,     0,     0,    90,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     0,     0,     0,   632,     0,
     283,     0,     0,     0,     0,     0,     0,     0,     0,  1211,
       0,     0,     0,     0,     0,     0,     0,     0,   284,     0,
       0,     0,   285,   286,     0,     0,     0,     0,   287,   288,
     289,     0,   290,   291,   292,     0,     0,     0,   124,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   293,   529,     0,     0,     0,
       0,     0,   295,   220,   176,   404,     0,   374,     0,     0,
     221,   222,   223,     0,   298,   224,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   398,   243,   244,   245,   246,   247,   248,
     249,   250,     0,     0,     0,     0,     0,     0,     0,     0,
     405,   406,   407,   408,   409,   410,   411,   412,   413,   256,
     257,   258,   259,   414,   415,   416,   417,   260,     0,     0,
       0,   418,   419,   420,   421,     0,     0,     0,     0,     0,
     422,     0,   423,   265,   266,   267,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   269,    27,   424,   270,
       0,   425,   220,   176,   404,     0,     0,     0,     0,   221,
     222,   223,     0,     0,   224,   225,   226,   227,   228,   229,
     230,   231,   232,   233,   234,   235,   236,   237,   238,   239,
     240,   241,   398,   243,   244,   245,   246,   247,   248,   249,
     250,     0,     0,     0,     0,     0,     0,     0,     0,   405,
     406,   407,   408,   409,   410,   411,   412,   413,   256,   257,
     258,   259,   414,   415,   416,   417,   260,     0,     0,     0,
     418,   419,   420,   421,     0,     0,     0,     0,     0,   422,
       0,   423,   265,   266,   267,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   269,    27,   424,   270,     0,
     425,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   284,   426,   427,
     428,   285,     0,     0,     0,     0,     0,   287,   288,   289,
     429,   290,   291,   292,   430,     0,   431,   124,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   293,   399,     0,     0,     0,     0,
       0,   295,     0,     0,     0,     0,   374,     0,     0,     0,
    1693,     0,     0,   298,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,     0,     0,     0,     0,   632,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1212,     0,     0,
       0,     0,     0,     0,     0,     0,   284,   426,   427,   428,
     285,     0,     0,     0,     0,     0,   287,   288,   289,   429,
     290,   291,   292,   430,     0,   431,   124,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   293,  1985,     0,     0,     0,     0,     0,
     295,     0,     0,     0,     0,   374,   220,   176,   404,  1986,
       0,     0,   298,   221,   222,   223,     0,     0,   224,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   398,   243,   244,   245,
     246,   247,   248,   249,   250,     0,     0,     0,     0,     0,
       0,     0,     0,  1697,   406,   407,   408,   409,   410,   411,
     412,   413,   256,   257,   258,   259,   414,   415,   416,   417,
     260,     0,     0,     0,   418,   419,   420,   421,     0,     0,
       0,     0,     0,   422,     0,   423,   265,   266,   267,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   269,
      27,   424,   270,     0,   425,   220,   176,   404,     0,     0,
       0,     0,   221,   222,   223,     0,     0,   224,   225,   226,
     227,   228,   229,   230,   231,   232,   233,   234,   235,   236,
     237,   238,   239,   240,   241,   398,   243,   244,   245,   246,
     247,   248,   249,   250,     0,     0,     0,     0,     0,     0,
       0,     0,   405,   406,   407,   408,   409,   410,   411,   412,
     413,   256,   257,   258,   259,   414,   415,   416,   417,   260,
       0,     0,     0,   418,   419,   420,   421,     0,     0,     0,
       0,     0,   422,     0,   423,   265,   266,   267,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   269,    27,
     424,   270,     0,   425,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     284,   426,   427,   428,   285,     0,     0,     0,     0,     0,
     287,   288,   289,   429,   290,   291,   292,   430,     0,   431,
     124,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   293,   399,     0,
       0,     0,     0,     0,   295,     0,     0,     0,     0,   374,
       0,     0,     0,  1865,     0,     0,   298,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1213,     0,     0,     0,     0,     0,     0,     0,     0,   284,
     426,   427,   428,   285,     0,     0,     0,     0,     0,   287,
     288,   289,   429,   290,   291,   292,   430,     0,   431,   124,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   293,   399,     0,     0,
       0,     0,     0,   295,   220,   176,     0,     0,   374,     0,
       0,   221,   222,   223,     0,   298,   224,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   241,   398,   243,   244,   245,   246,   247,
     248,   249,   250,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     256,   257,   258,   259,     0,     0,     0,     0,   260,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   265,   266,   267,     0,     0,     0,
       0,     0,     0,     0,   220,   176,     0,   269,    27,     0,
     270,   221,   222,   223,     0,     0,   224,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   241,   398,   243,   244,   245,   246,   247,
     248,   249,   250,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     256,   257,   258,   259,     0,     0,     0,     0,   260,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   265,   266,   267,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   269,    27,     0,
     270,   614,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   728,   628,   629,   630,   631,     0,
       0,     0,     0,   632,     0,     0,     0,     0,   284,     0,
       0,     0,   285,     0,  1214,     0,     0,     0,   287,   288,
     289,     0,   290,   291,   292,     0,     0,     0,   124,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   293,   399,     0,     0,     0,
       0,     0,   295,     0,     0,     0,     0,   374,     0,     0,
       0,   657,     0,     0,   298,     0,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     0,     0,     0,   632,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   284,  1215,
       0,     0,   285,     0,     0,     0,     0,     0,   287,   288,
     289,     0,   290,   291,   292,     0,     0,     0,   124,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   675,   676,     0,     0,     0,
       0,     0,   295,     0,     0,     0,     0,   677,   220,   176,
       0,   342,     0,   922,   298,   221,   222,   223,     0,     0,
     224,   225,   226,   227,   228,   229,   230,   231,   232,   233,
     234,   235,   236,   237,   238,   239,   240,   241,   398,   243,
     244,   245,   246,   247,   248,   249,   250,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   256,   257,   258,   259,     0,     0,
       0,     0,   260,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   265,   266,
     267,     0,     0,     0,     0,     0,     0,     0,   220,   176,
       0,   269,    27,     0,   270,   221,   222,   223,     0,     0,
     224,   225,   226,   227,   228,   229,   230,   231,   232,   233,
     234,   235,   236,   237,   238,   239,   240,   241,   398,   243,
     244,   245,   246,   247,   248,   249,   250,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   256,   257,   258,   259,     0,     0,
       0,     0,   260,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   265,   266,
     267,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   269,    27,     0,   270,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   728,   628,
     629,   630,   631,     0,     0,     0,     0,   632,     0,     0,
       0,     0,   284,     0,     0,     0,   285,     0,  1220,     0,
       0,     0,   287,   288,   289,     0,   290,   291,   292,     0,
       0,     0,   124,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   293,
     399,     0,     0,     0,     0,     0,   295,     0,     0,     0,
       0,   374,     0,     0,     0,     0,     0,     0,   298,     0,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   728,   628,   629,   630,   631,     0,     0,
       0,     0,   632,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   284,  1221,     0,     0,   285,     0,     0,     0,
       0,     0,   287,   288,   289,     0,   290,   291,   292,     0,
       0,     0,   124,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   293,
     399,     0,     0,     0,     0,     0,   295,   220,   176,     0,
    1396,   374,  1147,     0,   221,   222,   223,     0,   298,   224,
     225,   226,   227,   228,   229,   230,   231,   232,   233,   234,
     235,   236,   237,   238,   239,   240,   241,   398,   243,   244,
     245,   246,   247,   248,   249,   250,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   256,   257,   258,   259,     0,     0,     0,
       0,   260,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   265,   266,   267,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     269,    27,     0,   270,   220,   176,     0,  1573,     0,     0,
       0,   221,   222,   223,     0,     0,   224,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   241,   398,   243,   244,   245,   246,   247,
     248,   249,   250,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     256,   257,   258,   259,     0,     0,     0,     0,   260,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   265,   266,   267,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   269,    27,     0,
     270,   614,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   728,   628,   629,   630,   631,     0,
       0,   284,     0,   632,     0,   285,     0,     0,     0,     0,
       0,   287,   288,   289,  1223,   290,   291,   292,     0,     0,
       0,   124,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   293,   399,
       0,     0,     0,     0,     0,   295,     0,     0,     0,     0,
     374,     0,     0,     0,     0,     0,     0,   298,   614,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   728,   628,   629,   630,   631,     0,     0,     0,     0,
     632,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1346,     0,     0,     0,     0,     0,     0,   284,     0,
       0,     0,   285,     0,     0,     0,     0,     0,   287,   288,
     289,     0,   290,   291,   292,     0,     0,     0,   124,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   293,   399,     0,     0,     0,
       0,     0,   295,   220,   176,     0,  1633,   374,     0,     0,
     221,   222,   223,     0,   298,   224,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   398,   243,   244,   245,   246,   247,   248,
     249,   250,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   256,
     257,   258,   259,     0,     0,     0,     0,   260,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   265,   266,   267,     0,     0,     0,     0,
       0,     0,     0,   220,   176,     0,   269,    27,     0,   270,
     221,   222,   223,     0,     0,   224,   225,   226,   227,   228,
     229,   230,   231,   232,   233,   234,   235,   236,   237,   238,
     239,   240,   241,   398,   243,   244,   245,   246,   247,   248,
     249,   250,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   256,
     257,   258,   259,     0,     0,     0,     0,   260,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   265,   266,   267,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   269,    27,     0,   270,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   728,   628,   629,   630,   631,     0,     0,
       0,     0,   632,     0,     0,     0,     0,   284,     0,     0,
       0,   285,     0,  1372,     0,     0,     0,   287,   288,   289,
       0,   290,   291,   292,     0,     0,     0,   124,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   293,   399,     0,     0,     0,     0,
       0,   295,     0,     0,     0,     0,   374,     0,     0,     0,
       0,     0,     0,   298,     0,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   728,   628,
     629,   630,   631,     0,     0,     0,     0,   632,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   284,  1455,     0,
       0,   285,     0,     0,     0,     0,     0,   287,   288,   289,
       0,   290,   291,   292,     0,     0,     0,   124,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   293,   399,     0,     0,     0,     0,
       0,   295,   220,   176,     0,     0,   374,  1688,     0,   221,
     222,   223,     0,   298,   224,   225,   226,   227,   228,   229,
     230,   231,   232,   233,   234,   235,   236,   237,   238,   239,
     240,   241,   398,   243,   244,   245,   246,   247,   248,   249,
     250,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   256,   257,
     258,   259,     0,     0,     0,     0,   260,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   265,   266,   267,     0,     0,     0,     0,     0,
       0,     0,   220,   176,     0,   269,    27,     0,   270,   221,
     222,   223,     0,     0,   224,   225,   226,   227,   228,   229,
     230,   231,   232,   233,   234,   235,   236,   237,   238,   239,
     240,   241,   398,   243,   244,   245,   246,   247,   248,   249,
     250,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   256,   257,
     258,   259,     0,     0,     0,     0,   260,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   265,   266,   267,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   269,    27,     0,   270,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,     0,     0,     0,
       0,   632,     0,     0,     0,     0,   284,     0,     0,     0,
     285,     0,  1460,     0,     0,     0,   287,   288,   289,     0,
     290,   291,   292,     0,     0,     0,   124,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   293,   399,     0,     0,     0,     0,     0,
     295,     0,     0,     0,     0,   374,  2035,     0,     0,     0,
       0,     0,   298,     0,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,     0,     0,     0,     0,   632,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   284,  1566,     0,     0,
     285,     0,     0,     0,     0,     0,   287,   288,   289,     0,
     290,   291,   292,     0,     0,     0,   124,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   293,   399,     0,     0,     0,     0,     0,
     295,     0,     0,     0,     0,   374,   220,   176,     0,  2098,
       0,     0,   298,   221,   222,   223,     0,     0,   224,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   398,   243,   244,   245,
     246,   247,   248,   249,   250,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   176,   404,     0,
       0,     0,   256,   257,   258,   259,     0,     0,     0,     0,
     260,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   265,   266,   267,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   269,
      27,     0,   270,   405,   406,   407,   408,   409,   410,   411,
     412,   413,     0,     0,     0,     0,   414,   415,   416,   417,
       0,     0,     0,     0,   418,   419,   420,   421,     0,     0,
       0,     0,     0,   422,     0,   423,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   424,     0,     0,   425,     0,     0,     0,   182,     0,
       0,   183,     0,     0,   184,     0,   185,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    48,     0,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,     0,   459,     7,
       8,   632,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1567,     0,     0,     0,     0,     0,     0,     0,
     284,     0,     0,     0,   285,     0,     0,     0,     0,     0,
     287,   288,   289,     0,   290,   291,   292,     0,     0,     0,
     124,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   293,   399,     0,
       0,     7,     8,     0,   295,     0,     0,     0,     0,   374,
       0,   426,   427,   428,     0,     0,   298,     0,     0,     0,
       0,     0,     0,   429,     0,     0,     0,   430,     0,   431,
     124,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,     0,     0,     0,    45,    46,    47,
      48,     0,     0,     0,     0,    50,     0,     0,     0,     0,
     789,     0,   790,  1865,   803,    58,     0,     0,    61,   804,
       0,   805,   806,     0,   807,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    82,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,     0,     7,     8,    45,
      46,    47,    48,     0,     0,     0,     0,    50,     0,     0,
     100,   101,   102,     0,     0,     0,   803,    58,     0,     0,
      61,   804,     0,   805,   806,     0,   807,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    82,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       8,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   100,   101,   102,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1011,     0,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,     0,     0,     0,    45,    46,    47,    48,     0,
       0,     0,     0,    50,     0,     0,     0,     0,     0,     0,
       0,     0,   803,    58,     0,     0,    61,   804,     0,   805,
     806,     0,   807,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1028,
      82,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,     0,     7,     8,    45,    46,    47,
      48,     0,     0,     0,     0,    50,     0,     0,   100,   101,
     102,     0,     0,     0,   803,    58,     0,     0,    61,   804,
       0,   805,   806,     0,   807,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    82,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     7,     8,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     100,   101,   102,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1030,     0,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
       0,     0,     0,    45,    46,    47,    48,     0,     0,     0,
       0,    50,     0,     0,     0,     0,     0,     0,     0,     0,
     803,    58,     0,     0,    61,   804,     0,   805,   806,     0,
     807,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1031,    82,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,     0,     7,     8,    45,    46,    47,    48,     0,
       0,     0,     0,    50,     0,     0,   100,   101,   102,     0,
       0,     0,   803,    58,     0,     0,    61,   804,     0,   805,
     806,     0,   807,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      82,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     7,     8,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   100,   101,
     102,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1085,     0,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,     0,     0,
       0,    45,    46,    47,    48,     0,     0,     0,     0,    50,
       0,     0,     0,     0,     0,     0,     0,     0,   803,    58,
       0,     0,    61,   804,     0,   805,   806,     0,   807,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1087,    82,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
       0,     7,     8,    45,    46,    47,    48,     0,     0,     0,
       0,    50,     0,     0,   100,   101,   102,     0,     0,     0,
     803,    58,     0,     0,    61,   804,     0,   805,   806,     0,
     807,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    82,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     7,     8,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   100,   101,   102,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1298,     0,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,     0,     0,     0,    45,
      46,    47,    48,     0,     0,     0,     0,    50,     0,     0,
       0,     0,     0,     0,     0,     0,   803,    58,     0,     0,
      61,   804,     0,   805,   806,     0,   807,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1300,    82,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,     0,     7,
       8,    45,    46,    47,    48,     0,     0,     0,     0,    50,
       0,     0,   100,   101,   102,     0,     0,     0,   803,    58,
       0,     0,    61,   804,     0,   805,   806,     0,   807,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    82,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     7,     8,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   100,   101,   102,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1301,
       0,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,     0,     0,     0,    45,    46,    47,
      48,     0,     0,     0,     0,    50,     0,     0,     0,     0,
       0,     0,     0,     0,   803,    58,     0,     0,    61,   804,
       0,   805,   806,     0,   807,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1332,    82,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,     0,     7,     8,    45,
      46,    47,    48,     0,     0,     0,     0,    50,     0,     0,
     100,   101,   102,     0,     0,     0,   803,    58,     0,     0,
      61,   804,     0,   805,   806,     0,   807,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    82,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   728,   628,
     629,   630,   631,     0,     0,     0,     0,   632,     0,     0,
       0,     0,   100,   101,   102,     0,     0,     0,  1609,     0,
       0,     0,     0,     0,     0,     0,     0,  1354,     0,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,     0,     0,     0,    45,    46,    47,    48,     0,
       0,     0,     0,    50,     0,     0,     0,     0,     0,     0,
       0,     0,   803,    58,     0,     0,    61,   804,     0,   805,
     806,     0,   807,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1391,
      82,     0,     0,     0,    -4,     1,     0,     0,    -4,     0,
       0,     0,     0,     0,     0,     0,     0,    -4,    -4,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   100,   101,
     102,     0,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,    -4,    -4,    -4,   632,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1741,     0,     0,     0,     0,
       0,     0,    -4,    -4,    -4,     0,     0,     0,     0,    -4,
      -4,     0,     0,     0,     0,    -4,     0,     0,     0,     0,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,     0,    -4,    -4,
       0,    -4,     0,     0,     0,  1564,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,     0,     0,    -4,    -4,    -4,    -4,    -4,     0,
       0,    -4,     0,    -4,     0,    -4,    -4,     0,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,     0,     0,    -4,    -4,    -4,     0,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,    -4,    -4,     0,     0,     0,    -4,    -4,    -4,     0,
       0,     0,    -4,     0,     0,     0,     0,    -4,    -4,    -4,
      -4,     0,     0,    -4,     0,    -4,     0,    -4,    -4,    -4,
      -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,    -4,
      -4,     0,     6,     0,     0,     0,     0,    -4,    -4,    -4,
      -4,     7,     8,     0,     0,     0,     0,     0,     0,    -4,
       0,    -4,    -4,     0,     0,     0,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     9,    10,    11,   632,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1742,
       0,     0,     0,     0,     0,     0,    12,    13,    14,     0,
       0,     0,     0,    15,    16,     0,     0,     0,     0,    17,
       0,     0,     0,     0,    18,    19,    20,    21,    22,    23,
      24,     0,    25,    26,     0,    27,     0,     0,     0,     0,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,     0,     0,    44,    45,
      46,    47,    48,     0,     0,    49,     0,    50,     0,    51,
      52,     0,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,     0,     0,    67,    68,
      69,     0,    70,    71,    72,    73,    74,    75,    76,    77,
      78,    79,    80,    81,    82,    83,    84,    85,    86,    87,
      88,    89,    90,    91,    92,    93,    94,     0,     0,     0,
      95,    96,    97,     0,     0,     0,    98,     0,     0,     0,
       0,    99,   100,   101,   102,   176,   404,   103,     0,   104,
       0,   105,   106,   107,   108,   109,   110,   111,   112,   113,
     114,   115,   116,   117,   118,     0,     0,     0,     0,     0,
       0,   119,   120,   121,   122,     0,     0,     0,     0,     0,
       0,     0,     0,   123,     0,   124,   125,     0,     0,     0,
       0,   405,   406,   407,   408,   409,   410,   411,   412,   413,
       0,     0,     0,     0,   414,   415,   416,   417,     0,     0,
     404,     0,   418,   419,   420,   421,     7,     8,     0,     0,
       0,   422,     0,   423,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   424,
       0,     0,   425,     0,     0,     0,   182,     0,     0,   183,
       0,     0,   184,     0,   185,   405,   406,   407,   408,   409,
     410,   411,   412,   413,     0,    48,     0,     0,   414,   415,
     416,   417,     0,     0,     0,     0,   418,   419,   420,   421,
       0,     0,     0,     0,     0,   422,   459,   423,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   424,     0,     0,   425,     0,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,     0,     0,     0,    45,    46,    47,    48,     0,     0,
       0,     0,    50,     0,     0,     0,     0,     0,     0,     0,
       0,   803,    58,     0,     0,    61,   804,     0,   805,   806,
       0,   807,     7,     8,     0,  1093,     0,     0,     0,   426,
     427,   428,     0,     0,     0,     0,     0,     0,     0,    82,
       0,   429,     0,  1094,     0,   430,     0,   431,   124,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,   100,   101,   102,
       0,   632,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1743,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   426,   427,   428,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   429,     0,     0,     0,   430,
       0,   431,     0,     0,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,     0,     0,     0,
      45,    46,    47,    48,     0,     0,     0,     0,    50,     0,
       0,     0,     0,     0,     0,     0,     0,   803,    58,     0,
       0,    61,   804,     0,   805,   806,     0,   807,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    82,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     0,     0,     0,   632,     0,
       0,     0,     0,   100,   101,   102,     0,     0,     0,  1894,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   728,   628,   629,   630,   631,     0,     0,
       0,     0,   632,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2021,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,     0,     0,     0,     0,   632,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2022,   614,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   728,   628,   629,   630,   631,     0,     0,     0,     0,
     632,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2056,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2132,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     0,     0,     0,   632,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2147,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   728,   628,   629,   630,   631,     0,     0,
       0,     0,   632,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2149,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,     0,     0,     0,     0,   632,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2189,   614,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   728,   628,   629,   630,   631,     0,     0,     0,     0,
     632,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2190,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2204,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     0,     0,     0,   632,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2236,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   728,   628,   629,   630,   631,     0,     0,
       0,     0,   632,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2257,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,     0,     0,     0,     0,   632,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2262,   614,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   728,   628,   629,   630,   631,     0,     0,     0,     0,
     632,     0,     0,     0,     0,     0,  1128,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,     0,     0,     0,     0,  1187,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     0,     0,     0,   632,     0,
       0,     0,     0,     0,  1236,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   728,   628,
     629,   630,   631,     0,     0,     0,     0,   632,     0,     0,
       0,     0,     0,  1237,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,     0,     0,     0,     0,   632,     0,     0,     0,
       0,     0,  1290,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,     0,     0,     0,     0,   632,     0,     0,     0,     0,
       0,  1330,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,     0,     0,     0,     0,
    1341,   614,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   728,   628,   629,   630,   631,     0,
       0,     0,     0,   632,     0,     0,     0,     0,     0,  1402,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   728,   628,   629,   630,   631,     0,     0,
       0,     0,   632,     0,     0,     0,     0,     0,  1422,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,     0,     0,     0,
       0,   632,     0,     0,     0,     0,     0,  1458,   614,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   728,   628,   629,   630,   631,     0,     0,     0,     0,
     632,     0,     0,     0,     0,     0,  1510,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,     0,     0,     0,     0,  1511,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     0,     0,     0,   632,     0,
       0,     0,     0,     0,  1512,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   728,   628,
     629,   630,   631,     0,     0,     0,     0,   632,     0,     0,
       0,     0,     0,  1515,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,     0,     0,     0,     0,   632,     0,     0,     0,
       0,     0,  1516,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,     0,     0,     0,     0,   632,     0,     0,     0,     0,
       0,  1517,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,     0,     0,     0,     0,
    1519,   614,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   728,   628,   629,   630,   631,     0,
       0,     0,     0,   632,     0,     0,     0,     0,     0,  1522,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   728,   628,   629,   630,   631,     0,     0,
       0,     0,   632,     0,     0,     0,     0,     0,  1568,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,     0,     0,     0,
       0,   632,     0,     0,     0,     0,     0,  1639,   614,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   728,   628,   629,   630,   631,     0,     0,     0,     0,
     632,     0,     0,     0,     0,     0,  1752,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,     0,     0,     0,     0,  1812,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     0,     0,     0,   632,     0,
       0,     0,     0,     0,  1813,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   728,   628,
     629,   630,   631,     0,     0,     0,     0,   632,     0,     0,
       0,     0,     0,  1952,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,     0,     0,     0,     0,   632,     0,     0,     0,
       0,     0,  1961,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,     0,     0,     0,     0,   632,     0,     0,     0,     0,
       0,  1967,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,     0,     0,     0,     0,
    2001,   614,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   728,   628,   629,   630,   631,     0,
       0,     0,     0,   632,     0,     0,     0,     0,     0,  2036,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   728,   628,   629,   630,   631,     0,     0,
       0,     0,   632,     0,     0,     0,     0,     0,  2081,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,     0,     0,     0,
       0,   632,     0,     0,     0,     0,     0,  2082,   614,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   728,   628,   629,   630,   631,     0,     0,     0,     0,
     632,     0,     0,     0,     0,     0,  2094,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,     0,     0,     0,     0,  2109,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     0,     0,     0,   632,     0,
       0,     0,     0,     0,  2133,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   728,   628,
     629,   630,   631,     0,     0,     0,     0,   632,     0,     0,
       0,     0,     0,  2148,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,     0,     0,     0,     0,   632,     0,     0,     0,
       0,     0,  2174,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,     0,     0,     0,     0,   632,     0,     0,     0,     0,
       0,  2177,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,     0,     0,     0,     0,
    2178,   614,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   728,   628,   629,   630,   631,     0,
       0,     0,     0,   632,     0,     0,     0,     0,     0,  2203,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   728,   628,   629,   630,   631,     0,     0,
       0,     0,   632,     0,     0,     0,     0,     0,  2207,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,     0,     0,     0,
       0,   632,     0,     0,     0,     0,     0,  2223,   614,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   728,   628,   629,   630,   631,     0,     0,     0,     0,
     632,     0,     0,     0,     0,     0,  2224,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,     0,     0,     0,     0,  2241,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     0,     0,     0,   632,     0,
       0,     0,     0,     0,  2242,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   728,   628,
     629,   630,   631,     0,     0,     0,     0,   632,     0,     0,
       0,     0,     0,  2250,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,     0,     0,     0,     0,   632,     0,     0,     0,
       0,     0,  2274,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,     0,     0,     0,     0,   632,     0,     0,     0,     0,
       0,  2299,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,     0,     0,     0,     0,
    2300,   614,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   728,   628,   629,   630,   631,     0,
       0,     0,     0,   632,     0,     0,     0,     0,   765,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,     0,     0,     0,
       0,   632,     0,     0,     0,     0,   995,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,     0,     0,     0,  2074,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   728,   628,
     629,   630,   631,     0,     0,     0,     0,   632,     0,   789,
       0,   790,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,     0,     0,  1059,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,     0,     0,     0,
       0,   632,     0,     0,     0,  1104,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     0,     0,     0,   632,     0,
       0,     0,  1268,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,     0,     0,     0,     0,   632,     0,     0,     0,  1331,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   728,   628,   629,   630,   631,     0,     0,
       0,     0,   632,     0,     0,     0,  1333,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,     0,     0,  1344,   614,   615,   616,   617,   618,   619,
     620,   621,   622,   623,   624,   625,   626,   728,   628,   629,
     630,   631,     0,     0,     0,     0,   632,     0,     0,     0,
    1345,   614,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   728,   628,   629,   630,   631,     0,
       0,     0,     0,   632,     0,     0,     0,  1437,   614,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   728,   628,   629,   630,   631,     0,     0,     0,     0,
     632,     0,     0,     0,  1451,   614,   615,   616,   617,   618,
     619,   620,   621,   622,   623,   624,   625,   626,   728,   628,
     629,   630,   631,     0,     0,     0,     0,   632,     0,     0,
       0,  1668,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,     0,     0,  1768,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   728,   628,   629,   630,   631,     0,     0,     0,
       0,   632,     0,     0,     0,  1817,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   728,
     628,   629,   630,   631,     0,     0,     0,     0,   632,     0,
       0,     0,  2013,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   728,   628,   629,   630,
     631,     0,     0,     0,     0,   632,     0,     0,     0,  2064,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   728,   628,   629,   630,   631,     0,     0,
       0,     0,   632,     0,     0,     0,  2083,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,   844,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,   845,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,   846,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,   848,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,   849,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,   850,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,   852,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,   853,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,   854,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,   855,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,   856,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,   857,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,   858,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,   861,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,   862,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,   863,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,   941,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,   975,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1017,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1036,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1044,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1046,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1047,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1053,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1054,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1092,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1103,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1165,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1169,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1182,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1267,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1277,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1278,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1279,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1289,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1291,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1292,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1329,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1347,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1349,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1390,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1436,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1450,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1669,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1708,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1755,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1767,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1880,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1882,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1886,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1893,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1953,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  1964,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  1984,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  2063,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  2130,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  2131,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  2144,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     728,   628,   629,   630,   631,     0,     0,     0,     0,   632,
       0,  2256,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   728,   628,   629,   630,   631,
       0,     0,     0,     0,   632,     0,  2282
};

static const yytype_int16 yycheck[] =
{
       3,   335,   164,     3,   786,    65,   672,   673,    98,  1526,
     792,  1848,     4,  1850,    27,   150,   648,     4,     4,     4,
     168,   169,     6,  1318,    27,     6,     6,     4,     6,    71,
      72,     6,    74,     4,     4,     7,     5,     4,  2071,  2039,
     111,     5,     5,     5,     4,  1837,     6,    68,     6,     6,
     111,     6,   111,     6,    57,     6,     6,   267,   111,     6,
       6,     6,   108,     6,   149,   111,   276,   113,   105,     4,
       4,   469,  2225,     6,     9,     4,     4,     4,   111,     4,
     254,   255,     4,    86,   105,   138,   266,   124,   268,   266,
      93,   268,    26,  2126,     0,    98,   270,    26,   149,   276,
     103,    26,     9,    37,    38,   138,    14,     7,    37,    38,
    1902,   114,    37,    38,   269,  2268,   167,   202,   208,   266,
      97,   276,     9,     9,   254,   255,   177,   217,   179,   180,
     181,   269,     9,     9,   185,   186,   266,   266,   276,   267,
     270,     7,     4,   254,   255,   105,     9,   150,   276,   254,
     255,   151,   155,   156,   157,     4,   254,   255,   114,     6,
     116,   164,   254,   255,    26,   276,   271,   108,   263,   264,
     111,   112,   113,   321,     6,    37,    38,   272,   276,   267,
     114,   115,     7,   124,   276,   114,   115,   271,   276,   114,
     115,     7,   276,   266,   150,   266,   254,   255,  2198,   347,
     203,     7,   262,   263,   264,   208,   270,   266,   266,   212,
     267,   359,   270,     6,   217,   218,   219,   365,   366,   276,
     271,     7,   175,   283,   270,   181,  2259,     7,   318,   319,
     320,   187,   187,   210,   254,   255,   254,   255,   636,   108,
       8,   271,   111,  1760,   113,   237,   276,   214,   267,   254,
     255,   237,   237,   194,     6,   124,   276,   276,   276,  2292,
     237,   268,   352,   353,   354,   270,   237,   237,   267,   249,
     250,   249,   250,   254,   255,     6,   279,   276,   270,   254,
     255,   268,   372,   270,   270,   298,   270,   274,   273,  1584,
     438,   294,   440,   270,   297,   298,   338,   267,   340,   269,
     272,   270,   237,   451,   346,   347,   270,   270,   270,   266,
     313,   314,   270,   270,   317,   318,   319,   320,   266,   270,
     270,  1103,  1104,   270,   270,   270,   329,   270,   263,   264,
     333,   266,   335,   268,   732,   270,   267,   272,   266,   266,
     189,   190,   191,   192,   266,   276,   349,   350,     6,   352,
     353,   354,   201,   985,   203,   204,   205,   206,   207,   266,
       6,   268,   211,   212,     8,   214,   266,   270,   268,   372,
       6,   274,   375,   239,   240,   241,   242,   263,   264,   266,
     266,   268,   268,   269,     4,   272,   272,   263,   264,   266,
     266,   268,   268,  2230,     6,   272,   272,   263,   264,   170,
     263,   264,   800,   266,   268,   268,   272,   254,   255,   272,
     254,   255,   574,   271,   239,   240,   241,   242,   276,   817,
     263,   264,   271,   239,   240,   241,   242,   108,   199,   827,
     111,   579,   276,   239,   240,   241,   242,     6,   263,   264,
     443,   271,   445,   124,   215,   216,   276,   263,   264,   254,
     255,   454,   455,   239,   240,   241,   242,   263,   264,   239,
     240,   241,   242,   263,   264,   270,   266,   470,   268,   266,
     270,     6,   254,   255,   477,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   149,   276,   254,   255,   265,   254,   255,
     503,   591,   458,   271,   108,   254,   255,   111,   259,   260,
     267,   167,   269,   661,   265,   663,   664,   276,  1184,   276,
     276,   177,   267,   179,   180,   181,   529,   276,   266,   185,
     186,   276,   680,   267,   154,   155,   156,   157,   266,   159,
     160,   271,   276,   691,  2061,   943,   276,   105,   267,   169,
     108,   554,   266,   111,   174,   113,   105,   276,   271,   108,
     563,   564,   111,   276,   266,   568,   124,   570,   571,   572,
     573,   574,   720,   266,   736,   124,   108,   271,   581,   111,
     271,   267,   276,   269,   597,   276,   599,   590,   591,   592,
     276,   594,   595,   596,   597,   111,   599,   113,   601,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   765,   263,   264,
     267,   265,   269,   270,   627,   270,   267,   271,   670,   671,
     633,   272,     6,     7,   676,   254,   255,   256,   257,   258,
     259,   260,   598,   271,   154,   155,   265,   270,   276,   159,
     266,   786,   268,   656,   657,   266,   272,  1323,  1324,   270,
     276,   256,   257,   258,   259,   260,    13,    14,   266,   266,
     265,   268,   672,   673,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   128,   267,   697,   269,   265,   700,   701,   266,
     263,   264,   276,   266,   707,   268,   266,  1105,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   729,   272,   266,   274,
     265,   734,   735,   736,   737,   738,   739,   740,   741,   742,
     753,   744,   745,   746,   747,   748,   806,   750,   751,   752,
     753,   754,   263,   264,   757,   266,   111,   268,   105,   106,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     117,  1553,   775,   271,   121,   122,   123,   124,   276,   266,
       4,   267,   129,   269,   154,   155,   254,   255,   791,   159,
     276,   138,   139,   749,   797,   142,   143,   266,   145,   146,
     266,   148,    26,   266,   271,     4,   267,   271,   269,   276,
     813,   814,   276,    37,    38,   276,   819,   266,   821,   166,
     271,   824,   825,   271,     8,   276,     6,    26,   276,   271,
     271,   834,     6,   836,   276,   276,   271,   972,    37,    38,
     271,   276,   266,   270,   268,   276,   270,   194,   195,   196,
     113,   999,   271,  1251,   271,  1253,   271,   276,   271,   276,
     271,   276,  1644,   276,   867,   276,   869,   266,  1266,   271,
     271,   271,  1654,   271,   276,   276,   276,   271,   276,   271,
       3,   271,   276,   271,   276,   266,   276,   843,   276,   271,
     114,   115,   271,   271,   276,   271,   271,   276,   276,  1297,
     276,   276,   905,   271,   271,   271,    29,   266,   276,   276,
     276,   270,   915,   271,   271,   114,   115,   271,   276,   276,
     271,   271,   276,  1058,   271,   276,   276,   930,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,    64,   945,   271,   271,   265,   111,   271,   276,   276,
     271,     8,   276,   272,   270,   276,   271,   276,   961,  1357,
    1002,   276,  1360,  1361,   267,   270,   269,  1009,  1103,  1104,
     973,  1013,   271,   271,   930,   199,   200,   276,   276,   982,
     123,   271,   125,   266,   271,  1120,   276,  1385,     6,   276,
     108,   267,   995,   269,   270,   266,   119,   268,   270,   266,
     199,   200,   266,     4,   268,     6,   123,   111,   125,   270,
    1408,   270,   270,   108,   270,   108,     4,   111,     4,   111,
       4,     4,   266,   266,    57,   266,     6,   150,   268,   266,
     986,     6,   155,   156,   157,   268,   270,  1435,     6,     6,
       6,   164,     6,     6,     6,   274,     6,   270,   274,   266,
       9,  1449,   266,   266,   266,   266,   266,   266,  1456,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   270,  1412,   270,
     203,   265,   202,   267,   270,   269,   202,   202,   111,   138,
     266,   266,   202,   266,   266,  1098,   219,   266,   266,   270,
     266,     4,     6,  1106,   266,     6,   270,   270,     6,   270,
     270,  1114,   270,   268,   270,     7,   270,   270,   270,   270,
    1162,   268,   268,   268,  1127,  1791,  1792,     6,     6,  1132,
     266,   266,  1267,  1268,   202,   266,   270,   266,   261,   266,
     266,   266,   266,     6,     6,     6,   268,     6,     8,   270,
       8,  1107,   266,     7,     6,     6,   100,   270,   281,   282,
    1163,  1164,   270,  1166,  1167,  1168,   271,  1170,  1171,  1172,
    1173,  1174,  1175,  1176,   270,  1178,  1179,  1180,   276,   270,
       7,     6,     6,   267,  1184,   218,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   276,   270,   270,   270,   265,   270,
     267,   270,   270,   265,   270,   270,   270,   270,    68,     8,
       7,   272,  1225,  1226,  1227,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,     7,   266,     6,   279,   265,   267,   270,
       7,     6,   199,     7,     6,  1258,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,  1274,  1275,  1276,     6,   265,   271,   270,   267,   271,
     271,     6,   269,     7,   317,   270,     6,   268,   266,     6,
     272,   270,     6,     6,   270,     6,   329,     6,   267,     7,
     333,  1436,  1437,   268,     7,     7,     7,     7,     7,     7,
       7,     7,     7,  1647,     7,     7,     7,     7,     7,     7,
     443,     6,  1325,  1323,  1324,   267,   269,   276,   276,   270,
     276,   271,   267,     7,   271,     7,   459,   276,   272,   270,
     270,     4,     6,   272,   271,  1348,   271,  1350,  1351,   149,
     270,   270,     7,     6,   272,     7,     7,     7,   481,   272,
    1363,   267,   267,     9,   276,  1368,   276,   276,   267,  1372,
     202,     7,   269,   496,   497,   170,     6,   271,  1381,   274,
    1383,   270,     6,  1386,     6,    50,   272,   270,    50,   266,
     266,   272,   266,     7,   266,   270,  1399,     7,     7,   272,
     202,   267,     7,     7,     7,   276,     6,     6,   276,  1412,
     267,  2077,     7,     7,     7,     7,     7,     4,     6,   105,
       6,   454,   455,   270,   270,   266,   270,     6,     6,   111,
       7,     7,     6,     6,  1437,     7,     7,   470,     4,  1442,
     273,  1444,   276,     6,   267,   568,   276,   570,   270,   572,
     573,   574,   270,   270,     6,   271,  1854,     6,   268,     7,
    1463,     6,     6,     6,   270,   266,     6,   266,   271,     6,
       6,   594,   595,  1476,   272,     6,     6,  1480,   269,     6,
     276,     6,     6,   142,  1632,     6,  1442,     6,  1636,     6,
       6,     6,     6,  1655,  1656,     6,     6,     6,     6,     6,
       6,     5,   271,   129,   267,  1461,     6,  1463,   129,  1644,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   649,   129,  1862,   202,
     265,   267,     6,     6,     4,     6,   270,   270,   571,     7,
       6,  1583,     7,  1546,  1547,  1548,     6,   270,   270,   270,
     268,   270,  1555,  1556,  1557,   678,   271,   590,     6,   592,
     149,   271,     6,     6,   271,  1521,   270,   198,     6,     6,
     276,   694,     7,  1576,     6,   698,   699,     6,     6,     6,
       4,     7,   276,   270,   267,     6,     6,  1590,   266,   270,
       6,   266,   276,   272,   270,   266,   276,     6,   149,     6,
    1603,   271,  1605,     5,   109,     6,     6,   276,   111,   270,
     270,   734,   735,   736,   737,   738,   739,   740,   741,   742,
     267,   744,   745,   746,   747,   270,   270,   750,   751,   752,
     270,  1766,     6,   276,     6,     6,   149,   760,   276,     6,
     763,     6,     6,   276,  1647,     6,   769,   149,   267,     6,
       6,   276,  1655,  1656,   270,   270,     6,     6,  1661,     6,
       6,     6,     6,   270,     7,   153,     6,     5,     7,  1711,
       6,     6,  1628,   270,   270,     6,     6,  1680,     6,     6,
     270,     6,   805,   267,   807,   270,     6,   270,   270,   270,
    1693,   271,     6,   149,     7,  1698,   271,     6,   197,     6,
     270,   824,   270,  1865,   271,   267,   271,   271,     6,     6,
       6,   272,   270,   836,     6,     6,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,     6,   267,   271,  1693,   265,     6,
       6,   270,   775,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   200,     6,     6,     6,   265,     6,     6,     6,   270,
     266,     6,   267,   271,   271,  1778,   270,   270,   270,  2113,
    1783,  1784,   150,   270,  1787,   271,   270,   155,   156,   157,
     267,  1791,  1792,     6,     6,   271,   271,     6,     6,   271,
       6,   270,     6,     6,   271,     6,   270,   270,  1811,     6,
       6,  1448,  2232,  1513,  1706,  2040,  1998,     3,  1475,  1822,
    1774,    13,    14,   500,  1116,     3,   588,  1012,     3,  1832,
       3,  1787,  1835,  2073,  1625,   203,     3,  1442,  1855,  1837,
      -1,  1656,    -1,    -1,    -1,    -1,    -1,   824,  1851,    -1,
      -1,   219,  1855,    -1,    -1,    -1,    -1,    -1,    -1,  1862,
      -1,  1864,  1865,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1830,   998,    -1,  1000,  1001,    -1,
      -1,  1837,  1838,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     149,  1014,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1902,
    1856,    -1,    -1,  1026,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   945,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,    -1,  1050,    -1,   121,
     122,   123,   124,  1936,  1937,    -1,    -1,   129,    -1,    -1,
      -1,    -1,  2090,    -1,    -1,    -1,   138,   139,    -1,   982,
     142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,
    1963,    -1,    -1,    -1,     4,     5,  1089,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   166,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1986,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   194,   195,   196,    -1,   265,    -1,    -1,  1132,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    -1,
      -1,  2024,    -1,    63,    64,    65,    66,    -1,    -1,    -1,
      -1,    71,    72,    73,    74,  2183,    -1,    -1,  2041,    -1,
      80,    -1,    82,  2046,  2000,    -1,  2049,  2050,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    98,    -1,
      -1,   101,    -1,    -1,    -1,  1098,    -1,    -1,  2071,    -1,
      -1,  2074,    -1,    -1,    -1,   443,    -1,  2077,  2226,   271,
      -1,  1114,     6,    -1,  2087,    -1,    -1,    -1,    -1,  2045,
      -1,    -1,    -1,    -1,    -1,  2098,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1226,  1227,    -1,    -1,    -1,    -1,    -1,
    2113,    -1,    -1,    -1,    -1,    -1,  2158,    -1,    -1,    -1,
    2162,    -1,    -1,  2126,    -1,    -1,    -1,    -1,    -1,    -1,
    1163,  1164,    -1,  1166,  1167,  1168,    -1,  1170,  1171,  1172,
    1173,  1174,  1175,  1176,    -1,  1178,  1179,  1180,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2159,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     6,    -1,    -1,    -1,    -1,  2211,
      -1,    -1,    -1,  2215,    -1,    -1,  1299,    -1,   218,   219,
     220,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     230,    -1,  1225,    -1,   234,    -1,   236,   237,    -1,    -1,
     568,    -1,   570,    -1,   572,   573,  2209,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2264,  2265,    -1,  1258,   594,   595,    -1,    -1,
      -1,    -1,     6,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1274,    -1,  2199,    -1,  1368,    -1,    -1,    -1,  1372,
      -1,    -1,    -1,    -1,    -1,    -1,  2259,    -1,  1381,    -1,
    1383,    -1,   212,  1386,    -1,    -1,    -1,    -1,    -1,    -1,
    1393,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2281,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2292,
      -1,    -1,  1325,  2296,  2297,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2309,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1437,  1348,    -1,  1350,  1351,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,    -1,    -1,    -1,
      -1,   265,    -1,     6,   294,    -1,    -1,   297,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   313,   314,    -1,  1399,   735,    -1,   737,
     738,   739,   740,   741,   742,    -1,   744,   745,   746,   747,
      -1,    -1,   750,   751,   752,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   349,
     350,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,    -1,
      -1,    -1,    -1,   265,    -1,   375,    -1,    -1,    -1,    -1,
    1463,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1476,    -1,    -1,    -1,  1480,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   824,    -1,     4,     5,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   836,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,    -1,    -1,    -1,
      -1,   265,    -1,    -1,    -1,   445,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    50,    51,    52,    53,    54,    55,
      56,    57,    58,  1546,  1547,  1548,    -1,    63,    64,    65,
      66,    -1,  1555,  1556,  1557,    71,    72,    73,    74,    -1,
      -1,    -1,  1655,  1656,    80,    -1,    82,    -1,    -1,    -1,
      -1,    -1,    -1,  1576,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    98,    -1,    -1,   101,    -1,  1680,    -1,   105,
      -1,    -1,   108,    -1,    -1,   111,    -1,   113,    -1,    -1,
    1603,    -1,  1605,    -1,    -1,    -1,    -1,    -1,   124,   529,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,    -1,   145,
      -1,    -1,   265,    -1,   554,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   563,   564,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1661,    -1,
      -1,    -1,    -1,    -1,    -1,     6,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   596,    -1,    -1,    -1,
      -1,   601,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1693,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   218,   219,   220,    -1,    -1,   627,    -1,    -1,
      -1,    -1,    -1,    -1,   230,    -1,    -1,    -1,   234,    -1,
     236,   237,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   656,   657,    -1,  1832,
      -1,    -1,  1835,    -1,    -1,    -1,    -1,   263,   264,    -1,
      -1,    -1,    -1,    -1,   270,  1848,   272,  1850,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1865,    -1,    -1,  1778,    -1,   697,    -1,    -1,
     700,   701,     4,     5,  1787,    -1,    -1,   707,    -1,    -1,
      -1,    -1,    -1,    -1,  1132,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1902,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1822,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    50,    51,
      52,    53,    54,    55,    56,    57,    58,   757,    -1,    -1,
      -1,    63,    64,    65,    66,    -1,    -1,    -1,  1851,    71,
      72,    73,    74,    -1,    -1,    -1,    -1,    -1,    80,    -1,
      82,  1864,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   791,    -1,    -1,    -1,    -1,    98,    -1,    -1,   101,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   110,  1226,  1227,
      -1,    -1,    -1,   813,    -1,    -1,    -1,    -1,    -1,   819,
     123,   821,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,    -1,   150,    -1,    -1,
      -1,   154,    -1,    -1,    -1,    -1,   159,    -1,    -1,    -1,
      -1,    -1,    -1,   166,    -1,    -1,   169,   867,    -1,   869,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1963,    -1,    -1,    -1,    -1,   188,   189,   190,    -1,   192,
     193,   194,    -1,   196,   197,   198,   199,   200,   201,   202,
      -1,   204,   205,   206,   207,   905,    -1,    -1,    -1,   212,
      -1,    -1,    -1,    -1,    -1,   915,   218,   219,   220,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   230,    -1,
     930,    -1,   234,    -1,   236,    -1,    -1,    -1,    -1,    -1,
      -1,  2024,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1368,    -1,    -1,    -1,  1372,    -1,    -1,    -1,  2041,    -1,
      -1,   961,    -1,  1381,    -1,  1383,    -1,    -1,  1386,    -1,
      -1,    -1,    -1,   973,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2071,    -1,
     293,   294,   295,   296,   297,   995,    -1,    -1,    -1,    -1,
    2173,    -1,    -1,    -1,  2087,    -1,    -1,    -1,    -1,   312,
     313,   314,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1437,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   331,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   341,   342,
      -1,    -1,    -1,  2126,   347,    -1,   349,   350,   351,    -1,
      -1,    -1,    -1,    -1,   212,    -1,    -1,  2230,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   374,   375,    -1,    -1,    -1,  2159,    -1,    -1,    -1,
    2253,    -1,   385,    -1,   387,   388,    -1,   390,    -1,    -1,
      -1,   394,   395,   396,    -1,    -1,   399,    -1,    -1,    -1,
     403,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2281,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2296,  2297,    -1,    -1,  1127,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2309,    -1,    -1,    -1,
      -1,    -1,   445,    -1,    -1,    -1,    -1,   450,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   313,   314,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   467,   468,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2259,    -1,    -1,   482,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   349,   350,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   505,    -1,    -1,    -1,    -1,   510,    -1,  2292,
      -1,   514,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   528,   529,    -1,    -1,    -1,
     533,    -1,    -1,     6,   537,   538,   539,   540,   541,   542,
     543,   544,   545,   546,   547,   548,   549,   550,   551,   552,
     553,   554,   555,   556,   557,   558,   559,   560,   561,   562,
     563,   564,  1680,   566,   567,    -1,   569,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1275,  1276,   580,    -1,    -1,
     583,   584,    -1,    -1,    -1,    -1,    -1,   445,    -1,    -1,
      -1,    -1,    -1,   596,    -1,    -1,    -1,    -1,   601,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     613,   614,   615,   616,   617,   618,   619,   620,   621,   622,
     623,   624,   625,   626,   627,   628,   629,   630,   631,   632,
       6,   634,   635,    -1,    -1,    -1,    -1,    -1,    -1,   642,
     643,   644,    -1,    -1,    -1,    -1,    -1,    -1,   651,   652,
     653,   654,    -1,   656,   657,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1363,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   675,   676,   677,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   687,   688,    -1,   690,    -1,    -1,
     693,    -1,    -1,    -1,   697,    -1,    -1,   700,   701,   702,
       6,    -1,    -1,   706,   707,   708,   709,   710,    -1,    -1,
     713,    -1,   715,    -1,  1832,    -1,    -1,  1835,    -1,    -1,
      -1,    -1,   725,    -1,    -1,   728,    -1,   730,   731,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     743,    -1,  1442,   601,  1444,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   757,    -1,    -1,    -1,    -1,    -1,
      -1,   764,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   772,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   791,    -1,
     793,     6,   265,    -1,    -1,   798,   799,    -1,   656,   657,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     813,    -1,   815,   816,    -1,    -1,   819,    -1,   821,   822,
      -1,    -1,    -1,   826,    -1,   828,    -1,    -1,   831,    -1,
      -1,    -1,    -1,    -1,   837,    -1,    -1,    -1,   841,   697,
      -1,    -1,   700,   701,    -1,    -1,    -1,    -1,    -1,   707,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   860,    -1,    -1,
      -1,    -1,   865,    -1,   867,    -1,   869,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
    1590,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   757,
      -1,    -1,   905,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   915,   916,   917,   918,    -1,    -1,    -1,    -1,
      -1,    -1,   925,   926,   927,    -1,   929,   930,    -1,    -1,
     933,    -1,    -1,   791,    -1,    -1,    -1,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   813,    -1,    -1,   961,   265,
      -1,   819,    -1,   821,    -1,    -1,    -1,    -1,    -1,    -1,
     973,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   981,    -1,
      -1,    -1,    -1,   986,    -1,    -1,    -1,    -1,    -1,   992,
      -1,    -1,   995,    -1,    -1,    -1,    -1,    -1,  1698,    -1,
    1003,  1004,    -1,    -1,    -1,    -1,  1009,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1018,    -1,    -1,  1021,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,  1049,   905,  1051,  1052,
     265,     6,    -1,    -1,    -1,    -1,    -1,   915,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1074,    -1,    -1,    -1,     6,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1783,  1784,    -1,    -1,    -1,    -1,    -1,
      -1,  1094,    -1,    -1,    -1,    -1,    -1,    -1,  1101,    -1,
      -1,    -1,    -1,   961,    -1,  1108,    -1,    -1,    -1,    -1,
      -1,  1811,    -1,    -1,    -1,   973,    -1,    -1,  1121,  1122,
      -1,    -1,    -1,    -1,  1127,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   995,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1150,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1160,    -1,    -1,
      -1,    -1,    -1,  2281,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2296,  2297,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2309,    -1,    -1,    -1,    -1,    -1,    -1,  1201,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1211,  1212,
    1213,  1214,  1215,    -1,    -1,    -1,    -1,  1220,  1221,    -1,
    1223,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1936,  1937,  1241,    -1,
      -1,    -1,    -1,  1246,  1247,    -1,    -1,    -1,    -1,    -1,
      -1,  1254,  1255,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1263,  1264,   472,    -1,    -1,    -1,  1269,  1270,    -1,  1127,
      -1,    -1,  1275,  1276,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1986,    -1,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,    -1,    -1,  1311,    -1,
     265,    -1,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,  1336,   265,  1338,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1346,    -1,    -1,    -1,    -1,    -1,  2049,
    2050,    -1,    -1,    -1,    -1,  1358,  1359,    -1,    -1,    -1,
    1363,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1371,    -1,
      -1,   581,    -1,    -1,  2074,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1395,    -1,    -1,    -1,    -1,    -1,  2098,    -1,
      -1,    -1,    -1,  1406,    -1,    -1,  1409,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1275,  1276,    -1,
       4,     5,    -1,    -1,    -1,    -1,    -1,    -1,   638,    -1,
      -1,    -1,    -1,    -1,    -1,  1438,    -1,    -1,  1441,  1442,
    1443,  1444,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1452,
      -1,    -1,  1455,    -1,  1457,    -1,    -1,  1460,  1461,    -1,
      -1,  1464,  1465,  1466,    -1,    -1,    50,    51,    52,    53,
      54,    55,    56,    57,    58,    -1,    -1,    -1,    -1,    63,
      64,    65,    66,    -1,    -1,    -1,  1489,    71,    72,    73,
      74,    -1,    -1,    -1,    -1,    -1,    80,    -1,    82,    -1,
      -1,    -1,    -1,    -1,    -1,  1363,    -1,    -1,    -1,  2209,
      -1,    -1,    -1,    -1,    98,    -1,    -1,   101,    -1,    -1,
      -1,   105,    -1,    -1,   108,    -1,    -1,   111,    -1,   113,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1554,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   145,  1565,  1566,  1567,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1575,  1576,    -1,  1578,    -1,    -1,    -1,    -1,
    1583,    -1,    -1,    -1,  1442,    -1,  1444,  1590,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1598,  1599,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  1609,  1610,  1611,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1620,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1630,    -1,    -1,
      -1,    -1,    -1,    -1,   218,   219,   220,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   230,    -1,  1651,    -1,
     234,    -1,   236,   237,    -1,    -1,  1659,  1660,    -1,     6,
      -1,    -1,    -1,    -1,   874,   875,   876,   877,   878,   879,
     880,   881,   882,   883,   884,   885,    -1,   887,   888,   889,
     890,    -1,   892,   893,   894,   895,   270,    -1,  1691,    -1,
      -1,    -1,    -1,    -1,    -1,  1698,    -1,    -1,   908,    -1,
     910,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   921,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   935,   936,    -1,    -1,    -1,
      -1,    -1,  1590,    -1,   944,    -1,    -1,    -1,  1741,  1742,
    1743,    -1,    -1,    -1,    -1,    -1,    -1,     6,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1758,    -1,    -1,    -1,    -1,
    1763,  1764,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1776,    -1,    -1,    -1,    -1,    -1,    -1,
    1783,  1784,  1785,     6,    -1,    -1,    -1,    -1,    -1,    -1,
    1793,  1794,  1795,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1811,    -1,
      -1,  1814,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1826,  1827,    -1,    -1,  1830,    -1,    -1,
    1833,    -1,    -1,    -1,  1837,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1847,    -1,    -1,    -1,    -1,    -1,
    1060,  1061,  1062,    -1,  1857,    -1,  1066,  1067,    -1,     6,
    1070,  1071,  1072,  1073,    -1,  1075,    -1,    -1,  1871,    -1,
    1080,    -1,    -1,  1876,  1877,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1891,    -1,
      -1,  1894,  1895,    -1,    -1,  1898,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    -1,  1919,    -1,   265,    -1,
      -1,    -1,  1925,  1926,  1927,  1783,  1784,    -1,    -1,     6,
      -1,    -1,    -1,  1936,  1937,    -1,    -1,    -1,    -1,    -1,
    1943,  1944,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1159,
      -1,  1161,  1955,  1811,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  1968,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1981,  1982,
      -1,    -1,  1985,  1986,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2021,  2022,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,    -1,    -1,
      -1,  2044,   265,    -1,    -1,    -1,  2049,  2050,  2051,    -1,
      -1,    -1,    -1,  2056,    -1,    -1,    -1,  2060,    -1,    -1,
      -1,    -1,  1272,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2074,    -1,    -1,    -1,    -1,    -1,    -1,  1936,  1937,
      -1,    -1,    -1,    -1,    -1,  2088,  2089,    -1,    -1,    -1,
      -1,    -1,  2095,    -1,    -1,  2098,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,
    2123,    -1,    -1,    -1,    -1,    -1,  2129,    -1,  1986,  2132,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2147,    -1,  2149,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      28,    -1,    30,    -1,  2167,    -1,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,     7,     8,  2189,  2190,   265,    -1,
      -1,  2049,  2050,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2204,    -1,    -1,    -1,    -1,  2209,    -1,  1418,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2074,    -1,    -1,  2222,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2232,
      -1,    -1,    -1,  2236,    -1,    -1,    -1,    -1,    -1,    -1,
    2098,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1462,    -1,  2257,    -1,    -1,    -1,    -1,  2262,
      -1,    -1,    -1,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,    -1,   150,  2286,  2287,   265,  1496,  1497,  1498,  1499,
    1500,  1501,  1502,    -1,    -1,    -1,   276,  1507,  1508,    -1,
      -1,    -1,    -1,    -1,  1514,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1524,    -1,    -1,    -1,  1528,    -1,
      -1,  1531,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1542,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,  2209,    -1,    -1,    -1,   265,    -1,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   241,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,    -1,
     258,   259,    -1,    -1,    -1,    -1,    -1,    -1,     7,    -1,
      -1,   269,   270,    -1,    -1,    -1,  1616,    -1,  1618,    -1,
      -1,    -1,  1622,    -1,  1624,    -1,    -1,   285,   286,    -1,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,    -1,    -1,
       3,     4,   265,     6,    -1,  1655,    -1,    10,    11,    12,
      -1,    -1,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    -1,
      13,    14,    -1,    -1,    -1,     8,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,
      -1,    -1,    -1,    -1,    67,    -1,    -1,    -1,     8,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      83,    84,    85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     398,    -1,    -1,    96,    97,    -1,    99,   405,   406,   407,
      -1,    -1,    -1,   411,   412,   413,   414,   415,   416,   417,
      -1,   419,    -1,    -1,    -1,  1765,   424,   425,    -1,    -1,
     428,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   105,   106,   107,   108,   109,   110,   111,   112,
     113,   114,   115,   116,   117,    -1,    -1,    -1,   121,   122,
     123,   124,    -1,    -1,    -1,    -1,   129,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   138,   139,    -1,    -1,   142,
     143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   166,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,    -1,    -1,   217,    -1,   265,  1867,   221,    -1,
    1870,   194,   195,   196,   227,   228,   229,    -1,   231,   232,
     233,    -1,    -1,    -1,   237,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   254,   255,    -1,    -1,    -1,    -1,    -1,   261,    -1,
      -1,    -1,    -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,
     273,    -1,  1922,  1923,    -1,    -1,    -1,    -1,    -1,  1929,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   271,    -1,
      -1,   609,   265,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1991,  1992,    -1,    -1,    -1,     3,     4,     5,    -1,
      -1,     8,    -1,    10,    11,    12,    -1,    -1,    15,    16,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    45,    46,
      -1,    -1,  2042,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    -1,    -1,    71,    72,    73,    74,    -1,    -1,
      77,    78,    79,    80,    -1,    82,    83,    84,    85,    -1,
      -1,    88,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,
      97,    98,    99,    -1,   101,    -1,    -1,    -1,   105,    -1,
      -1,   108,    -1,    -1,   111,    -1,   113,    -1,    -1,    -1,
      -1,    -1,    -1,   120,    -1,    -1,    -1,   124,   125,   126,
      -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   138,    -1,   140,   141,    -1,   143,    -1,   145,    -1,
      -1,   148,    -1,    -1,    -1,    -1,    -1,   154,   155,   156,
     157,   158,   159,   160,   161,   162,   163,   164,   165,    -1,
      -1,    -1,   169,    -1,    -1,    -1,    -1,   174,    -1,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,    -1,    -1,    -1,
      -1,   265,   199,   267,    -1,   269,    -1,    -1,    -1,    -1,
      -1,    -1,   276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     217,   218,   219,   220,   221,   222,    -1,    -1,    -1,    -1,
     227,   228,   229,   230,   231,   232,   233,   234,    -1,   236,
     237,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
       8,    -1,    -1,    -1,    -1,    -1,    -1,   254,   255,    -1,
      -1,    -1,    -1,    -1,   261,    -1,    -1,    -1,    -1,   266,
      -1,    -1,    -1,    -1,   271,    -1,   273,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2275,    -1,    -1,    -1,    -1,
      -1,   939,    -1,    -1,    -1,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,     3,     4,     5,    -1,   265,     8,    -1,
      10,    11,    12,   271,   972,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    -1,    -1,    -1,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    -1,
      -1,    71,    72,    73,    74,    -1,    -1,    77,    78,    79,
      80,    -1,    82,    83,    84,    85,    -1,    -1,    88,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    98,    99,
      -1,   101,    -1,    -1,    -1,   105,    -1,    -1,   108,    -1,
      -1,   111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,
     120,    -1,    -1,    -1,   124,   125,   126,    -1,    -1,   129,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,
     140,   141,    -1,   143,    -1,   145,    -1,    -1,   148,    -1,
      -1,    -1,    -1,    -1,   154,   155,   156,   157,   158,   159,
     160,   161,   162,   163,   164,   165,    -1,    -1,    -1,   169,
      -1,    -1,    -1,    -1,   174,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,    -1,    -1,  1153,    -1,   265,    -1,   199,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   217,   218,   219,
     220,   221,   222,    -1,    -1,    -1,    -1,   227,   228,   229,
     230,   231,   232,   233,   234,     8,   236,   237,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   254,   255,    -1,    -1,    -1,    -1,
      -1,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
      -1,    -1,    -1,   273,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,    -1,    -1,    -1,    -1,   265,     3,     4,     5,
      -1,  1259,   271,    -1,    10,    11,    12,   276,    -1,    15,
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
      -1,    -1,    -1,    -1,   120,    -1,    -1,    -1,   124,   125,
     126,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,    -1,   140,   141,    -1,   143,    -1,   145,
      -1,    -1,   148,    -1,    -1,    -1,    -1,    -1,   154,   155,
     156,   157,   158,   159,   160,   161,   162,   163,   164,   165,
      -1,  1419,  1420,   169,    -1,    -1,    -1,    -1,   174,    -1,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,    -1,    -1,
      -1,    -1,   265,   199,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     8,    -1,
      -1,   217,   218,   219,   220,   221,   222,    -1,    -1,    -1,
      -1,   227,   228,   229,   230,   231,   232,   233,   234,    -1,
     236,   237,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   254,   255,
      -1,    -1,    -1,    -1,    -1,   261,    -1,    -1,    -1,    -1,
     266,    -1,    -1,    -1,   270,    -1,    -1,   273,  1526,    -1,
      -1,     3,     4,     5,    -1,    -1,    -1,  1535,    10,    11,
      12,    -1,    -1,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    -1,    -1,    -1,    50,    51,
      52,    53,    54,    55,    56,    57,    58,    59,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    -1,    -1,    71,
      72,    73,    74,    -1,    -1,    77,    78,    79,    80,    -1,
      82,    83,    84,    85,    -1,    -1,    88,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    96,    97,    98,    99,    -1,   101,
      -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,   111,
      -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,
      -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,   141,
      -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,    -1,
      -1,    -1,   154,   155,   156,   157,   158,   159,   160,   161,
     162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,  1697,
      -1,    -1,   174,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,     8,    -1,    -1,    -1,   265,    -1,   199,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   217,   218,   219,   220,   221,
     222,    -1,    -1,    -1,    -1,   227,   228,   229,   230,   231,
     232,   233,   234,    -1,   236,   237,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   254,   255,    -1,    -1,    -1,    -1,    -1,   261,
      -1,    -1,    -1,    -1,   266,     3,     4,     5,   270,     7,
      -1,   273,    10,    11,    12,    -1,    -1,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      -1,    -1,    -1,    71,    72,    73,    74,    -1,    -1,    -1,
      -1,    -1,    80,    -1,    82,    83,    84,    85,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,
      98,    99,    -1,   101,    -1,    -1,    -1,   105,    -1,    -1,
     108,    -1,    -1,   111,    -1,   113,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   124,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,   145,    -1,   265,
      -1,   267,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     276,    -1,    -1,    -1,    -1,    -1,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,
      -1,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,    -1,
      -1,    -1,   210,   265,    -1,   267,    -1,    -1,    -1,   217,
     218,   219,   220,   221,   276,    -1,    -1,    -1,    -1,   227,
     228,   229,   230,   231,   232,   233,   234,    -1,   236,   237,
      -1,   239,   240,   241,   242,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   254,   255,    -1,    -1,
      -1,    -1,    -1,   261,    -1,   263,   264,    -1,   266,    -1,
     268,     3,     4,     5,   272,   273,    -1,    -1,    10,    11,
      12,    -1,    -1,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,    61,
      62,    -1,    -1,    -1,    -1,    67,    68,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    77,    78,    79,    -1,    -1,
      -1,    83,    84,    85,    -1,    -1,    88,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    96,    97,    -1,    99,    -1,    -1,
      -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,   111,
      -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,
      -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,   141,
      -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,    -1,
      -1,    -1,   154,   155,   156,   157,   158,   159,   160,   161,
     162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,    -1,
      -1,    -1,   174,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,    -1,    -1,    -1,    -1,   265,    -1,   199,    -1,    -1,
      -1,   271,    -1,    -1,    -1,    -1,   276,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   217,    -1,    -1,    -1,   221,
     222,    -1,    -1,    -1,    -1,   227,   228,   229,    -1,   231,
     232,   233,    -1,    -1,    -1,   237,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   254,   255,    -1,    -1,    -1,    -1,    -1,   261,
      -1,    -1,    -1,    -1,   266,     3,     4,    -1,   270,    -1,
       8,   273,    10,    11,    12,    -1,    -1,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    46,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,
      68,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    77,
      78,    79,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,
      88,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,
      -1,    99,    -1,    -1,    -1,    -1,    -1,   105,    -1,    -1,
     108,    -1,    -1,   111,    -1,   113,    -1,    -1,    -1,    -1,
      -1,    -1,   120,    -1,    -1,    -1,   124,   125,   126,    -1,
      -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     138,    -1,   140,   141,    -1,   143,    -1,   145,    -1,    -1,
     148,    -1,    -1,    -1,    -1,    -1,   154,   155,   156,   157,
     158,   159,   160,   161,   162,   163,   164,   165,    -1,    -1,
      -1,   169,    -1,    -1,    -1,    -1,   174,    -1,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,
     265,   199,   267,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   217,
      -1,    -1,    -1,   221,   222,    -1,    -1,    -1,    -1,   227,
     228,   229,    -1,   231,   232,   233,    -1,    -1,    -1,   237,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   254,   255,    -1,    -1,
      -1,    -1,    -1,   261,    -1,    -1,    -1,    -1,   266,     3,
       4,     5,    -1,   271,    -1,   273,    10,    11,    12,    -1,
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
     174,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,    -1,
      -1,    -1,    -1,   265,    -1,   199,    -1,    -1,    -1,   271,
      -1,    -1,    -1,    -1,   276,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   217,    -1,    -1,    -1,   221,   222,    -1,
      -1,    -1,    -1,   227,   228,   229,    -1,   231,   232,   233,
      -1,    -1,    -1,   237,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     254,   255,    -1,    -1,    -1,    -1,    -1,   261,    -1,    -1,
      -1,    -1,   266,     3,     4,    -1,   270,    -1,    -1,   273,
      10,    11,    12,    -1,    -1,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,
      60,    61,    62,    -1,    -1,    -1,    -1,    67,    68,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    77,    78,    79,
      -1,    -1,    -1,    83,    84,    85,    -1,    -1,    88,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,
      -1,    -1,    -1,    -1,    -1,   105,    -1,    -1,   108,    -1,
      -1,   111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,
     120,    -1,    -1,    -1,   124,   125,   126,    -1,    -1,   129,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,
     140,   141,    -1,   143,    -1,   145,    -1,    -1,   148,    -1,
      -1,    -1,    -1,    -1,   154,   155,   156,   157,   158,   159,
     160,   161,   162,   163,   164,   165,    -1,    -1,    -1,   169,
      -1,    -1,    -1,    -1,   174,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,   199,
      -1,    -1,    -1,   271,    -1,    -1,    -1,    -1,   276,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   217,    -1,    -1,
      -1,   221,   222,    -1,    -1,    -1,    -1,   227,   228,   229,
      -1,   231,   232,   233,    -1,    -1,    -1,   237,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   254,   255,    -1,    -1,    -1,    -1,
      -1,   261,    -1,    -1,    -1,    -1,   266,     3,     4,    -1,
     270,    -1,    -1,   273,    10,    11,    12,    -1,    -1,    15,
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
      -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,   174,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,    -1,    -1,    -1,
      -1,   265,    -1,   199,    -1,    -1,    -1,   271,    -1,    -1,
      -1,    -1,   276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   217,    -1,    -1,    -1,   221,   222,    -1,    -1,    -1,
      -1,   227,   228,   229,    -1,   231,   232,   233,    -1,    -1,
      -1,   237,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   254,   255,
      -1,    -1,    -1,    -1,    -1,   261,    -1,    -1,    -1,    -1,
     266,     3,     4,    -1,   270,    -1,    -1,   273,    10,    11,
      12,    -1,    -1,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,    61,
      62,    -1,    -1,    -1,    -1,    67,    68,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    77,    78,    79,    -1,    -1,
      -1,    83,    84,    85,    -1,    -1,    88,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    96,    97,    -1,    99,    -1,    -1,
      -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,   111,
      -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,
      -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,   141,
      -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,    -1,
      -1,    -1,   154,   155,   156,   157,   158,   159,   160,   161,
     162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,    -1,
      -1,    -1,   174,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,    -1,    -1,    -1,    -1,   265,    -1,   199,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   276,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   217,    -1,    -1,    -1,   221,
     222,    -1,    -1,    -1,    -1,   227,   228,   229,    -1,   231,
     232,   233,    -1,    -1,    -1,   237,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   254,   255,    -1,    -1,    -1,    -1,    -1,   261,
      -1,    -1,    -1,    -1,   266,     3,     4,    -1,   270,    -1,
      -1,   273,    10,    11,    12,    -1,    -1,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    46,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,
      68,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    77,
      78,    79,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,
      88,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,
      -1,    99,    -1,    -1,    -1,    -1,    -1,   105,    -1,    -1,
     108,    -1,    -1,   111,    -1,   113,    -1,    -1,    -1,    -1,
      -1,    -1,   120,    -1,    -1,    -1,   124,   125,   126,    -1,
      -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     138,    -1,   140,   141,    -1,   143,    -1,   145,    -1,    -1,
     148,    -1,    -1,    -1,    -1,    -1,   154,   155,   156,   157,
     158,   159,   160,   161,   162,   163,   164,   165,    -1,    -1,
      -1,   169,    -1,    -1,    -1,    -1,   174,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   199,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   217,
      -1,    -1,    -1,   221,   222,    -1,    -1,    -1,    -1,   227,
     228,   229,    -1,   231,   232,   233,    -1,    -1,    -1,   237,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   254,   255,    -1,    -1,
      -1,    -1,    -1,   261,    -1,    -1,    -1,    -1,   266,     3,
       4,    -1,    -1,   271,    -1,   273,    10,    11,    12,    -1,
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
     174,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,    -1,
      -1,    -1,    -1,   265,    -1,   199,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   276,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   217,    -1,    -1,    -1,   221,   222,    -1,
      -1,    -1,    -1,   227,   228,   229,    -1,   231,   232,   233,
      -1,    -1,    -1,   237,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     254,   255,    -1,    -1,    -1,    -1,    -1,   261,    -1,    -1,
      -1,    -1,   266,     3,     4,    -1,   270,    -1,    -1,   273,
      10,    11,    12,    -1,    -1,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,
      60,    61,    62,    -1,    -1,    -1,    -1,    67,    68,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    77,    78,    79,
      -1,    -1,    -1,    83,    84,    85,    -1,    -1,    88,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,
      -1,    -1,    -1,    -1,    -1,   105,    -1,    -1,   108,    -1,
      -1,   111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,
     120,    -1,    -1,    -1,   124,   125,   126,    -1,    -1,   129,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,
     140,   141,    -1,   143,    -1,   145,    -1,    -1,   148,    -1,
      -1,    -1,    -1,    -1,   154,   155,   156,   157,   158,   159,
     160,   161,   162,   163,   164,   165,    -1,    -1,    -1,   169,
      -1,    -1,    -1,    -1,   174,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,   199,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   217,    -1,    -1,
      -1,   221,   222,    -1,    -1,    -1,    -1,   227,   228,   229,
      -1,   231,   232,   233,    -1,    -1,    -1,   237,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   254,   255,    -1,    -1,    -1,    -1,
      -1,   261,    -1,    -1,    -1,    -1,   266,     3,     4,    -1,
     270,    -1,    -1,   273,    10,    11,    12,    -1,    -1,    15,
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
      -1,    -1,    -1,   169,    -1,    -1,    -1,    -1,   174,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,    -1,    -1,    -1,
      -1,   265,    -1,   199,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   217,    -1,    -1,    -1,   221,   222,    -1,    -1,    -1,
      -1,   227,   228,   229,    -1,   231,   232,   233,    -1,    -1,
      -1,   237,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   254,   255,
      -1,    -1,    -1,    -1,    -1,   261,    -1,    -1,    -1,    -1,
     266,     3,     4,    -1,   270,    -1,     8,   273,    10,    11,
      12,    -1,    -1,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    45,    46,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,    61,
      62,    -1,    -1,    -1,    -1,    67,    68,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    77,    78,    79,    -1,    -1,
      -1,    83,    84,    85,    -1,    -1,    88,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    96,    97,    -1,    99,    -1,    -1,
      -1,    -1,    -1,   105,    -1,    -1,   108,    -1,    -1,   111,
      -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,
      -1,    -1,   124,   125,   126,    -1,    -1,   129,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,   140,   141,
      -1,   143,    -1,   145,    -1,    -1,   148,    -1,    -1,    -1,
      -1,    -1,   154,   155,   156,   157,   158,   159,   160,   161,
     162,   163,   164,   165,    -1,    -1,    -1,   169,    -1,    -1,
      -1,    -1,   174,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,    -1,    -1,    -1,    -1,   265,    -1,   199,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   276,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   217,    -1,    -1,    -1,   221,
     222,    -1,    -1,    -1,    -1,   227,   228,   229,    -1,   231,
     232,   233,    -1,    -1,    -1,   237,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   254,   255,    -1,    -1,    -1,    -1,    -1,   261,
       3,     4,    -1,    -1,   266,    -1,    -1,    10,    11,    12,
      -1,   273,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    46,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    59,    60,    61,    62,
      -1,    -1,    -1,    -1,    67,    68,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    77,    78,    79,    -1,    -1,    -1,
      83,    84,    85,    -1,    -1,    88,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    96,    97,    -1,    99,    -1,    -1,    -1,
      -1,    -1,   105,    -1,    -1,   108,    -1,    -1,   111,    -1,
     113,    -1,    -1,    -1,    -1,    -1,    -1,   120,    -1,    -1,
      -1,   124,   125,   126,    -1,    -1,   129,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   138,    -1,   140,   141,    -1,
     143,    -1,   145,    -1,    -1,   148,    -1,    -1,    -1,    -1,
      -1,   154,   155,   156,   157,   158,   159,   160,   161,   162,
     163,   164,   165,    -1,    -1,    -1,   169,    -1,    -1,    -1,
      -1,   174,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   199,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   276,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   217,    -1,    -1,    -1,   221,   222,
      -1,    -1,    -1,    -1,   227,   228,   229,    -1,   231,   232,
     233,    -1,    -1,    -1,   237,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   254,   255,    -1,    -1,    -1,    -1,    -1,   261,    -1,
      -1,    -1,    -1,   266,     3,     4,    -1,    -1,   271,    -1,
     273,    10,    11,    12,    -1,    -1,    15,    16,    17,    18,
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
     169,    -1,    -1,    -1,    -1,   174,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,
     199,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   217,    -1,
      -1,    -1,   221,   222,    -1,    -1,    -1,    -1,   227,   228,
     229,    -1,   231,   232,   233,    -1,    -1,    -1,   237,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   254,   255,    -1,    -1,    -1,
      -1,    -1,   261,     3,     4,     5,    -1,   266,    -1,    -1,
      10,    11,    12,    -1,   273,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    -1,    -1,
      -1,    71,    72,    73,    74,    -1,    -1,    -1,    -1,    -1,
      80,    -1,    82,    83,    84,    85,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    98,    99,
      -1,   101,     3,     4,     5,    -1,    -1,    -1,    -1,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    50,
      51,    52,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    -1,    -1,    -1,
      71,    72,    73,    74,    -1,    -1,    -1,    -1,    -1,    80,
      -1,    82,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    98,    99,    -1,
     101,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   217,   218,   219,
     220,   221,    -1,    -1,    -1,    -1,    -1,   227,   228,   229,
     230,   231,   232,   233,   234,    -1,   236,   237,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   254,   255,    -1,    -1,    -1,    -1,
      -1,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
     270,    -1,    -1,   273,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   217,   218,   219,   220,
     221,    -1,    -1,    -1,    -1,    -1,   227,   228,   229,   230,
     231,   232,   233,   234,    -1,   236,   237,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   254,   255,    -1,    -1,    -1,    -1,    -1,
     261,    -1,    -1,    -1,    -1,   266,     3,     4,     5,   270,
      -1,    -1,   273,    10,    11,    12,    -1,    -1,    15,    16,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    -1,    -1,    -1,    71,    72,    73,    74,    -1,    -1,
      -1,    -1,    -1,    80,    -1,    82,    83,    84,    85,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,
      97,    98,    99,    -1,   101,     3,     4,     5,    -1,    -1,
      -1,    -1,    10,    11,    12,    -1,    -1,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      -1,    -1,    -1,    71,    72,    73,    74,    -1,    -1,    -1,
      -1,    -1,    80,    -1,    82,    83,    84,    85,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,
      98,    99,    -1,   101,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     217,   218,   219,   220,   221,    -1,    -1,    -1,    -1,    -1,
     227,   228,   229,   230,   231,   232,   233,   234,    -1,   236,
     237,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   254,   255,    -1,
      -1,    -1,    -1,    -1,   261,    -1,    -1,    -1,    -1,   266,
      -1,    -1,    -1,   270,    -1,    -1,   273,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   217,
     218,   219,   220,   221,    -1,    -1,    -1,    -1,    -1,   227,
     228,   229,   230,   231,   232,   233,   234,    -1,   236,   237,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   254,   255,    -1,    -1,
      -1,    -1,    -1,   261,     3,     4,    -1,    -1,   266,    -1,
      -1,    10,    11,    12,    -1,   273,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,     4,    -1,    96,    97,    -1,
      99,    10,    11,    12,    -1,    -1,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    -1,
      99,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,    -1,
      -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,   217,    -1,
      -1,    -1,   221,    -1,   276,    -1,    -1,    -1,   227,   228,
     229,    -1,   231,   232,   233,    -1,    -1,    -1,   237,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   254,   255,    -1,    -1,    -1,
      -1,    -1,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,
      -1,   270,    -1,    -1,   273,    -1,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   217,   276,
      -1,    -1,   221,    -1,    -1,    -1,    -1,    -1,   227,   228,
     229,    -1,   231,   232,   233,    -1,    -1,    -1,   237,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   254,   255,    -1,    -1,    -1,
      -1,    -1,   261,    -1,    -1,    -1,    -1,   266,     3,     4,
      -1,   270,    -1,     8,   273,    10,    11,    12,    -1,    -1,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,
      -1,    -1,    67,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    83,    84,
      85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,     4,
      -1,    96,    97,    -1,    99,    10,    11,    12,    -1,    -1,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,
      -1,    -1,    67,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    83,    84,
      85,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    96,    97,    -1,    99,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,
      -1,    -1,   217,    -1,    -1,    -1,   221,    -1,   276,    -1,
      -1,    -1,   227,   228,   229,    -1,   231,   232,   233,    -1,
      -1,    -1,   237,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   254,
     255,    -1,    -1,    -1,    -1,    -1,   261,    -1,    -1,    -1,
      -1,   266,    -1,    -1,    -1,    -1,    -1,    -1,   273,    -1,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,    -1,    -1,
      -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   217,   276,    -1,    -1,   221,    -1,    -1,    -1,
      -1,    -1,   227,   228,   229,    -1,   231,   232,   233,    -1,
      -1,    -1,   237,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   254,
     255,    -1,    -1,    -1,    -1,    -1,   261,     3,     4,    -1,
       6,   266,   267,    -1,    10,    11,    12,    -1,   273,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    59,    60,    61,    62,    -1,    -1,    -1,
      -1,    67,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    83,    84,    85,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      96,    97,    -1,    99,     3,     4,    -1,     6,    -1,    -1,
      -1,    10,    11,    12,    -1,    -1,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      59,    60,    61,    62,    -1,    -1,    -1,    -1,    67,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    83,    84,    85,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    -1,
      99,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,    -1,
      -1,   217,    -1,   265,    -1,   221,    -1,    -1,    -1,    -1,
      -1,   227,   228,   229,   276,   231,   232,   233,    -1,    -1,
      -1,   237,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   254,   255,
      -1,    -1,    -1,    -1,    -1,   261,    -1,    -1,    -1,    -1,
     266,    -1,    -1,    -1,    -1,    -1,    -1,   273,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,
     265,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   276,    -1,    -1,    -1,    -1,    -1,    -1,   217,    -1,
      -1,    -1,   221,    -1,    -1,    -1,    -1,    -1,   227,   228,
     229,    -1,   231,   232,   233,    -1,    -1,    -1,   237,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   254,   255,    -1,    -1,    -1,
      -1,    -1,   261,     3,     4,    -1,     6,   266,    -1,    -1,
      10,    11,    12,    -1,   273,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,
      60,    61,    62,    -1,    -1,    -1,    -1,    67,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    83,    84,    85,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     3,     4,    -1,    96,    97,    -1,    99,
      10,    11,    12,    -1,    -1,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,
      60,    61,    62,    -1,    -1,    -1,    -1,    67,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    83,    84,    85,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,    -1,    -1,
      -1,    -1,   265,    -1,    -1,    -1,    -1,   217,    -1,    -1,
      -1,   221,    -1,   276,    -1,    -1,    -1,   227,   228,   229,
      -1,   231,   232,   233,    -1,    -1,    -1,   237,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   254,   255,    -1,    -1,    -1,    -1,
      -1,   261,    -1,    -1,    -1,    -1,   266,    -1,    -1,    -1,
      -1,    -1,    -1,   273,    -1,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   217,   276,    -1,
      -1,   221,    -1,    -1,    -1,    -1,    -1,   227,   228,   229,
      -1,   231,   232,   233,    -1,    -1,    -1,   237,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   254,   255,    -1,    -1,    -1,    -1,
      -1,   261,     3,     4,    -1,    -1,   266,   267,    -1,    10,
      11,    12,    -1,   273,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,     3,     4,    -1,    96,    97,    -1,    99,    10,
      11,    12,    -1,    -1,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    60,
      61,    62,    -1,    -1,    -1,    -1,    67,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    83,    84,    85,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    97,    -1,    99,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,    -1,    -1,    -1,
      -1,   265,    -1,    -1,    -1,    -1,   217,    -1,    -1,    -1,
     221,    -1,   276,    -1,    -1,    -1,   227,   228,   229,    -1,
     231,   232,   233,    -1,    -1,    -1,   237,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   254,   255,    -1,    -1,    -1,    -1,    -1,
     261,    -1,    -1,    -1,    -1,   266,   267,    -1,    -1,    -1,
      -1,    -1,   273,    -1,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   217,   276,    -1,    -1,
     221,    -1,    -1,    -1,    -1,    -1,   227,   228,   229,    -1,
     231,   232,   233,    -1,    -1,    -1,   237,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   254,   255,    -1,    -1,    -1,    -1,    -1,
     261,    -1,    -1,    -1,    -1,   266,     3,     4,    -1,   270,
      -1,    -1,   273,    10,    11,    12,    -1,    -1,    15,    16,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     4,     5,    -1,
      -1,    -1,    59,    60,    61,    62,    -1,    -1,    -1,    -1,
      67,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    83,    84,    85,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,
      97,    -1,    99,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    -1,    -1,    -1,    -1,    63,    64,    65,    66,
      -1,    -1,    -1,    -1,    71,    72,    73,    74,    -1,    -1,
      -1,    -1,    -1,    80,    -1,    82,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    98,    -1,    -1,   101,    -1,    -1,    -1,   105,    -1,
      -1,   108,    -1,    -1,   111,    -1,   113,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   124,    -1,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,    -1,   145,    13,
      14,   265,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     217,    -1,    -1,    -1,   221,    -1,    -1,    -1,    -1,    -1,
     227,   228,   229,    -1,   231,   232,   233,    -1,    -1,    -1,
     237,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   254,   255,    -1,
      -1,    13,    14,    -1,   261,    -1,    -1,    -1,    -1,   266,
      -1,   218,   219,   220,    -1,    -1,   273,    -1,    -1,    -1,
      -1,    -1,    -1,   230,    -1,    -1,    -1,   234,    -1,   236,
     237,   105,   106,   107,   108,   109,   110,   111,   112,   113,
     114,   115,   116,   117,    -1,    -1,    -1,   121,   122,   123,
     124,    -1,    -1,    -1,    -1,   129,    -1,    -1,    -1,    -1,
     267,    -1,   269,   270,   138,   139,    -1,    -1,   142,   143,
      -1,   145,   146,    -1,   148,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   166,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,    -1,    13,    14,   121,
     122,   123,   124,    -1,    -1,    -1,    -1,   129,    -1,    -1,
     194,   195,   196,    -1,    -1,    -1,   138,   139,    -1,    -1,
     142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   166,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    13,
      14,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   194,   195,   196,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   271,    -1,   105,
     106,   107,   108,   109,   110,   111,   112,   113,   114,   115,
     116,   117,    -1,    -1,    -1,   121,   122,   123,   124,    -1,
      -1,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,   139,    -1,    -1,   142,   143,    -1,   145,
     146,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   271,
     166,   105,   106,   107,   108,   109,   110,   111,   112,   113,
     114,   115,   116,   117,    -1,    13,    14,   121,   122,   123,
     124,    -1,    -1,    -1,    -1,   129,    -1,    -1,   194,   195,
     196,    -1,    -1,    -1,   138,   139,    -1,    -1,   142,   143,
      -1,   145,   146,    -1,   148,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   166,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    13,    14,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     194,   195,   196,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   271,    -1,   105,   106,   107,
     108,   109,   110,   111,   112,   113,   114,   115,   116,   117,
      -1,    -1,    -1,   121,   122,   123,   124,    -1,    -1,    -1,
      -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     138,   139,    -1,    -1,   142,   143,    -1,   145,   146,    -1,
     148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   271,   166,   105,
     106,   107,   108,   109,   110,   111,   112,   113,   114,   115,
     116,   117,    -1,    13,    14,   121,   122,   123,   124,    -1,
      -1,    -1,    -1,   129,    -1,    -1,   194,   195,   196,    -1,
      -1,    -1,   138,   139,    -1,    -1,   142,   143,    -1,   145,
     146,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     166,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    13,    14,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   194,   195,
     196,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   271,    -1,   105,   106,   107,   108,   109,
     110,   111,   112,   113,   114,   115,   116,   117,    -1,    -1,
      -1,   121,   122,   123,   124,    -1,    -1,    -1,    -1,   129,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,   139,
      -1,    -1,   142,   143,    -1,   145,   146,    -1,   148,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   271,   166,   105,   106,   107,
     108,   109,   110,   111,   112,   113,   114,   115,   116,   117,
      -1,    13,    14,   121,   122,   123,   124,    -1,    -1,    -1,
      -1,   129,    -1,    -1,   194,   195,   196,    -1,    -1,    -1,
     138,   139,    -1,    -1,   142,   143,    -1,   145,   146,    -1,
     148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   166,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    13,    14,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   194,   195,   196,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   271,    -1,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,    -1,    -1,    -1,   121,
     122,   123,   124,    -1,    -1,    -1,    -1,   129,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   138,   139,    -1,    -1,
     142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   271,   166,   105,   106,   107,   108,   109,
     110,   111,   112,   113,   114,   115,   116,   117,    -1,    13,
      14,   121,   122,   123,   124,    -1,    -1,    -1,    -1,   129,
      -1,    -1,   194,   195,   196,    -1,    -1,    -1,   138,   139,
      -1,    -1,   142,   143,    -1,   145,   146,    -1,   148,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   166,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    13,    14,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   194,   195,   196,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   271,
      -1,   105,   106,   107,   108,   109,   110,   111,   112,   113,
     114,   115,   116,   117,    -1,    -1,    -1,   121,   122,   123,
     124,    -1,    -1,    -1,    -1,   129,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   138,   139,    -1,    -1,   142,   143,
      -1,   145,   146,    -1,   148,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   271,   166,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,    -1,    13,    14,   121,
     122,   123,   124,    -1,    -1,    -1,    -1,   129,    -1,    -1,
     194,   195,   196,    -1,    -1,    -1,   138,   139,    -1,    -1,
     142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   166,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,
      -1,    -1,   194,   195,   196,    -1,    -1,    -1,   276,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   271,    -1,   105,
     106,   107,   108,   109,   110,   111,   112,   113,   114,   115,
     116,   117,    -1,    -1,    -1,   121,   122,   123,   124,    -1,
      -1,    -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,   139,    -1,    -1,   142,   143,    -1,   145,
     146,    -1,   148,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   271,
     166,    -1,    -1,    -1,     0,     1,    -1,    -1,     4,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    13,    14,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   194,   195,
     196,    -1,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    47,    48,    49,   265,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   276,    -1,    -1,    -1,    -1,
      -1,    -1,    68,    69,    70,    -1,    -1,    -1,    -1,    75,
      76,    -1,    -1,    -1,    -1,    81,    -1,    -1,    -1,    -1,
      86,    87,    88,    89,    90,    91,    92,    -1,    94,    95,
      -1,    97,    -1,    -1,    -1,   271,   102,   103,   104,   105,
     106,   107,   108,   109,   110,   111,   112,   113,   114,   115,
     116,   117,    -1,    -1,   120,   121,   122,   123,   124,    -1,
      -1,   127,    -1,   129,    -1,   131,   132,    -1,   134,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   145,
     146,   147,    -1,    -1,   150,   151,   152,    -1,   154,   155,
     156,   157,   158,   159,   160,   161,   162,   163,   164,   165,
     166,   167,   168,   169,   170,   171,   172,   173,   174,   175,
     176,   177,   178,    -1,    -1,    -1,   182,   183,   184,    -1,
      -1,    -1,   188,    -1,    -1,    -1,    -1,   193,   194,   195,
     196,    -1,    -1,   199,    -1,   201,    -1,   203,   204,   205,
     206,   207,   208,   209,   210,   211,   212,   213,   214,   215,
     216,    -1,     4,    -1,    -1,    -1,    -1,   223,   224,   225,
     226,    13,    14,    -1,    -1,    -1,    -1,    -1,    -1,   235,
      -1,   237,   238,    -1,    -1,    -1,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    47,    48,    49,   265,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,
      -1,    -1,    -1,    -1,    -1,    -1,    68,    69,    70,    -1,
      -1,    -1,    -1,    75,    76,    -1,    -1,    -1,    -1,    81,
      -1,    -1,    -1,    -1,    86,    87,    88,    89,    90,    91,
      92,    -1,    94,    95,    -1,    97,    -1,    -1,    -1,    -1,
     102,   103,   104,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,    -1,    -1,   120,   121,
     122,   123,   124,    -1,    -1,   127,    -1,   129,    -1,   131,
     132,    -1,   134,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,    -1,    -1,   150,   151,
     152,    -1,   154,   155,   156,   157,   158,   159,   160,   161,
     162,   163,   164,   165,   166,   167,   168,   169,   170,   171,
     172,   173,   174,   175,   176,   177,   178,    -1,    -1,    -1,
     182,   183,   184,    -1,    -1,    -1,   188,    -1,    -1,    -1,
      -1,   193,   194,   195,   196,     4,     5,   199,    -1,   201,
      -1,   203,   204,   205,   206,   207,   208,   209,   210,   211,
     212,   213,   214,   215,   216,    -1,    -1,    -1,    -1,    -1,
      -1,   223,   224,   225,   226,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   235,    -1,   237,   238,    -1,    -1,    -1,
      -1,    50,    51,    52,    53,    54,    55,    56,    57,    58,
      -1,    -1,    -1,    -1,    63,    64,    65,    66,    -1,    -1,
       5,    -1,    71,    72,    73,    74,    13,    14,    -1,    -1,
      -1,    80,    -1,    82,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    98,
      -1,    -1,   101,    -1,    -1,    -1,   105,    -1,    -1,   108,
      -1,    -1,   111,    -1,   113,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    -1,   124,    -1,    -1,    63,    64,
      65,    66,    -1,    -1,    -1,    -1,    71,    72,    73,    74,
      -1,    -1,    -1,    -1,    -1,    80,   145,    82,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    98,    -1,    -1,   101,    -1,   105,   106,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     117,    -1,    -1,    -1,   121,   122,   123,   124,    -1,    -1,
      -1,    -1,   129,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   138,   139,    -1,    -1,   142,   143,    -1,   145,   146,
      -1,   148,    13,    14,    -1,   152,    -1,    -1,    -1,   218,
     219,   220,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   166,
      -1,   230,    -1,   170,    -1,   234,    -1,   236,   237,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   194,   195,   196,
      -1,   265,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   276,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   218,   219,   220,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   230,    -1,    -1,    -1,   234,
      -1,   236,    -1,    -1,   105,   106,   107,   108,   109,   110,
     111,   112,   113,   114,   115,   116,   117,    -1,    -1,    -1,
     121,   122,   123,   124,    -1,    -1,    -1,    -1,   129,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,   139,    -1,
      -1,   142,   143,    -1,   145,   146,    -1,   148,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   166,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,
      -1,    -1,    -1,   194,   195,   196,    -1,    -1,    -1,   276,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,    -1,    -1,
      -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   276,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,
     265,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   276,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   276,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,    -1,    -1,
      -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   276,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,
     265,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   276,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   276,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,    -1,    -1,
      -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   276,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   276,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,
     265,    -1,    -1,    -1,    -1,    -1,   271,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,    -1,    -1,    -1,    -1,   271,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,
      -1,    -1,    -1,    -1,   271,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,
      -1,    -1,    -1,   271,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,
      -1,    -1,   271,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,
      -1,   271,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,
     271,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,    -1,
      -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,   271,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,    -1,    -1,
      -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,   271,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,    -1,    -1,    -1,
      -1,   265,    -1,    -1,    -1,    -1,    -1,   271,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,
     265,    -1,    -1,    -1,    -1,    -1,   271,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,    -1,    -1,    -1,    -1,   271,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,
      -1,    -1,    -1,    -1,   271,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,
      -1,    -1,    -1,   271,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,
      -1,    -1,   271,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,
      -1,   271,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,
     271,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,    -1,
      -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,   271,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,    -1,    -1,
      -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,   271,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,    -1,    -1,    -1,
      -1,   265,    -1,    -1,    -1,    -1,    -1,   271,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,
     265,    -1,    -1,    -1,    -1,    -1,   271,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,    -1,    -1,    -1,    -1,   271,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,
      -1,    -1,    -1,    -1,   271,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,
      -1,    -1,    -1,   271,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,
      -1,    -1,   271,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,
      -1,   271,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,
     271,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,    -1,
      -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,   271,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,    -1,    -1,
      -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,   271,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,    -1,    -1,    -1,
      -1,   265,    -1,    -1,    -1,    -1,    -1,   271,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,
     265,    -1,    -1,    -1,    -1,    -1,   271,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,    -1,    -1,    -1,    -1,   271,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,
      -1,    -1,    -1,    -1,   271,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,
      -1,    -1,    -1,   271,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,
      -1,    -1,   271,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,
      -1,   271,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,
     271,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,    -1,
      -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,   271,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,    -1,    -1,
      -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,   271,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,    -1,    -1,    -1,
      -1,   265,    -1,    -1,    -1,    -1,    -1,   271,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,
     265,    -1,    -1,    -1,    -1,    -1,   271,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,    -1,    -1,    -1,    -1,   271,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,
      -1,    -1,    -1,    -1,   271,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,
      -1,    -1,    -1,   271,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,
      -1,    -1,   271,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,
      -1,   271,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,    -1,
     271,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,    -1,
      -1,    -1,    -1,   265,    -1,    -1,    -1,    -1,   270,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,    -1,    -1,    -1,
      -1,   265,    -1,    -1,    -1,    -1,   270,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,    -1,    -1,    -1,   270,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,   267,
      -1,   269,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,   269,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,    -1,    -1,    -1,
      -1,   265,    -1,    -1,    -1,   269,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,
      -1,    -1,   269,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,   269,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,    -1,    -1,
      -1,    -1,   265,    -1,    -1,    -1,   269,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,    -1,    -1,   269,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,
     269,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,    -1,
      -1,    -1,    -1,   265,    -1,    -1,    -1,   269,   243,   244,
     245,   246,   247,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,
     265,    -1,    -1,    -1,   269,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,    -1,
      -1,   269,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,   269,   243,
     244,   245,   246,   247,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,    -1,    -1,    -1,
      -1,   265,    -1,    -1,    -1,   269,   243,   244,   245,   246,
     247,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,    -1,
      -1,    -1,   269,   243,   244,   245,   246,   247,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,    -1,    -1,    -1,    -1,   265,    -1,    -1,    -1,   269,
     243,   244,   245,   246,   247,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,    -1,    -1,
      -1,    -1,   265,    -1,    -1,    -1,   269,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,    -1,    -1,    -1,    -1,   265,
      -1,   267,   243,   244,   245,   246,   247,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
      -1,    -1,    -1,    -1,   265,    -1,   267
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
     174,   175,   176,   177,   178,   182,   183,   184,   188,   193,
     194,   195,   196,   199,   201,   203,   204,   205,   206,   207,
     208,   209,   210,   211,   212,   213,   214,   215,   216,   223,
     224,   225,   226,   235,   237,   238,   280,   282,   283,   304,
     323,   325,   329,   332,   333,   334,   335,   336,   337,   338,
     339,   348,   350,   351,   358,   359,   360,   361,   367,   393,
     394,   270,   274,    14,   111,   266,   266,   266,     6,   270,
       6,     6,     6,     6,   266,     6,   270,     6,   270,   270,
       6,     6,     6,     6,   268,   268,     4,   369,   394,   266,
     268,   301,   105,   108,   111,   113,   325,   301,   266,   266,
     266,     4,   266,   266,   266,     4,   266,   266,   266,   266,
     266,   266,   266,   266,   266,   266,   266,   270,   128,   111,
       6,     6,   270,   105,   108,   111,   124,   328,   113,   266,
       3,    10,    11,    12,    15,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    46,    59,    60,    61,    62,
      67,    68,    77,    78,    79,    83,    84,    85,    88,    96,
      99,   105,   108,   111,   113,   124,   125,   126,   129,   138,
     143,   145,   148,   199,   217,   221,   222,   227,   228,   229,
     231,   232,   233,   254,   255,   261,   266,   270,   273,   325,
     326,   329,   339,   348,   350,   362,   363,   367,   369,   375,
     378,   394,   266,   270,   270,   111,   111,   138,   108,   111,
     113,   270,   325,   108,   111,   112,   113,   124,   194,   326,
     108,   111,   266,   108,   170,   199,   215,   216,   270,   254,
     255,   266,   270,   372,   373,   372,   270,   270,   372,   270,
     270,   266,   111,   113,   111,   108,     4,    97,   210,   270,
     394,     4,     6,   105,     6,   270,   270,   108,   111,   108,
     111,   124,   327,     5,   266,   270,   375,   377,   111,     4,
       4,     4,   377,     4,   111,   266,   111,   266,   266,     4,
     270,   381,   394,     4,   266,   266,   266,     6,    33,   255,
     362,   394,     6,   268,     5,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    63,    64,    65,    66,    71,    72,
      73,    74,    80,    82,    98,   101,   218,   219,   220,   230,
     234,   236,   385,   394,   266,     4,   385,     5,   270,     5,
     270,   325,   362,   268,     6,   270,     6,     6,     6,     6,
     266,   270,     6,     6,   266,   270,     6,   274,     7,   145,
     210,   239,   240,   241,   242,   263,   264,   266,   268,   272,
     299,   300,   301,   325,   362,   384,   385,   394,     4,   329,
     330,   331,   270,     6,   362,   384,   385,   394,   384,   384,
     362,   384,   391,   392,   394,   362,   331,   331,   362,   306,
     310,   266,   371,     9,   385,   266,   385,   362,   362,   362,
     266,   362,   362,   362,   266,   362,   362,   362,   362,   362,
     362,   362,   384,   362,   362,   362,   362,   377,   266,   255,
     362,   378,   379,   270,   377,   375,   384,   301,   301,   301,
     301,   301,   301,   301,   301,   301,   301,   301,   301,   301,
     301,   301,   301,   301,   301,   301,   301,   301,   301,   301,
     301,   301,   301,   266,   268,   301,   301,   301,   301,   301,
     301,   266,   301,   301,   266,   325,   326,   326,   326,   270,
     301,   301,     5,   270,   270,   111,   108,   111,    68,   105,
     138,   325,   325,   326,   266,   301,   301,   266,   266,   266,
     362,   270,   362,   378,   362,   362,   271,   379,   369,   394,
     202,     5,   270,     8,   243,   244,   245,   246,   247,   248,
     249,   250,   251,   252,   253,   254,   255,   256,   257,   258,
     259,   260,   265,     9,   266,   268,   272,   300,   301,   362,
     379,   379,   266,   266,   266,   375,   377,   377,   377,   331,
     324,   266,   270,   266,   266,   375,   270,   270,   362,     4,
     375,   270,   381,   270,   270,   372,   372,   372,   362,   362,
     254,   255,   270,   270,   372,   254,   255,   266,   331,   372,
     270,   379,   379,   362,   377,   377,   377,   266,   270,     4,
     268,   270,     6,   268,   331,     6,     6,   270,   331,   331,
     270,   270,   270,   377,   362,     8,     7,   270,   268,   268,
     268,     6,     6,   266,   362,   266,   362,   362,   272,   362,
     270,   202,   362,   362,   362,   301,   362,     6,   256,     9,
     266,   268,   272,   362,   301,   301,   301,   266,   266,   266,
     301,   301,   301,   301,   301,   301,   301,   301,   301,   301,
     266,   266,   301,   266,   268,     6,     6,   270,     6,     8,
     331,     6,     8,   331,   266,   270,   384,   379,   362,   331,
     375,   375,   270,   385,   325,     7,   362,   362,     4,    26,
      37,    38,   114,   115,   199,   200,   303,   375,     6,   267,
     269,   270,   302,   270,     6,   270,     6,     9,   266,   268,
     272,   394,   271,   138,   143,   145,   146,   148,   323,   325,
     362,     6,   267,   276,     9,   266,   268,   272,   267,   276,
     267,   276,   276,   267,   276,     9,   266,   272,   276,   271,
     271,   276,   269,   276,   305,   269,   305,   100,   370,   368,
     394,   276,   362,   276,   267,   267,   267,   362,   267,   267,
     267,   362,   267,   267,   267,   267,   267,   267,   267,   267,
     276,   267,   267,   267,   271,     7,   362,   256,   271,   276,
     362,     6,     6,   267,   362,   362,   362,   362,   362,   362,
     362,   362,   362,   362,   362,   362,   362,   362,   362,   362,
     362,   362,   378,   362,   362,   362,   362,   362,   362,   362,
     362,   362,   378,   378,   394,   270,   362,   362,   384,   362,
     384,   375,   384,   384,   391,   270,   270,   270,   270,   362,
     302,   394,     8,   362,   362,   270,   270,   270,   327,   270,
     270,   377,   375,   270,   384,   384,   378,   369,   385,   369,
     379,   267,   271,   272,   301,    68,     8,   362,   362,   362,
     362,   362,   362,   362,   362,   362,   362,   362,   362,   362,
     362,   270,   362,   378,   362,   362,   362,   362,   362,   394,
     362,   362,   303,   270,   302,   267,   271,   271,   362,   362,
     362,     7,     7,   355,   355,   271,   266,   362,   362,   362,
     362,     6,   175,   379,   379,   270,   267,     6,   331,   270,
     331,   331,   276,   276,   276,   372,   372,   330,   330,   276,
     362,   271,   343,   276,   331,   271,   271,   267,     7,   356,
       6,     7,   362,   362,     6,   362,   331,   362,   271,   379,
     271,   271,   379,   379,   362,     6,   267,   271,   362,   379,
     362,   362,   362,   362,   267,   362,   267,   267,   199,   276,
     331,   270,     8,   267,   267,   362,   362,   394,   303,   269,
     391,   384,   391,   384,   384,   384,   384,   384,   384,   362,
     384,   384,   384,   384,   273,   387,   394,   385,   384,   384,
     384,   369,   394,   379,   271,   271,   271,   271,   362,   331,
     269,   271,   267,   152,   170,   349,   267,   271,   276,   362,
       6,   270,   375,   267,   269,   272,     7,     7,   299,   300,
       6,   379,     7,   242,   299,   362,   284,   394,   362,   362,
     303,   268,   266,   138,   325,   326,   325,   270,   271,     6,
     249,   250,   281,   379,   394,   362,   362,   303,     6,   379,
       6,   379,   362,     6,   384,   392,   394,   267,   303,   362,
     270,   362,     6,   394,     6,   384,   362,   267,   268,   362,
     276,   385,     7,     7,     7,   267,     7,     7,     7,   267,
       7,     7,     7,     7,     7,     7,     7,   362,     7,     7,
       7,   362,   267,     6,   270,   362,   378,   271,     6,   302,
     302,   302,   302,   302,   302,   302,   302,   302,   302,   302,
     302,   276,   302,   302,   302,   302,   302,   302,   302,   302,
     302,   276,   276,   276,   276,   276,   267,   269,   269,   379,
     276,   276,   302,   276,   302,   276,   276,   276,   267,   379,
     362,   362,   362,   364,   302,   271,   271,   271,   362,   362,
     362,   270,   362,   380,   385,   362,   276,   276,   302,   302,
     267,   272,   267,   272,   276,   301,   365,   271,     7,   303,
     302,   375,   271,     8,     8,   379,   272,   267,   269,   266,
     268,   300,   301,   379,     7,   270,   270,   267,   267,   267,
     362,   375,     4,   353,     6,   355,   319,   362,   385,   267,
     271,   267,   267,   362,   271,   271,   379,   272,   271,   331,
     271,   271,   372,   362,   362,   271,   271,   362,   372,   149,
     149,   167,   177,   179,   180,   181,   185,   186,   345,   347,
     354,   372,   340,   270,   270,     7,   362,     6,   362,   267,
     271,   269,   271,   269,   271,     6,   270,     6,   270,   271,
     271,   271,     6,   271,   269,   269,   276,   267,     7,   267,
       7,     7,   272,   362,   271,   362,   362,   272,   266,   268,
       7,   272,   302,   276,   302,   302,   267,   267,   276,   302,
     302,   276,   276,   302,   302,   302,   302,   362,   302,     9,
     386,   276,   267,   276,   302,   272,   276,   366,   269,   271,
     267,   271,   274,   202,     7,   170,     6,   362,   271,   270,
       6,   375,   271,   362,     6,     7,   299,   300,   272,   299,
     300,   303,   270,   382,   394,   385,   362,     6,   271,    50,
      50,   375,   271,     4,   189,   190,   191,   192,   271,   287,
     291,   294,   296,   297,   338,   272,   267,   269,   266,   362,
     362,   266,   270,   266,   270,     8,   379,   384,   267,   272,
     267,   269,   266,   267,   267,   276,   272,   266,   271,   362,
     276,     7,   301,     4,    26,    37,    38,   313,   314,   315,
     302,   362,   302,   372,   375,   375,     7,   375,   375,   375,
       7,   375,   375,   375,   375,   375,   375,   375,   267,   276,
     375,   375,   375,     6,     7,   330,   362,   362,   362,   362,
     362,   362,   271,   362,   362,   362,   375,   384,   384,   271,
     271,   271,   271,   276,   312,   271,   271,   271,   362,   271,
     271,   276,   271,   362,   362,   303,   303,   362,   362,   267,
     375,   301,   362,   362,   271,   303,   300,   272,   300,   362,
     362,   302,   271,   375,   379,   379,     7,     7,     7,   149,
     352,     6,     6,   267,   276,     7,     7,     7,     6,     7,
       7,   271,     4,   303,   271,   276,   276,   276,   271,   271,
     123,   125,     4,     6,   362,   270,   270,     6,   266,   271,
     347,     6,   187,   276,   345,   346,   330,   330,   375,     6,
     270,   105,     6,     6,     6,   362,   362,   111,     7,     7,
       6,     6,   362,     7,   375,     7,   375,   375,     4,   276,
       8,     8,   267,   303,   303,   303,   379,   384,   362,   384,
     273,   276,   316,   384,   384,   303,   384,   267,   276,     6,
     270,   325,   270,     6,   362,     6,   270,   375,   271,   271,
     362,     6,   199,   200,   303,   362,     6,     7,   381,   383,
       6,   268,     6,     6,   302,   301,   301,     6,   288,   266,
     266,   270,   298,     6,   303,   272,   384,   362,   269,   267,
     362,     8,   379,   380,   362,   379,   271,   271,     6,     6,
     281,   303,   272,   362,     6,     6,   362,   303,   267,     6,
     271,   276,   362,   270,   362,   385,   302,    50,   270,   375,
     385,   388,   362,   362,   362,   269,   276,     6,   267,     6,
       6,   142,   321,   321,   375,     6,     6,     6,   375,   149,
     202,   320,     6,     6,     6,     6,     6,     6,   362,     6,
       6,     6,     5,   271,   302,   302,   302,   302,   302,   302,
     302,   276,   276,   276,   267,   302,   302,   314,   302,   129,
     129,   129,   271,   202,   385,   267,   302,   267,   301,   365,
     302,     6,   302,   266,   268,   301,   303,   267,   269,   302,
       6,   271,   271,   375,   375,   375,     4,     6,   299,   362,
     375,   375,   375,   270,   270,     7,     6,     7,   362,   362,
     362,   270,   270,   270,   270,   268,     6,   362,   362,   375,
     362,   149,   344,     6,   362,   372,   271,   271,   271,     6,
     379,   270,   271,   271,   270,   362,   362,   269,   375,     6,
     375,     6,   198,   362,   362,   362,   266,   268,     6,     6,
       7,   302,   276,   276,   302,   276,   362,     4,   214,   317,
     318,   302,   267,   302,   366,   385,   362,   270,   331,     6,
     331,   276,     6,     6,   272,     7,     7,   299,   300,     6,
     381,   271,   276,   362,   299,   270,   302,   389,   390,   391,
     389,   266,   362,   362,   374,   375,   270,   266,     4,     6,
     267,     6,   267,   271,   271,   271,   267,   271,     6,     6,
     384,   266,     4,   267,   276,   266,   362,   271,   276,   375,
     385,     7,   301,   311,   362,   378,   315,     6,   372,     6,
       6,     6,   149,   322,   105,   124,   109,     6,   267,   276,
       5,     6,   362,   362,   362,   270,   270,   270,   111,   362,
     267,   365,   362,   362,   302,   300,   270,   270,     6,   320,
       6,   362,   375,   149,   149,     4,     6,   379,   379,   362,
     375,   385,   271,   267,   271,   276,   330,   330,   362,   362,
     362,   271,   271,   276,   267,   123,   125,   271,   276,   271,
     379,     6,     6,   362,     6,     6,     6,     6,     6,   375,
     271,   276,     8,   271,   267,   255,   270,   362,   376,   385,
     384,   362,   384,   362,   385,   388,   390,   385,   276,   267,
     276,   271,   362,   349,   349,   375,   303,   382,   385,   362,
       6,     6,   381,   269,   375,   391,     6,   302,   302,   285,
     362,   276,   276,   271,   276,   286,   362,   362,     6,     6,
       6,     6,     6,   362,   362,   267,   271,     6,   362,   307,
     309,   270,   390,   271,   276,     7,     7,   153,     6,   270,
     270,   270,   362,     5,   302,   302,   276,   362,   362,   362,
     270,   302,   267,   267,   269,   379,   379,     6,     6,   362,
     362,   270,   271,   271,   270,     6,     6,   270,   362,   271,
     271,   271,   271,   269,     6,     6,   375,     7,   270,   270,
     270,   362,     6,   271,   271,   197,   362,   362,   270,   271,
     379,     6,     6,     6,   267,   302,   302,   318,   385,   271,
     271,   271,   271,     7,     6,     6,     6,   272,     6,   271,
       6,     6,   267,   276,   362,   362,   270,   375,   271,   276,
     267,   267,   276,   271,   312,   316,   375,   302,   362,   385,
     394,   379,   379,   362,   267,     6,   362,   276,   271,   276,
     362,   365,   271,   271,     6,     6,   374,   154,   155,   159,
     357,   154,   155,   357,   379,   330,   271,   276,     6,   271,
     375,   362,   362,   331,   271,     6,   362,   271,   271,   379,
     271,   267,     6,   270,     6,   381,   200,   289,   362,   276,
     276,   374,     6,   362,   362,     6,   271,   271,   308,     7,
     266,   271,   271,   271,   276,   362,   362,   271,   267,   270,
     271,   270,   372,   375,     6,   270,   372,     6,   271,   271,
     362,     6,   149,   271,   271,   341,   270,     6,   271,     6,
     331,     6,   270,   362,   362,   271,   276,   312,   385,   267,
     362,   271,   271,   379,     6,   372,     6,   372,     6,     6,
     271,   362,   346,   331,   349,   286,   267,   276,     6,   270,
     362,   271,   276,   271,   276,   276,     6,   271,   342,   271,
     271,   292,   362,   374,   271,   362,   372,   372,   346,     6,
       6,   270,   267,   271,     6,   302,   276,   276,   271,   290,
     384,   295,   270,   362,   362,   271,   276,   270,   374,   271,
     271,     6,   384,   293,   384,   271,     6,     6,   271,   276,
       6,     6,   384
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
#line 354 "Gmsh.y"
    { yyerrok; return 1; ;}
    break;

  case 6:
#line 365 "Gmsh.y"
    { return 1; ;}
    break;

  case 7:
#line 366 "Gmsh.y"
    { return 1; ;}
    break;

  case 8:
#line 367 "Gmsh.y"
    { return 1; ;}
    break;

  case 9:
#line 369 "Gmsh.y"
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
#line 399 "Gmsh.y"
    { return 1; ;}
    break;

  case 11:
#line 403 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (1)].l)); ;}
    break;

  case 12:
#line 404 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (2)].l)); return 1; ;}
    break;

  case 13:
#line 405 "Gmsh.y"
    { ;}
    break;

  case 14:
#line 406 "Gmsh.y"
    { return 1; ;}
    break;

  case 15:
#line 407 "Gmsh.y"
    { return 1; ;}
    break;

  case 16:
#line 408 "Gmsh.y"
    { return 1; ;}
    break;

  case 17:
#line 410 "Gmsh.y"
    { ;}
    break;

  case 18:
#line 411 "Gmsh.y"
    { return 1; ;}
    break;

  case 19:
#line 412 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (1)].l)); ;}
    break;

  case 20:
#line 413 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (2)].l)); return 1; ;}
    break;

  case 21:
#line 414 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (1)].l)); ;}
    break;

  case 22:
#line 415 "Gmsh.y"
    { List_Delete((yyvsp[(1) - (2)].l)); return 1; ;}
    break;

  case 23:
#line 416 "Gmsh.y"
    { return 1; ;}
    break;

  case 24:
#line 417 "Gmsh.y"
    { return 1; ;}
    break;

  case 25:
#line 418 "Gmsh.y"
    { return 1; ;}
    break;

  case 26:
#line 419 "Gmsh.y"
    { return 1; ;}
    break;

  case 27:
#line 420 "Gmsh.y"
    { return 1; ;}
    break;

  case 28:
#line 421 "Gmsh.y"
    { return 1; ;}
    break;

  case 29:
#line 422 "Gmsh.y"
    { return 1; ;}
    break;

  case 30:
#line 427 "Gmsh.y"
    {
      (yyval.c) = (char*)"w";
    ;}
    break;

  case 31:
#line 431 "Gmsh.y"
    {
      (yyval.c) = (char*)"a";
    ;}
    break;

  case 32:
#line 438 "Gmsh.y"
    {
      Msg::Direct("%s", (yyvsp[(3) - (5)].c));
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 33:
#line 443 "Gmsh.y"
    {
      Msg::Warning("%s", (yyvsp[(3) - (5)].c));
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 34:
#line 448 "Gmsh.y"
    {
      Msg::Error("%s", (yyvsp[(3) - (5)].c));
      Free((yyvsp[(3) - (5)].c));
    ;}
    break;

  case 35:
#line 453 "Gmsh.y"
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
#line 467 "Gmsh.y"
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
#line 480 "Gmsh.y"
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
#line 493 "Gmsh.y"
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
#line 506 "Gmsh.y"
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
#line 534 "Gmsh.y"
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
#line 548 "Gmsh.y"
    {
#if defined(HAVE_POST)
      if(!strcmp((yyvsp[(2) - (6)].c), "View")){
	int index = PView::getListIndex((int)(yyvsp[(4) - (6)].d));
	if(index >= 0)
	  new PView(PView::list[index], false);
        else
	  yymsg(0, "Unknown view %d", (int)(yyvsp[(4) - (6)].d));
      }
#endif
      Free((yyvsp[(2) - (6)].c));
    ;}
    break;

  case 42:
#line 561 "Gmsh.y"
    {
#if defined(HAVE_POST)
      if(!strcmp((yyvsp[(2) - (6)].c), "View")){
	int index = PView::getListIndex((int)(yyvsp[(4) - (6)].d));
	if(index >= 0)
	  new PView(PView::list[index], true);
        else
	  yymsg(0, "Unknown view %d", (int)(yyvsp[(4) - (6)].d));
      }
#endif
      Free((yyvsp[(2) - (6)].c));
    ;}
    break;

  case 43:
#line 574 "Gmsh.y"
    {
#if defined(HAVE_POST)
      if(!strcmp((yyvsp[(2) - (8)].c), "View")){
	int index = PView::getListIndex((int)(yyvsp[(4) - (8)].d));
	int index2 = PView::getListIndex((int)(yyvsp[(6) - (8)].d));
	if(index >= 0 && index2 >= 0){
          PView::list[index2]->setOptions(PView::list[index]->getOptions());
        }
        else
	  yymsg(0, "Unknown view %d or %d", (int)(yyvsp[(4) - (8)].d), (int)(yyvsp[(6) - (8)].d));
      }
#endif
      Free((yyvsp[(2) - (8)].c));
    ;}
    break;

  case 44:
#line 592 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewData = new PViewDataList();
#endif
    ;}
    break;

  case 51:
#line 607 "Gmsh.y"
    { ViewCoord.push_back((yyvsp[(1) - (1)].d)); ;}
    break;

  case 52:
#line 609 "Gmsh.y"
    { ViewCoord.push_back((yyvsp[(3) - (3)].d)); ;}
    break;

  case 53:
#line 614 "Gmsh.y"
    { if(ViewValueList) ViewValueList->push_back((yyvsp[(1) - (1)].d)); ;}
    break;

  case 54:
#line 616 "Gmsh.y"
    { if(ViewValueList) ViewValueList->push_back((yyvsp[(3) - (3)].d)); ;}
    break;

  case 55:
#line 621 "Gmsh.y"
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
#line 640 "Gmsh.y"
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
#line 654 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(1) - (1)].c));
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 59:
#line 659 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(3) - (3)].c));
      Free((yyvsp[(3) - (3)].c));
    ;}
    break;

  case 60:
#line 667 "Gmsh.y"
    {
      ViewStrings.clear();
    ;}
    break;

  case 61:
#line 671 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewData->addString2D((yyvsp[(3) - (13)].d), (yyvsp[(5) - (13)].d), (yyvsp[(7) - (13)].d), ViewStrings);
#endif
    ;}
    break;

  case 62:
#line 680 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(1) - (1)].c));
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 63:
#line 685 "Gmsh.y"
    {
      ViewStrings.push_back((yyvsp[(3) - (3)].c));
      Free((yyvsp[(3) - (3)].c));
    ;}
    break;

  case 64:
#line 693 "Gmsh.y"
    {
      ViewStrings.clear();
    ;}
    break;

  case 65:
#line 697 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewData->addString3D((yyvsp[(3) - (15)].d), (yyvsp[(5) - (15)].d), (yyvsp[(7) - (15)].d), (yyvsp[(9) - (15)].d), ViewStrings);
#endif
    ;}
    break;

  case 66:
#line 707 "Gmsh.y"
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
#line 726 "Gmsh.y"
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
#line 745 "Gmsh.y"
    {
#if defined(HAVE_POST)
      ViewTime.clear();
      ViewValueList = &ViewTime;
#endif
    ;}
    break;

  case 69:
#line 752 "Gmsh.y"
    {
#if defined(HAVE_POST)
      for(auto t : ViewTime) ViewData->addTime(t);
#endif
    ;}
    break;

  case 70:
#line 762 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 71:
#line 763 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 72:
#line 764 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 73:
#line 765 "Gmsh.y"
    { (yyval.i) = 3; ;}
    break;

  case 74:
#line 766 "Gmsh.y"
    { (yyval.i) = 4; ;}
    break;

  case 75:
#line 770 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 76:
#line 771 "Gmsh.y"
    { (yyval.i) = -1; ;}
    break;

  case 77:
#line 777 "Gmsh.y"
    { (yyval.c) = (char*)"("; ;}
    break;

  case 78:
#line 777 "Gmsh.y"
    { (yyval.c) = (char*)"["; ;}
    break;

  case 79:
#line 779 "Gmsh.y"
    { (yyval.c) = (char*)")"; ;}
    break;

  case 80:
#line 779 "Gmsh.y"
    { (yyval.c) = (char*)"]"; ;}
    break;

  case 81:
#line 784 "Gmsh.y"
    { (yyval.c) = (yyvsp[(1) - (1)].c); ;}
    break;

  case 82:
#line 785 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(4 * sizeof(char)); strcpy((yyval.c), "Min"); ;}
    break;

  case 83:
#line 786 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(4 * sizeof(char)); strcpy((yyval.c), "Max"); ;}
    break;

  case 84:
#line 787 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(5 * sizeof(char)); strcpy((yyval.c), "Step"); ;}
    break;

  case 85:
#line 788 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(4 * sizeof(char)); strcpy((yyval.c), "Box"); ;}
    break;

  case 86:
#line 789 "Gmsh.y"
    { (yyval.c) = (char *)Malloc(9 * sizeof(char)); strcpy((yyval.c), "Cylinder"); ;}
    break;

  case 90:
#line 799 "Gmsh.y"
    {
      Msg::SetOnelabNumber((yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].d));
      Free((yyvsp[(3) - (7)].c));
    ;}
    break;

  case 91:
#line 804 "Gmsh.y"
    {
      Msg::SetOnelabString((yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].c));
      Free((yyvsp[(3) - (7)].c));
      Free((yyvsp[(5) - (7)].c));
    ;}
    break;

  case 92:
#line 810 "Gmsh.y"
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
#line 871 "Gmsh.y"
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
#line 886 "Gmsh.y"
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
#line 914 "Gmsh.y"
    {
      assignVariables((yyvsp[(1) - (9)].c), (yyvsp[(4) - (9)].l), (yyvsp[(7) - (9)].i), (yyvsp[(8) - (9)].l));
      Free((yyvsp[(1) - (9)].c));
      List_Delete((yyvsp[(4) - (9)].l));
      List_Delete((yyvsp[(8) - (9)].l));
    ;}
    break;

  case 96:
#line 923 "Gmsh.y"
    {
      assignVariable((yyvsp[(1) - (7)].c), (int)(yyvsp[(3) - (7)].d), (yyvsp[(5) - (7)].i), (yyvsp[(6) - (7)].d));
      Free((yyvsp[(1) - (7)].c));
    ;}
    break;

  case 97:
#line 928 "Gmsh.y"
    {
      incrementVariable((yyvsp[(1) - (6)].c), (int)(yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].i));
      Free((yyvsp[(1) - (6)].c));
    ;}
    break;

  case 98:
#line 936 "Gmsh.y"
    {
      assignVariable((yyvsp[(1) - (7)].c), (int)(yyvsp[(3) - (7)].d), (yyvsp[(5) - (7)].i), (yyvsp[(6) - (7)].d));
      Free((yyvsp[(1) - (7)].c));
    ;}
    break;

  case 99:
#line 941 "Gmsh.y"
    {
      incrementVariable((yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].i));
      Free((yyvsp[(1) - (6)].c));
    ;}
    break;

  case 100:
#line 949 "Gmsh.y"
    {
      gmsh_yystringsymbols[(yyvsp[(1) - (4)].c)] = std::vector<std::string>(1, (yyvsp[(3) - (4)].c));
      Free((yyvsp[(1) - (4)].c));
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 101:
#line 958 "Gmsh.y"
    {
      gmsh_yystringsymbols[(yyvsp[(1) - (8)].c)] = std::vector<std::string>();
      Free((yyvsp[(1) - (8)].c));
    ;}
    break;

  case 102:
#line 963 "Gmsh.y"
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
#line 975 "Gmsh.y"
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
#line 992 "Gmsh.y"
    {
      std::string tmp((yyvsp[(5) - (6)].c));
      StringOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (6)].c), 0, (yyvsp[(3) - (6)].c), tmp);
      Free((yyvsp[(1) - (6)].c)); Free((yyvsp[(3) - (6)].c)); Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 105:
#line 998 "Gmsh.y"
    {
      std::string tmp((yyvsp[(8) - (9)].c));
      StringOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (9)].c), (int)(yyvsp[(3) - (9)].d), (yyvsp[(6) - (9)].c), tmp);
      Free((yyvsp[(1) - (9)].c)); Free((yyvsp[(6) - (9)].c)); Free((yyvsp[(8) - (9)].c));
    ;}
    break;

  case 106:
#line 1007 "Gmsh.y"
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
#line 1025 "Gmsh.y"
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
#line 1043 "Gmsh.y"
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
#line 1052 "Gmsh.y"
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
#line 1064 "Gmsh.y"
    {
      ColorOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (8)].c), 0, (yyvsp[(5) - (8)].c), (yyvsp[(7) - (8)].u));
      Free((yyvsp[(1) - (8)].c)); Free((yyvsp[(5) - (8)].c));
    ;}
    break;

  case 111:
#line 1069 "Gmsh.y"
    {
      ColorOption(GMSH_SET|GMSH_GUI, (yyvsp[(1) - (11)].c), (int)(yyvsp[(3) - (11)].d), (yyvsp[(8) - (11)].c), (yyvsp[(10) - (11)].u));
      Free((yyvsp[(1) - (11)].c)); Free((yyvsp[(8) - (11)].c));
    ;}
    break;

  case 112:
#line 1077 "Gmsh.y"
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
#line 1097 "Gmsh.y"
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
#line 1120 "Gmsh.y"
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
#line 1140 "Gmsh.y"
    {
#if defined(HAVE_MESH)
      if(!GModel::current()->getFields()->newField((int)(yyvsp[(3) - (7)].d), (yyvsp[(6) - (7)].c)))
	yymsg(0, "Cannot create field %i of type '%s'", (int)(yyvsp[(3) - (7)].d), (yyvsp[(6) - (7)].c));
#endif
      Free((yyvsp[(6) - (7)].c));
    ;}
    break;

  case 116:
#line 1148 "Gmsh.y"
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
#line 1165 "Gmsh.y"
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
#line 1183 "Gmsh.y"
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
#line 1221 "Gmsh.y"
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
#line 1242 "Gmsh.y"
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
#line 1264 "Gmsh.y"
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
#line 1282 "Gmsh.y"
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
#line 1291 "Gmsh.y"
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
#line 1300 "Gmsh.y"
    { init_options(); ;}
    break;

  case 128:
#line 1302 "Gmsh.y"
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
#line 1320 "Gmsh.y"
    { init_options(); ;}
    break;

  case 130:
#line 1322 "Gmsh.y"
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
#line 1338 "Gmsh.y"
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
#line 1347 "Gmsh.y"
    { init_options(); ;}
    break;

  case 133:
#line 1349 "Gmsh.y"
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
#line 1363 "Gmsh.y"
    {
      std::string name((yyvsp[(3) - (3)].c));
      Msg::UndefineOnelabParameter(name);
      Free((yyvsp[(3) - (3)].c));
    ;}
    break;

  case 136:
#line 1371 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(doubleXstring));
      doubleXstring v = {(yyvsp[(1) - (3)].d), (yyvsp[(3) - (3)].c)};
      List_Add((yyval.l), &v);
    ;}
    break;

  case 137:
#line 1377 "Gmsh.y"
    {
      doubleXstring v = {(yyvsp[(3) - (5)].d), (yyvsp[(5) - (5)].c)};
      List_Add((yyval.l), &v);
    ;}
    break;

  case 138:
#line 1382 "Gmsh.y"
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
#line 1425 "Gmsh.y"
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
#line 1437 "Gmsh.y"
    {
      floatOptions["Min"].push_back((yyvsp[(2) - (2)].d));
    ;}
    break;

  case 147:
#line 1441 "Gmsh.y"
    {
      floatOptions["Max"].push_back((yyvsp[(2) - (2)].d));
    ;}
    break;

  case 148:
#line 1445 "Gmsh.y"
    {
      floatOptions["Step"].push_back((yyvsp[(2) - (2)].d));
    ;}
    break;

  case 149:
#line 1449 "Gmsh.y"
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
#line 1462 "Gmsh.y"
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
#line 1476 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      std::string val((yyvsp[(2) - (2)].c));
      charOptions[key].push_back(val);
      Free((yyvsp[(1) - (2)].c));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 152:
#line 1484 "Gmsh.y"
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
#line 1509 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      double val = (yyvsp[(2) - (2)].d);
      floatOptions[key].push_back(val);
      Free((yyvsp[(1) - (2)].c));
    ;}
    break;

  case 158:
#line 1517 "Gmsh.y"
    {
      std::string key((yyvsp[(1) - (2)].c));
      std::string val((yyvsp[(2) - (2)].c));
      charOptions[key].push_back(val);
      Free((yyvsp[(1) - (2)].c));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 159:
#line 1526 "Gmsh.y"
    {
      std::string key("Macro");
      std::string val((yyvsp[(2) - (2)].c));
      charOptions[key].push_back(val);
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 160:
#line 1534 "Gmsh.y"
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
#line 1548 "Gmsh.y"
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
#line 1566 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(1) - (1)].d);
    ;}
    break;

  case 163:
#line 1570 "Gmsh.y"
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
#line 1581 "Gmsh.y"
    {
      (yyval.i) = GModel::current()->setPhysicalName(std::string((yyvsp[(1) - (3)].c)), dim_entity, (yyvsp[(3) - (3)].d));
      Free((yyvsp[(1) - (3)].c));
    ;}
    break;

  case 165:
#line 1589 "Gmsh.y"
    {
      (yyval.l) = 0;
    ;}
    break;

  case 166:
#line 1593 "Gmsh.y"
    {
      // {-2, center}
      (yyval.l) = List_Create(2, 1, sizeof(double));
      double t = -2, p = (yyvsp[(4) - (5)].d);
      List_Add((yyval.l), &t);
      List_Add((yyval.l), &p);
    ;}
    break;

  case 167:
#line 1601 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(4) - (5)].l);
    ;}
    break;

  case 168:
#line 1605 "Gmsh.y"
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
#line 1616 "Gmsh.y"
    {
      for(int i = 0; i < 4; i++) (yyval.v)[i] = 0.;
    ;}
    break;

  case 170:
#line 1620 "Gmsh.y"
    {
      for(int i = 0; i < 4; i++) (yyval.v)[i] = (yyvsp[(2) - (2)].v)[i];
    ;}
    break;

  case 171:
#line 1626 "Gmsh.y"
    {
      (yyval.d) = 0;
    ;}
    break;

  case 172:
#line 1630 "Gmsh.y"
    {
      (yyval.d) = 1;
    ;}
    break;

  case 173:
#line 1636 "Gmsh.y"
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
#line 1659 "Gmsh.y"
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
#line 1675 "Gmsh.y"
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
#line 1691 "Gmsh.y"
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
#line 1708 "Gmsh.y"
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
#line 1725 "Gmsh.y"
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
#line 1762 "Gmsh.y"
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
#line 1806 "Gmsh.y"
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
#line 1822 "Gmsh.y"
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
#line 1839 "Gmsh.y"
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
#line 1870 "Gmsh.y"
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
#line 1886 "Gmsh.y"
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
#line 1907 "Gmsh.y"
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
#line 1923 "Gmsh.y"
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
#line 1973 "Gmsh.y"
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
#line 1987 "Gmsh.y"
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
#line 2008 "Gmsh.y"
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
#line 2029 "Gmsh.y"
    {
      myGmshSurface = 0;
      (yyval.s).Type = 0;
      (yyval.s).Num = 0;
    ;}
    break;

  case 191:
#line 2035 "Gmsh.y"
    {
      myGmshSurface = gmshSurface::getSurface((int)(yyvsp[(3) - (4)].d));
      (yyval.s).Type = 0;
      (yyval.s).Num = 0;
    ;}
    break;

  case 192:
#line 2041 "Gmsh.y"
    {
      int num = (int)(yyvsp[(4) - (10)].d);
      myGmshSurface = gmshParametricSurface::NewParametricSurface(num, (yyvsp[(7) - (10)].c), (yyvsp[(8) - (10)].c), (yyvsp[(9) - (10)].c));
      (yyval.s).Type = 0;
      (yyval.s).Num = num;
    ;}
    break;

  case 193:
#line 2048 "Gmsh.y"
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
#line 2088 "Gmsh.y"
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
#line 2103 "Gmsh.y"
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
#line 2134 "Gmsh.y"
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
#line 2167 "Gmsh.y"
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
#line 2199 "Gmsh.y"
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
#line 2233 "Gmsh.y"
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
#line 2267 "Gmsh.y"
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
#line 2301 "Gmsh.y"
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
#line 2325 "Gmsh.y"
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
#line 2351 "Gmsh.y"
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
#line 2371 "Gmsh.y"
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
#line 2387 "Gmsh.y"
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
#line 2405 "Gmsh.y"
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
#line 2423 "Gmsh.y"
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
#line 2436 "Gmsh.y"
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
#line 2448 "Gmsh.y"
    {
      dim_entity = (yyvsp[(2) - (2)].i);
    ;}
    break;

  case 210:
#line 2452 "Gmsh.y"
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
#line 2478 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 212:
#line 2480 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 213:
#line 2482 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 214:
#line 2484 "Gmsh.y"
    { (yyval.i) = 3; ;}
    break;

  case 215:
#line 2486 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i) < 0 || (yyval.i) > 3) yymsg(0, "GeoEntity dim out of range [0,3]");
    ;}
    break;

  case 216:
#line 2494 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 217:
#line 2496 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 218:
#line 2498 "Gmsh.y"
    { (yyval.i) = 3; ;}
    break;

  case 219:
#line 2500 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i)<1 || (yyval.i)>3) yymsg(0, "GeoEntity dim out of range [1,3]");
    ;}
    break;

  case 220:
#line 2508 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 221:
#line 2510 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 222:
#line 2512 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i)<1 || (yyval.i)>2) yymsg(0, "GeoEntity dim out of range [1,2]");
    ;}
    break;

  case 223:
#line 2520 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 224:
#line 2522 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 225:
#line 2524 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 226:
#line 2526 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(3) - (4)].d);
      if((yyval.i) < 0 || (yyval.i) > 2) yymsg(0, "GeoEntity dim out of range [0,2]");
    ;}
    break;

  case 227:
#line 2536 "Gmsh.y"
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
#line 2558 "Gmsh.y"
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
#line 2581 "Gmsh.y"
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
#line 2604 "Gmsh.y"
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
#line 2627 "Gmsh.y"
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
#line 2650 "Gmsh.y"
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
#line 2677 "Gmsh.y"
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
#line 2703 "Gmsh.y"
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
#line 2748 "Gmsh.y"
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
#line 2769 "Gmsh.y"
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
#line 2790 "Gmsh.y"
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
#line 2815 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 239:
#line 2816 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 240:
#line 2821 "Gmsh.y"
    {
      (yyval.l) = List_Create(3, 3, sizeof(Shape));
    ;}
    break;

  case 241:
#line 2825 "Gmsh.y"
    {
      List_Add((yyval.l), &(yyvsp[(2) - (2)].s));
    ;}
    break;

  case 242:
#line 2829 "Gmsh.y"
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
#line 2846 "Gmsh.y"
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
#line 2866 "Gmsh.y"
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
#line 2886 "Gmsh.y"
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
#line 2906 "Gmsh.y"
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
#line 2925 "Gmsh.y"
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
#line 2952 "Gmsh.y"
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
#line 2984 "Gmsh.y"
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
#line 3016 "Gmsh.y"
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
#line 3028 "Gmsh.y"
    {
#if defined(HAVE_MESH)
      GModel::current()->getFields()->deleteField((int)(yyvsp[(4) - (6)].d));
#endif
    ;}
    break;

  case 252:
#line 3034 "Gmsh.y"
    {
#if defined(HAVE_POST)
      if(!strcmp((yyvsp[(2) - (6)].c), "View")){
	int index = PView::getListIndex((int)(yyvsp[(4) - (6)].d));
	if(index >= 0)
	  delete PView::list[index];
	else
	  yymsg(0, "Unknown view %d", (int)(yyvsp[(4) - (6)].d));
      }
      else
	yymsg(0, "Unknown command 'Delete %s'", (yyvsp[(2) - (6)].c));
#endif
      Free((yyvsp[(2) - (6)].c));
    ;}
    break;

  case 253:
#line 3049 "Gmsh.y"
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
#line 3080 "Gmsh.y"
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
#line 3092 "Gmsh.y"
    {
      gmsh_yynamespaces.clear();
    ;}
    break;

  case 256:
#line 3101 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      setColor(dimTags, (yyvsp[(2) - (5)].u), false);
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 257:
#line 3108 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(5) - (6)].l), dimTags);
      setColor(dimTags, (yyvsp[(3) - (6)].u), true);
      List_Delete((yyvsp[(5) - (6)].l));
    ;}
    break;

  case 258:
#line 3120 "Gmsh.y"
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
#line 3140 "Gmsh.y"
    {
      setVisibility(-1, 1, false);
    ;}
    break;

  case 260:
#line 3144 "Gmsh.y"
    {
      setVisibility(-1, 1, false);
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 261:
#line 3149 "Gmsh.y"
    {
      setVisibility(-1, 0, false);
    ;}
    break;

  case 262:
#line 3153 "Gmsh.y"
    {
      setVisibility(-1, 0, false);
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 263:
#line 3158 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (4)].l), dimTags);
      setVisibility(dimTags, 1, false);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 264:
#line 3165 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      setVisibility(dimTags, 1, true);
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 265:
#line 3172 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (4)].l), dimTags);
      setVisibility(dimTags, 0, false);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 266:
#line 3179 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(4) - (5)].l), dimTags);
      setVisibility(dimTags, 0, true);
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 267:
#line 3191 "Gmsh.y"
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
#line 3252 "Gmsh.y"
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
#line 3270 "Gmsh.y"
    {
#if defined(HAVE_POST)
      if(!strcmp((yyvsp[(2) - (7)].c), "View")){
	int index = PView::getListIndex((int)(yyvsp[(4) - (7)].d));
	if(index >= 0){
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
	  yymsg(0, "Unknown view %d", (int)(yyvsp[(4) - (7)].d));
      }
      else
	yymsg(0, "Unknown command '%s %s'", (yyvsp[(1) - (7)].c), (yyvsp[(2) - (7)].c));
#endif
      Free((yyvsp[(1) - (7)].c)); Free((yyvsp[(2) - (7)].c)); Free((yyvsp[(6) - (7)].c));
    ;}
    break;

  case 270:
#line 3295 "Gmsh.y"
    {
#if defined(HAVE_POST) && defined(HAVE_MESH)
      if(!strcmp((yyvsp[(1) - (7)].c), "Background") && !strcmp((yyvsp[(2) - (7)].c), "Mesh") && !strcmp((yyvsp[(3) - (7)].c), "View")){
	int index = PView::getListIndex((int)(yyvsp[(5) - (7)].d));
	if(index >= 0)
	  GModel::current()->getFields()->setBackgroundMesh(index);
	else
	  yymsg(0, "Unknown view %d", (int)(yyvsp[(5) - (7)].d));
      }
      else
	yymsg(0, "Unknown command '%s'", (yyvsp[(1) - (7)].c));
#endif
      Free((yyvsp[(1) - (7)].c)); Free((yyvsp[(2) - (7)].c)); Free((yyvsp[(3) - (7)].c));
    ;}
    break;

  case 271:
#line 3310 "Gmsh.y"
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
#line 3349 "Gmsh.y"
    {
      Gui()->splitCurrentWindow('u', 0.5);
    ;}
    break;

  case 273:
#line 3353 "Gmsh.y"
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
#line 3365 "Gmsh.y"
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
#line 3397 "Gmsh.y"
    {
      Msg::Exit(0, false); // will return 0 only if no meshing error occurred
    ;}
    break;

  case 276:
#line 3401 "Gmsh.y"
    {
      Msg::Exit((int)(yyvsp[(2) - (3)].d), true); // will always return the specified value
    ;}
    break;

  case 277:
#line 3405 "Gmsh.y"
    {
      gmsh_yyerrorstate = 999; // this will be checked when yyparse returns
      YYABORT;
    ;}
    break;

  case 278:
#line 3410 "Gmsh.y"
    {
      // force sync
      if(GModel::current()->getOCCInternals())
        GModel::current()->getOCCInternals()->synchronize(GModel::current());
      GModel::current()->synchronizeDiscreteCADInternals();
      GModel::current()->getGEOInternals()->synchronize(GModel::current());
    ;}
    break;

  case 279:
#line 3418 "Gmsh.y"
    {
      new GModel();
      GModel::current(GModel::list.size() - 1);
    ;}
    break;

  case 280:
#line 3423 "Gmsh.y"
    {
      CTX::instance()->forcedBBox = 0;
      syncCAD();
      SetBoundingBox();
    ;}
    break;

  case 281:
#line 3429 "Gmsh.y"
    {
      CTX::instance()->forcedBBox = 1;
      SetBoundingBox((yyvsp[(3) - (15)].d), (yyvsp[(5) - (15)].d), (yyvsp[(7) - (15)].d), (yyvsp[(9) - (15)].d), (yyvsp[(11) - (15)].d), (yyvsp[(13) - (15)].d));
    ;}
    break;

  case 282:
#line 3434 "Gmsh.y"
    {
#if defined(HAVE_OPENGL)
      drawContext::global()->draw(false); // not rate limited
#endif
    ;}
    break;

  case 283:
#line 3440 "Gmsh.y"
    {
#if defined(HAVE_OPENGL)
     CTX::instance()->meshChanged();
     for(std::size_t index = 0; index < PView::list.size(); index++)
       PView::list[index]->setChanged(true);
#endif
    ;}
    break;

  case 284:
#line 3448 "Gmsh.y"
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
#line 3459 "Gmsh.y"
    {
      GModel::current()->makeDiscreteRegionsSimplyConnected();
      GModel::current()->makeDiscreteFacesSimplyConnected();
      GModel::current()->createTopologyFromMesh();
      // Warning: this clears GEO_Internals!
      GModel::current()->exportDiscreteGEOInternals();
    ;}
    break;

  case 286:
#line 3467 "Gmsh.y"
    {
      GModel::current()->classifySurfaces((yyvsp[(3) - (9)].d), (yyvsp[(5) - (9)].d), (yyvsp[(7) - (9)].d), M_PI);
    ;}
    break;

  case 287:
#line 3471 "Gmsh.y"
    {
      GModel::current()->classifySurfaces((yyvsp[(3) - (11)].d), (yyvsp[(5) - (11)].d), (yyvsp[(7) - (11)].d), (yyvsp[(9) - (11)].d));
    ;}
    break;

  case 288:
#line 3475 "Gmsh.y"
    {
      GModel::current()->createGeometryOfDiscreteEntities();
    ;}
    break;

  case 289:
#line 3479 "Gmsh.y"
    {
      std::vector<std::pair<int, int> > dimTags;
      ListOfShapes2VectorOfPairs((yyvsp[(3) - (4)].l), dimTags);
      GModel::current()->createGeometryOfDiscreteEntities(dimTags);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 290:
#line 3486 "Gmsh.y"
    {
      GModel::current()->renumberMeshVertices();
    ;}
    break;

  case 291:
#line 3490 "Gmsh.y"
    {
      GModel::current()->renumberMeshElements();
    ;}
    break;

  case 292:
#line 3494 "Gmsh.y"
    {
      GModel::current()->createMEdges();
    ;}
    break;

  case 293:
#line 3498 "Gmsh.y"
    {
      GModel::current()->createMFaces();
    ;}
    break;

  case 294:
#line 3502 "Gmsh.y"
    {
      syncCAD();
      GModel::current()->refineMesh(CTX::instance()->mesh.secondOrderLinear,
                                    CTX::instance()->mesh.algoSubdivide == 1,
                                    CTX::instance()->mesh.algoSubdivide == 2,
                                    CTX::instance()->mesh.algoSubdivide == 3);
    ;}
    break;

  case 295:
#line 3510 "Gmsh.y"
    {
      syncCAD();
      GModel::current()->recombineMesh();
    ;}
    break;

  case 296:
#line 3515 "Gmsh.y"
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
#line 3535 "Gmsh.y"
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
#line 3561 "Gmsh.y"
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
#line 3577 "Gmsh.y"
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
#line 3594 "Gmsh.y"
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
#line 3611 "Gmsh.y"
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
#line 3633 "Gmsh.y"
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
#line 3655 "Gmsh.y"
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
#line 3690 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->createFunction
         (std::string((yyvsp[(2) - (2)].c)), gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Redefinition of function %s", (yyvsp[(2) - (2)].c));
      skip(nullptr, "Return");
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 305:
#line 3698 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->createFunction
         (std::string((yyvsp[(2) - (2)].c)), gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Redefinition of function %s", (yyvsp[(2) - (2)].c));
      skip(nullptr, "Return");
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 306:
#line 3706 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->leaveFunction
         (&gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Error while exiting function");
    ;}
    break;

  case 307:
#line 3712 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->enterFunction
         (std::string((yyvsp[(2) - (3)].c)), &gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Unknown function '%s'", (yyvsp[(2) - (3)].c));
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 308:
#line 3719 "Gmsh.y"
    {
      if(!FunctionManager::Instance()->enterFunction
         (std::string((yyvsp[(2) - (3)].c)), &gmsh_yyin, gmsh_yyname, gmsh_yylineno))
	yymsg(0, "Unknown function '%s'", (yyvsp[(2) - (3)].c));
      Free((yyvsp[(2) - (3)].c));
    ;}
    break;

  case 309:
#line 3726 "Gmsh.y"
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
#line 3746 "Gmsh.y"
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
#line 3772 "Gmsh.y"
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
#line 3784 "Gmsh.y"
    {
      ImbricatedTest--;
      if(ImbricatedTest < 0)
        yymsg(1, "Orphan EndIf");
    ;}
    break;

  case 313:
#line 3795 "Gmsh.y"
    {
      extr = ExtrudeParams(); // (nothing kept from a previous extrusion)
    ;}
    break;

  case 314:
#line 3799 "Gmsh.y"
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

  case 315:
#line 3815 "Gmsh.y"
    {
      extr = ExtrudeParams();
    ;}
    break;

  case 316:
#line 3819 "Gmsh.y"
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

  case 317:
#line 3837 "Gmsh.y"
    {
      extr = ExtrudeParams();
    ;}
    break;

  case 318:
#line 3841 "Gmsh.y"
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

  case 319:
#line 3857 "Gmsh.y"
    {
      extr = ExtrudeParams(); // (nothing kept from a previous extrusion)
    ;}
    break;

  case 320:
#line 3861 "Gmsh.y"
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
          (regions, sources, n, h, extr.mesh.Recombine, extr.mesh.Size);
        for(auto t : tags) outDimTags.push_back(std::make_pair(3, t));
      }
      else if(extr.mesh.Size > 0.){
        yymsg(0, "MeshSize{} only applies to the automatic extrusion of volumes");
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

  case 321:
#line 3914 "Gmsh.y"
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

  case 322:
#line 3930 "Gmsh.y"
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

  case 323:
#line 3946 "Gmsh.y"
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

  case 324:
#line 3963 "Gmsh.y"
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

  case 325:
#line 3981 "Gmsh.y"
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

  case 326:
#line 4017 "Gmsh.y"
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

  case 327:
#line 4045 "Gmsh.y"
    {
      (yyval.v)[0] = 0.; (yyval.v)[1] = 0.;
    ;}
    break;

  case 328:
#line 4049 "Gmsh.y"
    {
      (yyval.v)[0] = 1.; (yyval.v)[1] = (yyvsp[(4) - (5)].d);
    ;}
    break;

  case 329:
#line 4053 "Gmsh.y"
    {
      (yyval.v)[0] = 2.; (yyval.v)[1] = (yyvsp[(4) - (5)].d);
    ;}
    break;

  case 330:
#line 4060 "Gmsh.y"
    {
    ;}
    break;

  case 331:
#line 4063 "Gmsh.y"
    {
    ;}
    break;

  case 332:
#line 4068 "Gmsh.y"
    {
      (yyval.i) = 0;
    ;}
    break;

  case 333:
#line 4072 "Gmsh.y"
    {
      (yyval.i) = 1;
    ;}
    break;

  case 334:
#line 4079 "Gmsh.y"
    {
      // (Layers{0} disables the layers)
      if(!(int)(yyvsp[(3) - (5)].d))
        extr.mesh.ExtrudeMesh = false;
      else if(!extr.setLayers({(int)(yyvsp[(3) - (5)].d)}, {}))
        yymsg(0, "Wrong layer definition");
    ;}
    break;

  case 335:
#line 4087 "Gmsh.y"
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

  case 336:
#line 4106 "Gmsh.y"
    {
      if((yyvsp[(3) - (5)].d) <= 0.)
        yymsg(0, "Wrong extrusion element size %g", (yyvsp[(3) - (5)].d));
      else
        extr.mesh.Size = (yyvsp[(3) - (5)].d);
    ;}
    break;

  case 337:
#line 4113 "Gmsh.y"
    {
      extr.mesh.ScaleLast = true;
    ;}
    break;

  case 338:
#line 4117 "Gmsh.y"
    {
      extr.mesh.Recombine = true;
    ;}
    break;

  case 339:
#line 4121 "Gmsh.y"
    {
      extr.mesh.Recombine = (yyvsp[(2) - (3)].d) ? true : false;
    ;}
    break;

  case 340:
#line 4125 "Gmsh.y"
    {
      quadTriIgnored();
    ;}
    break;

  case 341:
#line 4129 "Gmsh.y"
    {
      quadTriIgnored();
    ;}
    break;

  case 342:
#line 4133 "Gmsh.y"
    {
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(6) - (9)].l), tags);
      int num = (int)(yyvsp[(3) - (9)].d);
      GModel::current()->getGEOInternals()->addDiscreteSurface(num);
      extr.mesh.Holes[num].first = (yyvsp[(8) - (9)].d);
      extr.mesh.Holes[num].second = tags;
      List_Delete((yyvsp[(6) - (9)].l));
    ;}
    break;

  case 343:
#line 4142 "Gmsh.y"
    {
      if(!strcmp((yyvsp[(2) - (6)].c), "Index"))
        extr.mesh.BoundaryLayerIndex = (yyvsp[(4) - (6)].d);
      else if(!strcmp((yyvsp[(2) - (6)].c), "View")){
#if defined(HAVE_POST)
        extr.mesh.ViewIndex = PView::getListIndex((int)(yyvsp[(4) - (6)].d));
#else
        extr.mesh.ViewIndex = (int)(yyvsp[(4) - (6)].d);
#endif
      }
      Free((yyvsp[(2) - (6)].c));
    ;}
    break;

  case 344:
#line 4159 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Union; ;}
    break;

  case 345:
#line 4160 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Intersection; ;}
    break;

  case 346:
#line 4161 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Difference; ;}
    break;

  case 347:
#line 4162 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Section; ;}
    break;

  case 348:
#line 4163 "Gmsh.y"
    { (yyval.i) = OCC_Internals::Fragments; ;}
    break;

  case 349:
#line 4167 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 350:
#line 4168 "Gmsh.y"
    { (yyval.i) = 1; ;}
    break;

  case 351:
#line 4169 "Gmsh.y"
    { (yyval.i) = 2; ;}
    break;

  case 352:
#line 4170 "Gmsh.y"
    { (yyval.i) = (yyvsp[(2) - (3)].d) ? 1 : 0; ;}
    break;

  case 353:
#line 4171 "Gmsh.y"
    { (yyval.i) = (yyvsp[(3) - (4)].d) ? 2 : 0; ;}
    break;

  case 354:
#line 4176 "Gmsh.y"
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
          r = d->booleanFragments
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

  case 355:
#line 4217 "Gmsh.y"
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

  case 356:
#line 4244 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteClassify((yyvsp[(3) - (7)].l), (yyvsp[(6) - (7)].d), M_PI, (yyval.l));
      List_Delete((yyvsp[(3) - (7)].l));
    ;}
    break;

  case 357:
#line 4250 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteClassify((yyvsp[(3) - (9)].l), (yyvsp[(6) - (9)].d), (yyvsp[(8) - (9)].d), (yyval.l));
      List_Delete((yyvsp[(3) - (9)].l));
    ;}
    break;

  case 358:
#line 4256 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteShapeFromFile((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].d), M_PI, -1., (yyval.l));
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 359:
#line 4262 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteShapeFromFile((yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].d), (yyvsp[(7) - (8)].d), -1., (yyval.l));
      Free((yyvsp[(3) - (8)].c));
    ;}
    break;

  case 360:
#line 4268 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(Shape));
      DiscreteShapeFromFile((yyvsp[(3) - (10)].c), (yyvsp[(5) - (10)].d), (yyvsp[(7) - (10)].d), (yyvsp[(9) - (10)].d), (yyval.l));
      Free((yyvsp[(3) - (10)].c));
    ;}
    break;

  case 361:
#line 4278 "Gmsh.y"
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
          r = d->booleanFragments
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

  case 362:
#line 4316 "Gmsh.y"
    {
      (yyval.v)[0] = (yyval.v)[1] = 1.;
    ;}
    break;

  case 363:
#line 4320 "Gmsh.y"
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

  case 364:
#line 4332 "Gmsh.y"
    {
      (yyval.i) = -1; // left
    ;}
    break;

  case 365:
#line 4336 "Gmsh.y"
    {
      (yyval.i) = transfiniteSurfaceArrangement((yyvsp[(1) - (1)].c));
      Free((yyvsp[(1) - (1)].c));
    ;}
    break;

  case 368:
#line 4348 "Gmsh.y"
    {
     (yyval.l) = List_Create(1, 1, sizeof(double));
   ;}
    break;

  case 369:
#line 4352 "Gmsh.y"
    {
     (yyval.l) = (yyvsp[(2) - (2)].l);
   ;}
    break;

  case 370:
#line 4357 "Gmsh.y"
    {
      (yyval.i) = 45;
    ;}
    break;

  case 371:
#line 4361 "Gmsh.y"
    {
      (yyval.i) = (int)(yyvsp[(2) - (2)].d);
    ;}
    break;

  case 372:
#line 4367 "Gmsh.y"
    {
      (yyval.l) = List_Create(1, 1, sizeof(double));
    ;}
    break;

  case 373:
#line 4371 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (2)].l);
    ;}
    break;

  case 374:
#line 4378 "Gmsh.y"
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
#line 4401 "Gmsh.y"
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
#line 4420 "Gmsh.y"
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

  case 377:
#line 4464 "Gmsh.y"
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
#line 4509 "Gmsh.y"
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
#line 4549 "Gmsh.y"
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
#line 4569 "Gmsh.y"
    {
      quadTriIgnored();
      if((yyvsp[(2) - (3)].l)) List_Delete((yyvsp[(2) - (3)].l));
    ;}
    break;

  case 381:
#line 4574 "Gmsh.y"
    {
      int dim = (int)(yyvsp[(2) - (8)].i);
      int tag = (int)(yyvsp[(4) - (8)].d);
      int new_tag = (int)(yyvsp[(6) - (8)].d);
      GModel::current()->changeEntityTag(dim, tag, new_tag);
    ;}
    break;

  case 382:
#line 4581 "Gmsh.y"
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
#line 4592 "Gmsh.y"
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
#line 4607 "Gmsh.y"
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
#line 4622 "Gmsh.y"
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
#line 4650 "Gmsh.y"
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
#line 4674 "Gmsh.y"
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
#line 4699 "Gmsh.y"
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
#line 4731 "Gmsh.y"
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
#line 4759 "Gmsh.y"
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
#line 4785 "Gmsh.y"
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
#line 4811 "Gmsh.y"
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
#line 4837 "Gmsh.y"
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
#line 4863 "Gmsh.y"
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
#line 4884 "Gmsh.y"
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
#line 4896 "Gmsh.y"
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
#line 4942 "Gmsh.y"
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
#line 4992 "Gmsh.y"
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
#line 5003 "Gmsh.y"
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
#line 5015 "Gmsh.y"
    {
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(3) - (4)].l), tags);
      GModel::current()->getGEOInternals()->setCompoundMesh((yyvsp[(2) - (4)].i), tags);
      List_Delete((yyvsp[(3) - (4)].l));
    ;}
    break;

  case 401:
#line 5021 "Gmsh.y"
    {
      std::vector<int> tags; ListOfDouble2Vector((yyvsp[(3) - (6)].l), tags);
      tags.push_back(- (int) (yyvsp[(5) - (6)].d));
      GModel::current()->getGEOInternals()->setCompoundMesh((yyvsp[(2) - (6)].i), tags);
      List_Delete((yyvsp[(3) - (6)].l));
    ;}
    break;

  case 402:
#line 5033 "Gmsh.y"
    {
      if(gmsh_yyfactory == "OpenCASCADE" && GModel::current()->getOCCInternals())
        GModel::current()->getOCCInternals()->removeAllDuplicates();
      else
        GModel::current()->getGEOInternals()->removeAllDuplicates();
    ;}
    break;

  case 403:
#line 5040 "Gmsh.y"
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
#line 5055 "Gmsh.y"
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
#line 5064 "Gmsh.y"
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
#line 5086 "Gmsh.y"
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
#line 5119 "Gmsh.y"
    {
      DiscreteRecognize((yyvsp[(3) - (5)].l), -1.);
      List_Delete((yyvsp[(3) - (5)].l));
    ;}
    break;

  case 408:
#line 5124 "Gmsh.y"
    {
      DiscreteRecognize((yyvsp[(3) - (8)].l), (yyvsp[(6) - (8)].d));
      List_Delete((yyvsp[(3) - (8)].l));
    ;}
    break;

  case 409:
#line 5129 "Gmsh.y"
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

  case 410:
#line 5158 "Gmsh.y"
    { (yyval.c) = (char*)"Homology"; ;}
    break;

  case 411:
#line 5159 "Gmsh.y"
    { (yyval.c) = (char*)"Cohomology"; ;}
    break;

  case 412:
#line 5160 "Gmsh.y"
    { (yyval.c) = (char*)"Betti"; ;}
    break;

  case 413:
#line 5165 "Gmsh.y"
    {
      std::vector<int> domain, subdomain, dim;
      for(int i = 0; i < 4; i++) dim.push_back(i);
      GModel::current()->addHomologyRequest((yyvsp[(1) - (2)].c), domain, subdomain, dim);
    ;}
    break;

  case 414:
#line 5171 "Gmsh.y"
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

  case 415:
#line 5183 "Gmsh.y"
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

  case 416:
#line 5201 "Gmsh.y"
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

  case 417:
#line 5228 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (1)].d);           ;}
    break;

  case 418:
#line 5229 "Gmsh.y"
    { (yyval.d) = (yyvsp[(2) - (3)].d);           ;}
    break;

  case 419:
#line 5230 "Gmsh.y"
    { (yyval.d) = -(yyvsp[(2) - (2)].d);          ;}
    break;

  case 420:
#line 5231 "Gmsh.y"
    { (yyval.d) = (yyvsp[(2) - (2)].d);           ;}
    break;

  case 421:
#line 5232 "Gmsh.y"
    { (yyval.d) = !(yyvsp[(2) - (2)].d);          ;}
    break;

  case 422:
#line 5233 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) - (yyvsp[(3) - (3)].d);      ;}
    break;

  case 423:
#line 5234 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) + (yyvsp[(3) - (3)].d);      ;}
    break;

  case 424:
#line 5235 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) * (yyvsp[(3) - (3)].d);      ;}
    break;

  case 425:
#line 5237 "Gmsh.y"
    {
      if(!(yyvsp[(3) - (3)].d))
	yymsg(0, "Division by zero in '%g / %g'", (yyvsp[(1) - (3)].d), (yyvsp[(3) - (3)].d));
      else
	(yyval.d) = (yyvsp[(1) - (3)].d) / (yyvsp[(3) - (3)].d);
    ;}
    break;

  case 426:
#line 5243 "Gmsh.y"
    { (yyval.d) = (int)(yyvsp[(1) - (3)].d) | (int)(yyvsp[(3) - (3)].d); ;}
    break;

  case 427:
#line 5244 "Gmsh.y"
    { (yyval.d) = (int)(yyvsp[(1) - (3)].d) & (int)(yyvsp[(3) - (3)].d); ;}
    break;

  case 428:
#line 5245 "Gmsh.y"
    { (yyval.d) = (int)(yyvsp[(1) - (3)].d) % (int)(yyvsp[(3) - (3)].d); ;}
    break;

  case 429:
#line 5246 "Gmsh.y"
    { (yyval.d) = pow((yyvsp[(1) - (3)].d), (yyvsp[(3) - (3)].d));  ;}
    break;

  case 430:
#line 5247 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) < (yyvsp[(3) - (3)].d);      ;}
    break;

  case 431:
#line 5248 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) > (yyvsp[(3) - (3)].d);      ;}
    break;

  case 432:
#line 5249 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) <= (yyvsp[(3) - (3)].d);     ;}
    break;

  case 433:
#line 5250 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) >= (yyvsp[(3) - (3)].d);     ;}
    break;

  case 434:
#line 5251 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) == (yyvsp[(3) - (3)].d);     ;}
    break;

  case 435:
#line 5252 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) != (yyvsp[(3) - (3)].d);     ;}
    break;

  case 436:
#line 5253 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) && (yyvsp[(3) - (3)].d);     ;}
    break;

  case 437:
#line 5254 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (3)].d) || (yyvsp[(3) - (3)].d);     ;}
    break;

  case 438:
#line 5255 "Gmsh.y"
    { (yyval.d) = ((int)(yyvsp[(1) - (3)].d) >> (int)(yyvsp[(3) - (3)].d)); ;}
    break;

  case 439:
#line 5256 "Gmsh.y"
    { (yyval.d) = ((int)(yyvsp[(1) - (3)].d) << (int)(yyvsp[(3) - (3)].d)); ;}
    break;

  case 440:
#line 5257 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (5)].d) ? (yyvsp[(3) - (5)].d) : (yyvsp[(5) - (5)].d); ;}
    break;

  case 441:
#line 5258 "Gmsh.y"
    { (yyval.d) = ((yyvsp[(3) - (4)].d) < 0) ? 0 : 1; ;}
    break;

  case 442:
#line 5259 "Gmsh.y"
    { (yyval.d) = exp((yyvsp[(3) - (4)].d));      ;}
    break;

  case 443:
#line 5260 "Gmsh.y"
    { (yyval.d) = log((yyvsp[(3) - (4)].d));      ;}
    break;

  case 444:
#line 5261 "Gmsh.y"
    { (yyval.d) = log10((yyvsp[(3) - (4)].d));    ;}
    break;

  case 445:
#line 5262 "Gmsh.y"
    { (yyval.d) = sqrt((yyvsp[(3) - (4)].d));     ;}
    break;

  case 446:
#line 5263 "Gmsh.y"
    { (yyval.d) = sin((yyvsp[(3) - (4)].d));      ;}
    break;

  case 447:
#line 5264 "Gmsh.y"
    { (yyval.d) = asin((yyvsp[(3) - (4)].d));     ;}
    break;

  case 448:
#line 5265 "Gmsh.y"
    { (yyval.d) = cos((yyvsp[(3) - (4)].d));      ;}
    break;

  case 449:
#line 5266 "Gmsh.y"
    { (yyval.d) = acos((yyvsp[(3) - (4)].d));     ;}
    break;

  case 450:
#line 5267 "Gmsh.y"
    { (yyval.d) = tan((yyvsp[(3) - (4)].d));      ;}
    break;

  case 451:
#line 5268 "Gmsh.y"
    { (yyval.d) = atan((yyvsp[(3) - (4)].d));     ;}
    break;

  case 452:
#line 5269 "Gmsh.y"
    { (yyval.d) = atan2((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d));;}
    break;

  case 453:
#line 5270 "Gmsh.y"
    { (yyval.d) = sinh((yyvsp[(3) - (4)].d));     ;}
    break;

  case 454:
#line 5271 "Gmsh.y"
    { (yyval.d) = cosh((yyvsp[(3) - (4)].d));     ;}
    break;

  case 455:
#line 5272 "Gmsh.y"
    { (yyval.d) = tanh((yyvsp[(3) - (4)].d));     ;}
    break;

  case 456:
#line 5273 "Gmsh.y"
    { (yyval.d) = fabs((yyvsp[(3) - (4)].d));     ;}
    break;

  case 457:
#line 5274 "Gmsh.y"
    { (yyval.d) = std::abs((yyvsp[(3) - (4)].d)); ;}
    break;

  case 458:
#line 5275 "Gmsh.y"
    { (yyval.d) = floor((yyvsp[(3) - (4)].d));    ;}
    break;

  case 459:
#line 5276 "Gmsh.y"
    { (yyval.d) = ceil((yyvsp[(3) - (4)].d));     ;}
    break;

  case 460:
#line 5277 "Gmsh.y"
    { (yyval.d) = floor((yyvsp[(3) - (4)].d) + 0.5); ;}
    break;

  case 461:
#line 5278 "Gmsh.y"
    { (yyval.d) = fmod((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 462:
#line 5279 "Gmsh.y"
    { (yyval.d) = fmod((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 463:
#line 5280 "Gmsh.y"
    { (yyval.d) = sqrt((yyvsp[(3) - (6)].d) * (yyvsp[(3) - (6)].d) + (yyvsp[(5) - (6)].d) * (yyvsp[(5) - (6)].d)); ;}
    break;

  case 464:
#line 5281 "Gmsh.y"
    { (yyval.d) = (yyvsp[(3) - (4)].d) * (double)rand() / (double)RAND_MAX; ;}
    break;

  case 465:
#line 5282 "Gmsh.y"
    { (yyval.d) = std::max((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 466:
#line 5283 "Gmsh.y"
    { (yyval.d) = std::min((yyvsp[(3) - (6)].d), (yyvsp[(5) - (6)].d)); ;}
    break;

  case 467:
#line 5292 "Gmsh.y"
    { (yyval.d) = (yyvsp[(1) - (1)].d); ;}
    break;

  case 468:
#line 5293 "Gmsh.y"
    { (yyval.d) = 3.141592653589793; ;}
    break;

  case 469:
#line 5294 "Gmsh.y"
    { (yyval.d) = (double)ImbricatedTest; ;}
    break;

  case 470:
#line 5295 "Gmsh.y"
    { (yyval.d) = Msg::GetCommRank(); ;}
    break;

  case 471:
#line 5296 "Gmsh.y"
    { (yyval.d) = Msg::GetCommSize(); ;}
    break;

  case 472:
#line 5297 "Gmsh.y"
    { (yyval.d) = GetGmshMajorVersion(); ;}
    break;

  case 473:
#line 5298 "Gmsh.y"
    { (yyval.d) = GetGmshMinorVersion(); ;}
    break;

  case 474:
#line 5299 "Gmsh.y"
    { (yyval.d) = GetGmshPatchVersion(); ;}
    break;

  case 475:
#line 5300 "Gmsh.y"
    { (yyval.d) = Cpu(); ;}
    break;

  case 476:
#line 5301 "Gmsh.y"
    { (yyval.d) = GetMemoryUsage()/1024./1024.; ;}
    break;

  case 477:
#line 5302 "Gmsh.y"
    { (yyval.d) = TotalRam(); ;}
    break;

  case 478:
#line 5307 "Gmsh.y"
    { init_options(); ;}
    break;

  case 479:
#line 5309 "Gmsh.y"
    {
      std::vector<double> val(1, (yyvsp[(3) - (6)].d));
      Msg::ExchangeOnelabParameter("", val, floatOptions, charOptions);
      (yyval.d) = val[0];
    ;}
    break;

  case 480:
#line 5315 "Gmsh.y"
    {
      (yyval.d) = (yyvsp[(1) - (1)].d);
    ;}
    break;

  case 481:
#line 5319 "Gmsh.y"
    {
      (yyval.d) = Msg::GetOnelabNumber((yyvsp[(3) - (4)].c));
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 482:
#line 5324 "Gmsh.y"
    {
      (yyval.d) = Msg::GetOnelabNumber((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].d));
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 483:
#line 5329 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(1) - (1)].c2).char1, (yyvsp[(1) - (1)].c2).char2);
    ;}
    break;

  case 484:
#line 5333 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float(nullptr, (yyvsp[(1) - (4)].c), 2, (int)(yyvsp[(3) - (4)].d));
    ;}
    break;

  case 485:
#line 5337 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float(nullptr, (yyvsp[(1) - (4)].c), 2, (int)(yyvsp[(3) - (4)].d));
    ;}
    break;

  case 486:
#line 5341 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(3) - (4)].c2).char1, (yyvsp[(3) - (4)].c2).char2, 1, 0, 0., 1);
    ;}
    break;

  case 487:
#line 5345 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(3) - (6)].c2).char1, (yyvsp[(3) - (6)].c2).char2, (yyvsp[(5) - (6)].c), 0, 0., 1);
    ;}
    break;

  case 488:
#line 5349 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(3) - (5)].c2).char1, (yyvsp[(3) - (5)].c2).char2, 1, 0, (yyvsp[(4) - (5)].d), 2);
    ;}
    break;

  case 489:
#line 5353 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(3) - (7)].c2).char1, (yyvsp[(3) - (7)].c2).char2, (yyvsp[(5) - (7)].c), 0, (yyvsp[(6) - (7)].d), 2);
    ;}
    break;

  case 490:
#line 5357 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_Float((yyvsp[(3) - (8)].c2).char1, (yyvsp[(3) - (8)].c2).char2, 2, (int)(yyvsp[(5) - (8)].d), (yyvsp[(7) - (8)].d), 2);
    ;}
    break;

  case 491:
#line 5361 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(3) - (10)].c2).char1, (yyvsp[(3) - (10)].c2).char2, (yyvsp[(5) - (10)].c), (int)(yyvsp[(7) - (10)].d), (yyvsp[(9) - (10)].d), 2);
    ;}
    break;

  case 492:
#line 5365 "Gmsh.y"
    {
      std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(3) - (4)].c));
      (yyval.d) = !StatFile(tmp);
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 493:
#line 5371 "Gmsh.y"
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

  case 494:
#line 5386 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float_getDim((yyvsp[(2) - (6)].c2).char1, (yyvsp[(2) - (6)].c2).char2, (yyvsp[(4) - (6)].c));
    ;}
    break;

  case 495:
#line 5390 "Gmsh.y"
    {
      std::string struct_namespace((yyvsp[(3) - (4)].c));
      (yyval.d) = (double)gmsh_yynamespaces[struct_namespace].size();
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 496:
#line 5396 "Gmsh.y"
    {
      std::string struct_namespace(std::string(""));
      (yyval.d) = (double)gmsh_yynamespaces[struct_namespace].size();
    ;}
    break;

  case 497:
#line 5401 "Gmsh.y"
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

  case 498:
#line 5420 "Gmsh.y"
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

  case 499:
#line 5440 "Gmsh.y"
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

  case 500:
#line 5461 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float(nullptr, (yyvsp[(1) - (3)].c), (yyvsp[(3) - (3)].c));
    ;}
    break;

  case 501:
#line 5465 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c), (yyvsp[(5) - (5)].c));
    ;}
    break;

  case 502:
#line 5469 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float(nullptr, (yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].c), (int)(yyvsp[(5) - (6)].d));
    ;}
    break;

  case 503:
#line 5473 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(1) - (8)].c), (yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].c), (int)(yyvsp[(7) - (8)].d));
    ;}
    break;

  case 504:
#line 5477 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float(nullptr, (yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].c), (int)(yyvsp[(5) - (6)].d));
    ;}
    break;

  case 505:
#line 5481 "Gmsh.y"
    {
      (yyval.d) = treat_Struct_FullName_dot_tSTRING_Float((yyvsp[(1) - (8)].c), (yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].c), (int)(yyvsp[(7) - (8)].d));
    ;}
    break;

  case 506:
#line 5485 "Gmsh.y"
    {
      NumberOption(GMSH_GET, (yyvsp[(1) - (6)].c), (int)(yyvsp[(3) - (6)].d), (yyvsp[(6) - (6)].c), (yyval.d));
      Free((yyvsp[(1) - (6)].c)); Free((yyvsp[(6) - (6)].c));
    ;}
    break;

  case 507:
#line 5490 "Gmsh.y"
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

  case 508:
#line 5500 "Gmsh.y"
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

  case 509:
#line 5510 "Gmsh.y"
    {
      (yyval.d) = Msg::GetValue((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].d));
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 510:
#line 5515 "Gmsh.y"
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

  case 511:
#line 5526 "Gmsh.y"
    {
      std::string s((yyvsp[(3) - (6)].c)), substr((yyvsp[(5) - (6)].c));
      if(s.find(substr) != std::string::npos)
        (yyval.d) = 1.;
      else
        (yyval.d) = 0.;
      Free((yyvsp[(3) - (6)].c)); Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 512:
#line 5535 "Gmsh.y"
    {
      (yyval.d) = strlen((yyvsp[(3) - (4)].c));
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 513:
#line 5540 "Gmsh.y"
    {
      (yyval.d) = strcmp((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].c));
      Free((yyvsp[(3) - (6)].c)); Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 514:
#line 5545 "Gmsh.y"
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

  case 515:
#line 5572 "Gmsh.y"
    { (yyval.d) = 0.; ;}
    break;

  case 516:
#line 5574 "Gmsh.y"
    { (yyval.d) = (yyvsp[(2) - (2)].d);;}
    break;

  case 517:
#line 5579 "Gmsh.y"
    { (yyval.c) = nullptr; ;}
    break;

  case 518:
#line 5581 "Gmsh.y"
    { (yyval.c) = (yyvsp[(2) - (2)].c);;}
    break;

  case 519:
#line 5586 "Gmsh.y"
    {
      std::string struct_namespace((yyvsp[(2) - (3)].c2).char1? (yyvsp[(2) - (3)].c2).char1 : std::string("")),
        struct_name((yyvsp[(2) - (3)].c2).char2);
      init_options
        (gmsh_yynamespaces.getMember_ValMax(struct_namespace, struct_name));
    ;}
    break;

  case 520:
#line 5593 "Gmsh.y"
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

  case 521:
#line 5609 "Gmsh.y"
    { (yyval.c2).char1 = nullptr; (yyval.c2).char2 = (yyvsp[(1) - (1)].c); ;}
    break;

  case 522:
#line 5611 "Gmsh.y"
    { (yyval.c2).char1 = (yyvsp[(1) - (3)].c); (yyval.c2).char2 = (yyvsp[(3) - (3)].c); ;}
    break;

  case 523:
#line 5616 "Gmsh.y"
    { (yyval.i) = 99; ;}
    break;

  case 524:
#line 5618 "Gmsh.y"
    { (yyval.i) = (int)(yyvsp[(2) - (2)].d); ;}
    break;

  case 525:
#line 5623 "Gmsh.y"
    { (yyval.i) = 0; ;}
    break;

  case 526:
#line 5625 "Gmsh.y"
    { (yyval.i) = (yyvsp[(2) - (3)].i); ;}
    break;

  case 527:
#line 5630 "Gmsh.y"
    {
      memcpy((yyval.v), (yyvsp[(1) - (1)].v), 5 * sizeof(double));
    ;}
    break;

  case 528:
#line 5634 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = -(yyvsp[(2) - (2)].v)[i];
    ;}
    break;

  case 529:
#line 5638 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = (yyvsp[(2) - (2)].v)[i];
    ;}
    break;

  case 530:
#line 5642 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = (yyvsp[(1) - (3)].v)[i] - (yyvsp[(3) - (3)].v)[i];
    ;}
    break;

  case 531:
#line 5646 "Gmsh.y"
    {
      for(int i = 0; i < 5; i++) (yyval.v)[i] = (yyvsp[(1) - (3)].v)[i] + (yyvsp[(3) - (3)].v)[i];
    ;}
    break;

  case 532:
#line 5653 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (11)].d);  (yyval.v)[1] = (yyvsp[(4) - (11)].d);  (yyval.v)[2] = (yyvsp[(6) - (11)].d);  (yyval.v)[3] = (yyvsp[(8) - (11)].d); (yyval.v)[4] = (yyvsp[(10) - (11)].d);
    ;}
    break;

  case 533:
#line 5657 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (9)].d);  (yyval.v)[1] = (yyvsp[(4) - (9)].d);  (yyval.v)[2] = (yyvsp[(6) - (9)].d);  (yyval.v)[3] = (yyvsp[(8) - (9)].d); (yyval.v)[4] = 1.0;
    ;}
    break;

  case 534:
#line 5661 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (7)].d);  (yyval.v)[1] = (yyvsp[(4) - (7)].d);  (yyval.v)[2] = (yyvsp[(6) - (7)].d);  (yyval.v)[3] = 0.0; (yyval.v)[4] = 1.0;
    ;}
    break;

  case 535:
#line 5665 "Gmsh.y"
    {
      (yyval.v)[0] = (yyvsp[(2) - (7)].d);  (yyval.v)[1] = (yyvsp[(4) - (7)].d);  (yyval.v)[2] = (yyvsp[(6) - (7)].d);  (yyval.v)[3] = 0.0; (yyval.v)[4] = 1.0;
    ;}
    break;

  case 536:
#line 5672 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(List_T*));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].l)));
    ;}
    break;

  case 537:
#line 5677 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].l)));
    ;}
    break;

  case 538:
#line 5684 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].d)));
    ;}
    break;

  case 539:
#line 5689 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(1) - (1)].l);
    ;}
    break;

  case 540:
#line 5693 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
    ;}
    break;

  case 541:
#line 5697 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (3)].l);
    ;}
    break;

  case 542:
#line 5701 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) = - (*pd);
      }
    ;}
    break;

  case 543:
#line 5709 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(4) - (5)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) *= (yyvsp[(1) - (5)].d);
      }
    ;}
    break;

  case 544:
#line 5720 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
    ;}
    break;

  case 545:
#line 5724 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (3)].l);
    ;}
    break;

  case 546:
#line 5728 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) = - (*pd);
      }
    ;}
    break;

  case 547:
#line 5739 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(1) - (1)].l);
    ;}
    break;

  case 548:
#line 5743 "Gmsh.y"
    {
      (yyval.l) = 0;
    ;}
    break;

  case 549:
#line 5747 "Gmsh.y"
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

  case 550:
#line 5761 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (2)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) = - (*pd);
      }
    ;}
    break;

  case 551:
#line 5769 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (3)].l);
      for(int i = 0; i < List_Nbr((yyval.l)); i++){
	double *pd = (double*)List_Pointer((yyval.l), i);
	(*pd) *= (yyvsp[(1) - (3)].d);
      }
    ;}
    break;

  case 552:
#line 5777 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      for(double d = (yyvsp[(1) - (3)].d); ((yyvsp[(1) - (3)].d) < (yyvsp[(3) - (3)].d)) ? (d <= (yyvsp[(3) - (3)].d)) : (d >= (yyvsp[(3) - (3)].d));
          ((yyvsp[(1) - (3)].d) < (yyvsp[(3) - (3)].d)) ? (d += 1.) : (d -= 1.))
	List_Add((yyval.l), &d);
    ;}
    break;

  case 553:
#line 5784 "Gmsh.y"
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

  case 554:
#line 5794 "Gmsh.y"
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

  case 555:
#line 5817 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags(0, (yyval.l));
    ;}
    break;

  case 556:
#line 5822 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags(0, (yyval.l));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 557:
#line 5828 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags((yyvsp[(1) - (4)].i), (yyval.l));
    ;}
    break;

  case 558:
#line 5833 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getAllElementaryTags((yyvsp[(1) - (2)].i), (yyval.l));
      Free((yyvsp[(2) - (2)].c));
    ;}
    break;

  case 559:
#line 5839 "Gmsh.y"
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

  case 560:
#line 5850 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getElementaryTagsForPhysicalNames((yyvsp[(2) - (5)].i), (yyvsp[(4) - (5)].l), (yyval.l));
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 561:
#line 5856 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getParentTags((yyvsp[(2) - (3)].i), (yyvsp[(3) - (3)].l), (yyval.l));
      List_Delete((yyvsp[(3) - (3)].l));
    ;}
    break;

  case 562:
#line 5862 "Gmsh.y"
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

  case 563:
#line 5876 "Gmsh.y"
    {
      (yyval.l) = List_Create(10, 10, sizeof(double));
      getBoundingBox((yyvsp[(2) - (5)].i), (yyvsp[(4) - (5)].l), (yyval.l));
      List_Delete((yyvsp[(4) - (5)].l));
    ;}
    break;

  case 564:
#line 5882 "Gmsh.y"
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

  case 565:
#line 5894 "Gmsh.y"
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

  case 566:
#line 5908 "Gmsh.y"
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

  case 567:
#line 5921 "Gmsh.y"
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

  case 568:
#line 5947 "Gmsh.y"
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

  case 569:
#line 5966 "Gmsh.y"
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

  case 570:
#line 5982 "Gmsh.y"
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

  case 571:
#line 5997 "Gmsh.y"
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

  case 572:
#line 6013 "Gmsh.y"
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

  case 573:
#line 6030 "Gmsh.y"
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

  case 574:
#line 6040 "Gmsh.y"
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

  case 575:
#line 6050 "Gmsh.y"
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
#line 6060 "Gmsh.y"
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

  case 577:
#line 6072 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfFloat(nullptr, (yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c));
    ;}
    break;

  case 578:
#line 6076 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfFloat((yyvsp[(1) - (7)].c), (yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].c));
    ;}
    break;

  case 579:
#line 6081 "Gmsh.y"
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

  case 580:
#line 6093 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
    ;}
    break;

  case 581:
#line 6097 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(3) - (4)].l);
    ;}
    break;

  case 582:
#line 6101 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(4) - (6)].l);
    ;}
    break;

  case 583:
#line 6105 "Gmsh.y"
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

  case 584:
#line 6123 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(double));
      for(int i = 0; i < (int)(yyvsp[(7) - (8)].d); i++) {
	double d = (yyvsp[(3) - (8)].d) + ((yyvsp[(5) - (8)].d)-(yyvsp[(3) - (8)].d))*(double)i/((yyvsp[(7) - (8)].d)-1);
	List_Add((yyval.l), &d);
      }
    ;}
    break;

  case 585:
#line 6131 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(double));
      for(int i = 0; i < (int)(yyvsp[(7) - (8)].d); i++) {
	double d = pow(10,(yyvsp[(3) - (8)].d) + ((yyvsp[(5) - (8)].d)-(yyvsp[(3) - (8)].d))*(double)i/((yyvsp[(7) - (8)].d)-1));
	List_Add((yyval.l), &d);
      }
    ;}
    break;

  case 586:
#line 6139 "Gmsh.y"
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

  case 587:
#line 6168 "Gmsh.y"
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

  case 588:
#line 6178 "Gmsh.y"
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

  case 589:
#line 6194 "Gmsh.y"
    {
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (4)].l)); i++){
        double *d = (double*)List_Pointer((yyvsp[(3) - (4)].l), i);
        *d = std::abs(*d);
      }
      (yyval.l) = (yyvsp[(3) - (4)].l);
    ;}
    break;

  case 590:
#line 6205 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(double));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].d)));
    ;}
    break;

  case 591:
#line 6210 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(1) - (1)].l);
    ;}
    break;

  case 592:
#line 6214 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].d)));
    ;}
    break;

  case 593:
#line 6218 "Gmsh.y"
    {
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (3)].l)); i++){
	double d;
	List_Read((yyvsp[(3) - (3)].l), i, &d);
	List_Add((yyval.l), &d);
      }
      List_Delete((yyvsp[(3) - (3)].l));
    ;}
    break;

  case 594:
#line 6230 "Gmsh.y"
    {
      (yyval.l) = List_Create(2, 1, sizeof(char*));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].c)));
    ;}
    break;

  case 595:
#line 6235 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].c)));
    ;}
    break;

  case 596:
#line 6242 "Gmsh.y"
    {
      (yyval.u) = CTX::instance()->packColor((int)(yyvsp[(2) - (9)].d), (int)(yyvsp[(4) - (9)].d), (int)(yyvsp[(6) - (9)].d), (int)(yyvsp[(8) - (9)].d));
    ;}
    break;

  case 597:
#line 6246 "Gmsh.y"
    {
      (yyval.u) = CTX::instance()->packColor((int)(yyvsp[(2) - (7)].d), (int)(yyvsp[(4) - (7)].d), (int)(yyvsp[(6) - (7)].d), 255);
    ;}
    break;

  case 598:
#line 6258 "Gmsh.y"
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

  case 599:
#line 6275 "Gmsh.y"
    {
      unsigned int val = 0;
      ColorOption(GMSH_GET, (yyvsp[(1) - (5)].c), 0, (yyvsp[(5) - (5)].c), val);
      (yyval.u) = val;
      Free((yyvsp[(1) - (5)].c)); Free((yyvsp[(5) - (5)].c));
    ;}
    break;

  case 600:
#line 6285 "Gmsh.y"
    {
      (yyval.l) = (yyvsp[(2) - (3)].l);
    ;}
    break;

  case 601:
#line 6289 "Gmsh.y"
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

  case 602:
#line 6304 "Gmsh.y"
    {
      (yyval.l) = List_Create(256, 10, sizeof(unsigned int));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].u)));
    ;}
    break;

  case 603:
#line 6309 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].u)));
    ;}
    break;

  case 604:
#line 6316 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(1) - (1)].c);
    ;}
    break;

  case 605:
#line 6320 "Gmsh.y"
    {
      // No need to extend to Struct_FullName (a Tag is not a String)
      (yyval.c) = treat_Struct_FullName_String(nullptr, (yyvsp[(1) - (1)].c));
    ;}
    break;

  case 606:
#line 6325 "Gmsh.y"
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

  case 607:
#line 6339 "Gmsh.y"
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

  case 608:
#line 6353 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String(nullptr, (yyvsp[(1) - (3)].c), (yyvsp[(3) - (3)].c));
    ;}
    break;

  case 609:
#line 6357 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String((yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c), (yyvsp[(5) - (5)].c));
    ;}
    break;

  case 610:
#line 6361 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String(nullptr, (yyvsp[(1) - (6)].c), (yyvsp[(3) - (6)].c), (int)(yyvsp[(5) - (6)].d));
    ;}
    break;

  case 611:
#line 6365 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String((yyvsp[(1) - (8)].c), (yyvsp[(3) - (8)].c), (yyvsp[(5) - (8)].c), (int)(yyvsp[(7) - (8)].d));
    ;}
    break;

  case 612:
#line 6369 "Gmsh.y"
    {
      std::string out;
      StringOption(GMSH_GET, (yyvsp[(1) - (6)].c), (int)(yyvsp[(3) - (6)].d), (yyvsp[(6) - (6)].c), out);
      (yyval.c) = (char*)Malloc((out.size() + 1) * sizeof(char));
      strcpy((yyval.c), out.c_str());
      Free((yyvsp[(1) - (6)].c)); Free((yyvsp[(6) - (6)].c));
    ;}
    break;

  case 613:
#line 6377 "Gmsh.y"
    {
      std::string name = GModel::current()->getElementaryName((yyvsp[(1) - (4)].i), (int)(yyvsp[(3) - (4)].d));
      (yyval.c) = (char*)Malloc((name.size() + 1) * sizeof(char));
      strcpy((yyval.c), name.c_str());
    ;}
    break;

  case 614:
#line 6383 "Gmsh.y"
    {
      std::string name = GModel::current()->getPhysicalName((yyvsp[(2) - (5)].i), (int)(yyvsp[(4) - (5)].d));
      (yyval.c) = (char*)Malloc((name.size() + 1) * sizeof(char));
      strcpy((yyval.c), name.c_str());
    ;}
    break;

  case 615:
#line 6392 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(1) - (1)].c);
    ;}
    break;

  case 616:
#line 6396 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 617:
#line 6400 "Gmsh.y"
    {
      (yyval.c) = (char *)Malloc(32 * sizeof(char));
      time_t now;
      time(&now);
      strcpy((yyval.c), ctime(&now));
      (yyval.c)[strlen((yyval.c)) - 1] = '\0';
    ;}
    break;

  case 618:
#line 6408 "Gmsh.y"
    {
      std::string exe = Msg::GetExecutableName();
      (yyval.c) = (char *)Malloc(exe.size() + 1);
      strcpy((yyval.c), exe.c_str());
    ;}
    break;

  case 619:
#line 6414 "Gmsh.y"
    {
      std::string action = Msg::GetOnelabAction();
      (yyval.c) = (char *)Malloc(action.size() + 1);
      strcpy((yyval.c), action.c_str());
    ;}
    break;

  case 620:
#line 6420 "Gmsh.y"
    {
      (yyval.c) = strsave((char*)"Gmsh");
    ;}
    break;

  case 621:
#line 6424 "Gmsh.y"
    {
      std::string env = GetEnvironmentVar((yyvsp[(3) - (4)].c));
      (yyval.c) = (char *)Malloc((env.size() + 1) * sizeof(char));
      strcpy((yyval.c), env.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 622:
#line 6431 "Gmsh.y"
    {
      std::string s = Msg::GetString((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].c));
      (yyval.c) = (char *)Malloc((s.size() + 1) * sizeof(char));
      strcpy((yyval.c), s.c_str());
      Free((yyvsp[(3) - (6)].c));
      Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 623:
#line 6439 "Gmsh.y"
    {
      std::string s = Msg::GetOnelabString((yyvsp[(3) - (4)].c));
      (yyval.c) = (char *)Malloc((s.size() + 1) * sizeof(char));
      strcpy((yyval.c), s.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 624:
#line 6446 "Gmsh.y"
    {
      std::string s = Msg::GetOnelabString((yyvsp[(3) - (6)].c), (yyvsp[(5) - (6)].c));
      (yyval.c) = (char *)Malloc((s.size() + 1) * sizeof(char));
      strcpy((yyval.c), s.c_str());
      Free((yyvsp[(3) - (6)].c));
      Free((yyvsp[(5) - (6)].c));
    ;}
    break;

  case 625:
#line 6455 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_String(nullptr, (yyvsp[(3) - (5)].c2).char2, 1, 0, (yyvsp[(4) - (5)].c), 2);
    ;}
    break;

  case 626:
#line 6459 "Gmsh.y"
    {
      (yyval.c) = treat_Struct_FullName_dot_tSTRING_String((yyvsp[(3) - (7)].c2).char1, (yyvsp[(3) - (7)].c2).char2, (yyvsp[(5) - (7)].c), 0, (yyvsp[(6) - (7)].c), 2);
    ;}
    break;

  case 627:
#line 6463 "Gmsh.y"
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

  case 628:
#line 6478 "Gmsh.y"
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

  case 629:
#line 6492 "Gmsh.y"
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

  case 630:
#line 6506 "Gmsh.y"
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

  case 631:
#line 6518 "Gmsh.y"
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

  case 632:
#line 6534 "Gmsh.y"
    {
      int i = 0;
      while ((yyvsp[(3) - (4)].c)[i]) {
        (yyvsp[(3) - (4)].c)[i] = toupper((yyvsp[(3) - (4)].c)[i]);
        i++;
      }
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 633:
#line 6543 "Gmsh.y"
    {
      int i = 0;
      while ((yyvsp[(3) - (4)].c)[i]) {
        (yyvsp[(3) - (4)].c)[i] = tolower((yyvsp[(3) - (4)].c)[i]);
        i++;
      }
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 634:
#line 6552 "Gmsh.y"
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

  case 635:
#line 6562 "Gmsh.y"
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

  case 636:
#line 6573 "Gmsh.y"
    {
      std::string in = (yyvsp[(3) - (8)].c);
      std::string out = in.substr((int)(yyvsp[(5) - (8)].d), (int)(yyvsp[(7) - (8)].d));
      (yyval.c) = (char *)Malloc((out.size() + 1) * sizeof(char));
      strcpy((yyval.c), out.c_str());
      Free((yyvsp[(3) - (8)].c));
    ;}
    break;

  case 637:
#line 6581 "Gmsh.y"
    {
      std::string in = (yyvsp[(3) - (6)].c);
      std::string out = in.substr((int)(yyvsp[(5) - (6)].d), std::string::npos);
      (yyval.c) = (char *)Malloc((out.size() + 1) * sizeof(char));
      strcpy((yyval.c), out.c_str());
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 638:
#line 6589 "Gmsh.y"
    {
      (yyval.c) = (yyvsp[(3) - (4)].c);
    ;}
    break;

  case 639:
#line 6593 "Gmsh.y"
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

  case 640:
#line 6611 "Gmsh.y"
    {
      std::string tmp = FixRelativePath(gmsh_yyname, (yyvsp[(3) - (4)].c));
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 641:
#line 6618 "Gmsh.y"
    {
      std::string tmp = SplitFileName(GetAbsolutePath(gmsh_yyname))[0];
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
    ;}
    break;

  case 642:
#line 6624 "Gmsh.y"
    {
      std::string tmp = GetFileNameWithoutPath(gmsh_yyname);
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
    ;}
    break;

  case 643:
#line 6630 "Gmsh.y"
    {
      std::string tmp = SplitFileName((yyvsp[(3) - (4)].c))[0];
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 644:
#line 6637 "Gmsh.y"
    {
      std::string tmp = GetAbsolutePath((yyvsp[(3) - (4)].c));
      (yyval.c) = (char*)Malloc((tmp.size() + 1) * sizeof(char));
      strcpy((yyval.c), tmp.c_str());
      Free((yyvsp[(3) - (4)].c));
    ;}
    break;

  case 645:
#line 6644 "Gmsh.y"
    { init_options(); ;}
    break;

  case 646:
#line 6646 "Gmsh.y"
    {
      std::string val((yyvsp[(3) - (6)].c));
      Msg::ExchangeOnelabParameter("", val, floatOptions, charOptions);
      (yyval.c) = (char*)Malloc((val.size() + 1) * sizeof(char));
      strcpy((yyval.c), val.c_str());
      Free((yyvsp[(3) - (6)].c));
    ;}
    break;

  case 647:
#line 6654 "Gmsh.y"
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

  case 648:
#line 6678 "Gmsh.y"
    { struct_namespace = std::string(""); (yyval.d) = (yyvsp[(2) - (2)].d); ;}
    break;

  case 649:
#line 6680 "Gmsh.y"
    { struct_namespace = (yyvsp[(1) - (4)].c); Free((yyvsp[(1) - (4)].c)); (yyval.d) = (yyvsp[(4) - (4)].d); ;}
    break;

  case 650:
#line 6686 "Gmsh.y"
    { (yyval.l) = (yyvsp[(3) - (4)].l); ;}
    break;

  case 651:
#line 6691 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 652:
#line 6693 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 653:
#line 6698 "Gmsh.y"
    { (yyval.l) = (yyvsp[(2) - (3)].l); ;}
    break;

  case 654:
#line 6703 "Gmsh.y"
    {
      (yyval.l) = List_Create(20,20,sizeof(char*));
      List_Add((yyval.l), &((yyvsp[(1) - (1)].c)));
    ;}
    break;

  case 655:
#line 6708 "Gmsh.y"
    { (yyval.l) = (yyvsp[(1) - (1)].l); ;}
    break;

  case 656:
#line 6710 "Gmsh.y"
    {
      List_Add((yyval.l), &((yyvsp[(3) - (3)].c)));
    ;}
    break;

  case 657:
#line 6714 "Gmsh.y"
    {
      for(int i = 0; i < List_Nbr((yyvsp[(3) - (3)].l)); i++){
	char* c;
	List_Read((yyvsp[(3) - (3)].l), i, &c);
	List_Add((yyval.l), &c);
      }
      List_Delete((yyvsp[(3) - (3)].l));
    ;}
    break;

  case 658:
#line 6726 "Gmsh.y"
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

  case 659:
#line 6740 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfString(nullptr, (yyvsp[(1) - (5)].c), (yyvsp[(3) - (5)].c));
    ;}
    break;

  case 660:
#line 6744 "Gmsh.y"
    {
      (yyval.l) = treat_Struct_FullName_dot_tSTRING_ListOfString((yyvsp[(1) - (7)].c), (yyvsp[(3) - (7)].c), (yyvsp[(5) - (7)].c));
    ;}
    break;

  case 661:
#line 6751 "Gmsh.y"
    {
      char tmpstr[256];
      sprintf(tmpstr, "_%d", (int)(yyvsp[(4) - (5)].d));
      (yyval.c) = (char *)Malloc((strlen((yyvsp[(1) - (5)].c))+strlen(tmpstr) + 1) * sizeof(char));
      strcpy((yyval.c), (yyvsp[(1) - (5)].c)); strcat((yyval.c), tmpstr);
      Free((yyvsp[(1) - (5)].c));
    ;}
    break;

  case 662:
#line 6759 "Gmsh.y"
    {
      char tmpstr[256];
      sprintf(tmpstr, "_%d", (int)(yyvsp[(4) - (5)].d));
      (yyval.c) = (char *)Malloc((strlen((yyvsp[(1) - (5)].c))+strlen(tmpstr) + 1) * sizeof(char)) ;
      strcpy((yyval.c), (yyvsp[(1) - (5)].c)) ; strcat((yyval.c), tmpstr) ;
      Free((yyvsp[(1) - (5)].c));
    ;}
    break;

  case 663:
#line 6767 "Gmsh.y"
    {
      char tmpstr[256];
      sprintf(tmpstr, "_%d", (int)(yyvsp[(7) - (8)].d));
      (yyval.c) = (char *)Malloc((strlen((yyvsp[(3) - (8)].c))+strlen(tmpstr) + 1) * sizeof(char));
      strcpy((yyval.c), (yyvsp[(3) - (8)].c)); strcat((yyval.c), tmpstr);
      Free((yyvsp[(3) - (8)].c));
    ;}
    break;

  case 664:
#line 6778 "Gmsh.y"
    { (yyval.c) = (yyvsp[(1) - (1)].c); ;}
    break;

  case 665:
#line 6780 "Gmsh.y"
    { (yyval.c) = (yyvsp[(1) - (1)].c); ;}
    break;

  case 666:
#line 6783 "Gmsh.y"
    { (yyval.c) = (yyvsp[(3) - (4)].c); ;}
    break;


/* Line 1267 of yacc.c.  */
#line 15298 "Gmsh.tab.cpp"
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


#line 6786 "Gmsh.y"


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

// format one number with `spec', a format starting with a conversion
// specification and possibly followed by text: only the floating-point and
// integer conversions are accepted (an integer conversion gets the number
// truncated), other specifications (strings, pointers, widths given as
// arguments...) would read memory that is not there
static void printDouble(const std::string &spec, double d, std::string &buffer)
{
  if(spec.size() > 1 && spec[1] == '%') { // literal %
    buffer += spec.substr(1);
    return;
  }
  std::size_t c = 1;
  while(c < spec.size() && strchr("-+ #0'", spec[c])) c++;
  while(c < spec.size() && (isdigit(spec[c]) || spec[c] == '.')) c++;
  std::size_t m = c; // length modifiers, dropped
  while(c < spec.size() && strchr("hlLqjzt", spec[c])) c++;
  char conv = (c < spec.size()) ? spec[c] : '\0';
  std::string fmt = spec.substr(0, m);
  bool isInt = conv && strchr("diouxXc", conv);
  if(isInt) fmt += (conv == 'c') ? "" : "ll";
  else if(!conv || !strchr("eEfFgGaA", conv)) {
    yymsg(0, "Unsupported format '%s' for a number", spec.c_str());
    buffer += spec;
    return;
  }
  fmt += spec.substr(c);
  int n = isInt ? ((conv == 'c') ? snprintf(nullptr, 0, fmt.c_str(), (int)d) :
                   snprintf(nullptr, 0, fmt.c_str(), (long long)d)) :
                  snprintf(nullptr, 0, fmt.c_str(), d);
  if(n < 0) return;
  std::vector<char> tmp(n + 1);
  if(isInt && conv == 'c') snprintf(tmp.data(), tmp.size(), fmt.c_str(), (int)d);
  else if(isInt)
    snprintf(tmp.data(), tmp.size(), fmt.c_str(), (long long)d);
  else
    snprintf(tmp.data(), tmp.size(), fmt.c_str(), d);
  buffer += tmp.data();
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
      if(k != j)
        printDouble(std::string(&format[k], j - k),
                    *(double*)List_Pointer(list, i), buffer);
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

