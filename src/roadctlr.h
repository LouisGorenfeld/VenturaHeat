#ifndef ROADCTLR_H
#define ROADCTLR_H

// RoadController: Responsible for housing and positioning
// the road and adding objects, based upon a script.
// Controlled by Game.

// Road description language (null-terminated string)
// --------------------------------------------------
// Actually implemented:
// l/L light/medium left
// r/R light/medium right
// h/H hairpin left/right
// u/U gentle/steep undulation (toggle uphill, toggle downhill)
// T(SX)   set texture X for side S (0=left, 1=road, 2=right)
// F(RX)   for road side R (0,1), toggle Feature X (0=cliff, 1=tunnel/building/etc side)
//         It draws the side texture upwards or downwards from the side 
//         of the road, instead of drawing it as a horizontal surface
//         When these are on, you don't get side scenery objects.




// Ideas:
// O(SX)   offset for the cliff feature so that it can move inward and outward (smoother transitions?)
//         the horizontal span of the road will be drawn wider w/ a flat color to accomodate it
// I(SX)   inset for the wall feature. A tunnel might be narrower than the road, especially if
//         combined with the cliff.
// We should interpolate between the section y and the value of the offsets/insets at the front of the screen

// 2/3/4/i set number of lanes/island (moves the two roads inward/outward)
// G(SYX)  change generator for side S to style Y spitting out object X
//         Styles: (0=sparse, 1=dense, 2=horizontal rows, 3=lining road)
// o(RLX)  generate single object X in lane L on road R
// B(AB)   branch roads into commandset A for left road, commandset B for right
//         roads rejoin when the active road's list runs off the end
// t(SXY)   same, but briefly (for finish lines, crossroads, etc). Y specifies the
//         texture it goes to after displaying one iteration of the X texture
//
// ,       End command and wait for the next segment to continue parsing

#include "cars.h"
#include "road.h"
#include "gfxstor.h"

#define MAXCARS 128

typedef enum scenIndex_t
{
  SCENINDEX_NONE = -1,
  SCENINDEX_BARETREE = 2,
  SCENINDEX_BUSH = 3,
  SCENINDEX_CACTUS = 5
} scenIndex_t;

// The range where objects are dropped off the map
// 8192: Two "screens" ahead (0-4096 being "in front")
#define ZFARCULL 8192 
// -4096: One "screen" behind
#define ZNEARCULL -4096

/*
These values look great without a DX or DY maximum
#define LIGHTCURVE 2000
#define MEDCURVE 3000
#define SHARPCURVE 4000
#define LIGHTHILL 500
#define MEDHILL 1500
#define SHARPHILL 2500
*/

/*
Prior to moving the z position where it cuves
#define LIGHTCURVE 3000
#define MEDCURVE 4000
#define SHARPCURVE 5000
#define LIGHTHILL 500
#define MEDHILL 1500
#define SHARPHILL 2500
*/

#define MAX_STAGES 7

#define FEATURE_OFF 0
#define FEATURE_CLIFF 1
#define FEATURE_WALL 2

typedef struct roadStage_t
{
  char *cmd;
  pcxImage_t *horizonTex;
} roadStage_t;

typedef struct roadCtlr_t
{
  char *parsePos;    // Pointer into the stage's cmd string

  roadDef_t roadDef;
  roadLive_t roadLive;
  roadStage_t stage[MAX_STAGES];
  int curStage;
  
  car_t cars[MAXCARS];
  int carActive[MAXCARS];

  short zCounterScenery; // Z until next scenery generation
  short zTrafficDelta;   // Z until next traffic generation

  int scenIndex1[3];  // Scenery images to use for randomly generated scenery
  int scenIndex2[3];  // Index is left, road, right

  fixed_t wallXOffset;    // Walls don't have to be flush with the left or right side of the road
} roadCtlr_t;

typedef enum texLoc_t
{
  TEXLOC_LEFT = 0,
  TEXLOC_ROAD,
  TEXLOC_RIGHT
} texLoc_t;

// Positive scrolls towards camera. Returns true if next stage has been loaded
int roadCtlScroll(roadCtlr_t *ctlr, short zAmt);
int roadCtlCarLogic(roadCtlr_t *ctlr); // 1=checkpoint hit, 0=no checkpoint hit
void roadCtlDraw(roadCtlr_t *ctlr, unsigned char *dest);
void roadCtlInit(roadCtlr_t *ctlr);
// Direct set texture call
void roadCtlSetTexture(roadCtlr_t *ctlr, texLoc_t loc, pcxImage_t *img);
void roadCtlrAddRandomizedCar(roadCtlr_t *ctlr, int rank);

car_t *roadCtlAddCar(roadCtlr_t *ctlr, fixed_t x, int z, fixed_t speed, carType_t type, int texNum);
car_t *roadCtlAddScenery(roadCtlr_t *ctlr, fixed_t x, int z, pcxImage_t *img);
car_t *roadCtlAddSceneryChange(roadCtlr_t *ctlr, fixed_t x, int z, pcxImage_t *img);
car_t *roadCtlAddCarObject(roadCtlr_t *ctlr, fixed_t x, int z, fixed_t speed, carType_t type, int texNum);
void roadCtlRemoveCar(roadCtlr_t *ctlr, car_t *car);

#endif
