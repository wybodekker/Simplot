#define DOTSPERINCH 600.                  // dots/inch for the printer
#define SCREEN_PIXELS_PER_MM (1280./368.) // pixels/mm for the screen
#define SYMHIG (P_driver==X?3:2)          // symbol height for printer and screen

#ifndef _P_SIM_H_
#define _P_SIM_H_
/* this prevents error message from makedepend
   in /usr/include/_G_config.h and /usr/include/bytesex.h.
   These are include from stdio.h and math.h respectively, 
   (I found this by unning cpp on a routine containing these)
   so P_defs.h must be included before those to prevent the message:
   */
#define __USE_BSD 1
#define __i386__ 1

/* standard symbol height in mm this is a nice size for PostScript plots.*/
/* For the X-screen it is too small but we don't want to set sizes for */
/* program in the simplot manual, so don't make it 3*/

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#undef BITSPERBYTE
#include <values.h>
typedef char string_16[16]; 

#define Deg2Rad    (M_PI/180)  /* PI/180 */
#define STACKSIZE 300
#define MXPOLDEG  50

#define UP              0           // was -1 before version 2.02
#define DOWN            1           // was 0 before version 2.02
#define DASH            2222
#define A0              841,1189
#define A1              594,841  
#define A2              420,594 
#define A3              297,420
#define A4              210,297
#define A5              146,210
#define A6              105,146
#define A7              74,105

/* event definitions */
#define F1              32605
#define F2              32606
#define F3              32607
#define F4              32608
#define F5              32609
#define F6              32610
#define F7              32611
#define F8              32612
#define F9              32613
#define F10             32614
#define F11             32615
#define F12             32616
#define ArrowUp         31761
#define ArrowDown       31762
#define ArrowLeft       31752
#define ArrowRight      31753
#define Delete          31745
#define Insert          31792
#define Home            31763
#define End             31764
#define PageUp          31766
#define PageDown        31765
#define Escape          27
#define MouseLeftDown   31799
#define MouseMiddleDown 31800
#define MouseRightDown  31801
#define MouseLeftUp     -31799
#define MouseMiddleUp   -31800
#define MouseRightUp    -31801
#define MouseDrag       32515

/* strings for plhist/plhiss */
#define STICKS		2
#define ENVELOPE	3
#define BARS		4

/* strings for plset and plget */
#define ANGLE           1
#define CAPSTYLE        101
#define JOINSTYLE       102
#define CROSS           2
#define DASHUNIT	3
#define EVENT_ASCII     4
#define EVENT_BUTTON    5
#define EVENT_DOWN      6
#define EVENT_FUNCTION  7
#define EVENT_KEY	8
#define EVENT_UP        9
#define HEIGHT          10
#define LEVENTS         11
#define LINESKIP        12 
#define OPAQUETEXT      13
#define PENDIA          14
#define PLOTMODE        15
#define PLOTTER         16
#define PRECISION       17
#define PRINT           171
#define PS              18
#define PSL             19 
#define PDF		191
#define PDFL		192
#define RECTFILL	20
#define RECTSTROKE      21
#define RESOLUTION      22
#define VERSION		23
#define X               24
#define XANGLE          25
#define XCROSS          26
#define XGRID           27
#define XIN             28
#define XLOG            29
#define XMARK           30
#define XPEN            31
#define XSIZE           32
#define XSKIP           33
#define XSQUAR          34
#define XU2M            35
#define XU2P            36
#define YANGLE          37
#define YCROSS          38
#define YGRID           39
#define YIN             40
#define YLOG            41
#define YMARK           42
#define YPEN            43
#define YSIZE           44
#define YSKIP           45
#define YSQUAR          46
#define YU2M            47
#define YU2P            48
#ifndef TRUE
#define TRUE      1
#endif
#ifndef FALSE
#define FALSE     0
#endif
#define TINY      1.e-38
#ifndef ROUND
#define ROUND(f)  ((int)((f>0) ? floor(f+.5) : ceil(f-.5)))
#endif

#ifndef MIN
#define	MIN(a,b) (((a)<(b))?(a):(b))
#define	MAX(a,b) (((a)>(b))?(a):(b))
#endif

/* colors */
#define   AliceBlue .9412,    .9725,    1
#define   AntiqueWhite        .9804,    .9216,    .8431
#define   AntiqueWhite1       1,        .9373,    .8588
#define   AntiqueWhite2       .9333,    .8745,    .8
#define   AntiqueWhite3       .8039,    .7529,    .6902
#define   AntiqueWhite4       .5451,    .5137,    .4706
#define   Aquamarine          .498,     1,        .8314
#define   Aquamarine1         .498,     1,        .8314
#define   Aquamarine2         .4627,    .9333,    .7765
#define   Aquamarine3         .4,       .8039,    .6667
#define   Aquamarine4         .2706,    .5451,    .4549
#define   Azure     .9412,    1,        1
#define   Azure1    .9412,    1,        1
#define   Azure2    .8784,    .9333,    .9333
#define   Azure3    .7569,    .8039,    .8039
#define   Azure4    .5137,    .5451,    .5451
#define   Beige     .9608,    .9608,    .8627
#define   Bisque    1,        .8941,    .7686
#define   Bisque1   1,        .8941,    .7686
#define   Bisque2   .9333,    .8353,    .7176
#define   Bisque3   .8039,    .7176,    .6196
#define   Bisque4   .5451,    .4902,    .4196
#define   Black     0,        0,        0
#define   BlanchedAlmond      1,        .9216,    .8039
#define   Blue      0,        0,        1
#define   Blue1     0,        0,        1
#define   Blue2     0,        0,        .9333
#define   Blue3     0,        0,        .8039
#define   Blue4     0,        0,        .5451
#define   BlueViolet          .5412,    .1686,    .8863
#define   Brown     .6471,    .1647,    .1647
#define   Brown1    1,        .251,     .251
#define   Brown2    .9333,    .2314,    .2314
#define   Brown3    .8039,    .2,       .2
#define   Brown4    .5451,    .1373,    .1373
#define   Burlywood .8706,    .7216,    .5294
#define   Burlywood1          1,        .8275,    .6078
#define   Burlywood2          .9333,    .7725,    .5686
#define   Burlywood3          .8039,    .6667,    .4902
#define   Burlywood4          .5451,    .451,     .3333
#define   CadetBlue .3725,    .6196,    .6275
#define   CadetBlue1          .5961,    .9608,    1
#define   CadetBlue2          .5569,    .898,     .9333
#define   CadetBlue3          .4784,    .7725,    .8039
#define   CadetBlue4          .3255,    .5255,    .5451
#define   Chartreuse          .498,     1,        0
#define   Chartreuse1         .498,     1,        0
#define   Chartreuse2         .4627,    .9333,    0
#define   Chartreuse3         .4,       .8039,    0
#define   Chartreuse4         .2706,    .5451,    0
#define   Chocolate .8235,    .4118,    .1176
#define   Chocolate1          1,        .498,     .1412
#define   Chocolate2          .9333,    .4627,    .1294
#define   Chocolate3          .8039,    .4,       .1137
#define   Chocolate4          .5451,    .2706,    .07451
#define   Coral     1,        .498,     .3137
#define   Coral1    1,        .4471,    .3373
#define   Coral2    .9333,    .4157,    .3137
#define   Coral3    .8039,    .3569,    .2706
#define   Coral4    .5451,    .2431,    .1843
#define   CornflowerBlue      .3922,    .5843,    .9294
#define   Cornsilk  1,        .9725,    .8627
#define   Cornsilk1 1,        .9725,    .8627
#define   Cornsilk2 .9333,    .9098,    .8039
#define   Cornsilk3 .8039,    .7843,    .6941
#define   Cornsilk4 .5451,    .5333,    .4706
#define   Cyan      0,        1,        1
#define   Cyan1     0,        1,        1
#define   Cyan2     0,        .9333,    .9333
#define   Cyan3     0,        .8039,    .8039
#define   Cyan4     0,        .5451,    .5451
#define   DarkGoldenrod       .7216,    .5255,    .04314
#define   DarkGoldenrod1      1,        .7255,    .05882
#define   DarkGoldenrod2      .9333,    .6784,    .0549
#define   DarkGoldenrod3      .8039,    .5843,    .04706
#define   DarkGoldenrod4      .5451,    .3961,    .03137
#define   DarkGreen 0,        .3922,    0
#define   DarkKhaki .7412,    .7176,    .4196
#define   DarkOliveGreen      .3333,    .4196,    .1843
#define   DarkOliveGreen1     .7922,    1,        .4392
#define   DarkOliveGreen2     .7373,    .9333,    .4078
#define   DarkOliveGreen3     .6353,    .8039,    .3529
#define   DarkOliveGreen4     .4314,    .5451,    .2392
#define   DarkOrange          1,        .549,     0
#define   DarkOrange1         1,        .498,     0
#define   DarkOrange2         .9333,    .4627,    0
#define   DarkOrange3         .8039,    .4,       0
#define   DarkOrange4         .5451,    .2706,    0
#define   DarkOrchid          .6,       .1961,    .8
#define   DarkOrchid1         .749,     .2431,    1
#define   DarkOrchid2         .698,     .2275,    .9333
#define   DarkOrchid3         .6039,    .1961,    .8039
#define   DarkOrchid4         .4078,    .1333,    .5451
#define   DarkSalmon          .9137,    .5882,    .4784
#define   DarkSeaGreen        .5608,    .7373,    .5608
#define   DarkSeaGreen1       .7569,    1,        .7569
#define   DarkSeaGreen2       .7059,    .9333,    .7059
#define   DarkSeaGreen3       .6078,    .8039,    .6078
#define   DarkSeaGreen4       .4118,    .5451,    .4118
#define   DarkSlateBlue       .2824,    .2392,    .5451
#define   DarkSlateGray       .1843,    .3098,    .3098
#define   DarkSlateGray1      .5922,    1,        1
#define   DarkSlateGray2      .5529,    .9333,    .9333
#define   DarkSlateGray3      .4745,    .8039,    .8039
#define   DarkSlateGray4      .3216,    .5451,    .5451
#define   DarkSlateGrey       .1843,    .3098,    .3098
#define   DarkTurquoise       0,        .8078,    .8196
#define   DarkViolet          .5804,    0,        .8275
#define   DeepPink  1,        .07843,   .5765
#define   DeepPink1 1,        .07843,   .5765
#define   DeepPink2 .9333,    .07059,   .5373
#define   DeepPink3 .8039,    .06275,   .4627
#define   DeepPink4 .5451,    .03922,   .3137
#define   DeepSkyBlue         0,        .749,     1
#define   DeepSkyBlue1        0,        .749,     1
#define   DeepSkyBlue2        0,        .698,     .9333
#define   DeepSkyBlue3        0,        .6039,    .8039
#define   DeepSkyBlue4        0,        .4078,    .5451
#define   DimGray   .4118,    .4118,    .4118
#define   DimGrey   .4118,    .4118,    .4118
#define   DodgerBlue          .1176,    .5647,    1
#define   DodgerBlue1         .1176,    .5647,    1
#define   DodgerBlue2         .1098,    .5255,    .9333
#define   DodgerBlue3         .09412,   .4549,    .8039
#define   DodgerBlue4         .06275,   .3059,    .5451
#define   Firebrick .698,     .1333,    .1333
#define   Firebrick1          1,        .1882,    .1882
#define   Firebrick2          .9333,    .1725,    .1725
#define   Firebrick3          .8039,    .149,     .149
#define   Firebrick4          .5451,    .102,     .102
#define   FloralWhite         1,        .9804,    .9412
#define   ForestGreen         .1333,    .5451,    .1333
#define   Gainsboro .8627,    .8627,    .8627
#define   GhostWhite          .9725,    .9725,    1
#define   Gold      1,        .8431,    0
#define   Gold1     1,        .8431,    0
#define   Gold2     .9333,    .7882,    0
#define   Gold3     .8039,    .6784,    0
#define   Gold4     .5451,    .4588,    0
#define   Goldenrod .8549,    .6471,    .1255
#define   Goldenrod1          1,        .7569,    .1451
#define   Goldenrod2          .9333,    .7059,    .1333
#define   Goldenrod3          .8039,    .6078,    .1137
#define   Goldenrod4          .5451,    .4118,    .07843
#define   Gray      .7451,    .7451,    .7451
#define   Gray0     0,        0,        0
#define   Gray1     .01176,   .01176,   .01176
#define   Gray10    .102,     .102,     .102
#define   Gray100   1,        1,        1
#define   Gray11    .1098,    .1098,    .1098
#define   Gray12    .1216,    .1216,    .1216
#define   Gray13    .1294,    .1294,    .1294
#define   Gray14    .1412,    .1412,    .1412
#define   Gray15    .149,     .149,     .149
#define   Gray16    .1608,    .1608,    .1608
#define   Gray17    .1686,    .1686,    .1686
#define   Gray18    .1804,    .1804,    .1804
#define   Gray19    .1882,    .1882,    .1882
#define   Gray2     .01961,   .01961,   .01961
#define   Gray20    .2,       .2,       .2
#define   Gray21    .2118,    .2118,    .2118
#define   Gray22    .2196,    .2196,    .2196
#define   Gray23    .2314,    .2314,    .2314
#define   Gray24    .2392,    .2392,    .2392
#define   Gray25    .251,     .251,     .251
#define   Gray26    .2588,    .2588,    .2588
#define   Gray27    .2706,    .2706,    .2706
#define   Gray28    .2784,    .2784,    .2784
#define   Gray29    .2902,    .2902,    .2902
#define   Gray3     .03137,   .03137,   .03137
#define   Gray30    .302,     .302,     .302
#define   Gray31    .3098,    .3098,    .3098
#define   Gray32    .3216,    .3216,    .3216
#define   Gray33    .3294,    .3294,    .3294
#define   Gray34    .3412,    .3412,    .3412
#define   Gray35    .349,     .349,     .349
#define   Gray36    .3608,    .3608,    .3608
#define   Gray37    .3686,    .3686,    .3686
#define   Gray38    .3804,    .3804,    .3804
#define   Gray39    .3882,    .3882,    .3882
#define   Gray4     .03922,   .03922,   .03922
#define   Gray40    .4,       .4,       .4
#define   Gray41    .4118,    .4118,    .4118
#define   Gray42    .4196,    .4196,    .4196
#define   Gray43    .4314,    .4314,    .4314
#define   Gray44    .4392,    .4392,    .4392
#define   Gray45    .451,     .451,     .451
#define   Gray46    .4588,    .4588,    .4588
#define   Gray47    .4706,    .4706,    .4706
#define   Gray48    .4784,    .4784,    .4784
#define   Gray49    .4902,    .4902,    .4902
#define   Gray5     .05098,   .05098,   .05098
#define   Gray50    .498,     .498,     .498
#define   Gray51    .5098,    .5098,    .5098
#define   Gray52    .5216,    .5216,    .5216
#define   Gray53    .5294,    .5294,    .5294
#define   Gray54    .5412,    .5412,    .5412
#define   Gray55    .549,     .549,     .549
#define   Gray56    .5608,    .5608,    .5608
#define   Gray57    .5686,    .5686,    .5686
#define   Gray58    .5804,    .5804,    .5804
#define   Gray59    .5882,    .5882,    .5882
#define   Gray6     .05882,   .05882,   .05882
#define   Gray60    .6,       .6,       .6
#define   Gray61    .6118,    .6118,    .6118
#define   Gray62    .6196,    .6196,    .6196
#define   Gray63    .6314,    .6314,    .6314
#define   Gray64    .6392,    .6392,    .6392
#define   Gray65    .651,     .651,     .651
#define   Gray66    .6588,    .6588,    .6588
#define   Gray67    .6706,    .6706,    .6706
#define   Gray68    .6784,    .6784,    .6784
#define   Gray69    .6902,    .6902,    .6902
#define   Gray7     .07059,   .07059,   .07059
#define   Gray70    .702,     .702,     .702
#define   Gray71    .7098,    .7098,    .7098
#define   Gray72    .7216,    .7216,    .7216
#define   Gray73    .7294,    .7294,    .7294
#define   Gray74    .7412,    .7412,    .7412
#define   Gray75    .749,     .749,     .749
#define   Gray76    .7608,    .7608,    .7608
#define   Gray77    .7686,    .7686,    .7686
#define   Gray78    .7804,    .7804,    .7804
#define   Gray79    .7882,    .7882,    .7882
#define   Gray8     .07843,   .07843,   .07843
#define   Gray80    .8,       .8,       .8
#define   Gray81    .8118,    .8118,    .8118
#define   Gray82    .8196,    .8196,    .8196
#define   Gray83    .8314,    .8314,    .8314
#define   Gray84    .8392,    .8392,    .8392
#define   Gray85    .851,     .851,     .851
#define   Gray86    .8588,    .8588,    .8588
#define   Gray87    .8706,    .8706,    .8706
#define   Gray88    .8784,    .8784,    .8784
#define   Gray89    .8902,    .8902,    .8902
#define   Gray9     .0902,    .0902,    .0902
#define   Gray90    .898,     .898,     .898
#define   Gray91    .9098,    .9098,    .9098
#define   Gray92    .9216,    .9216,    .9216
#define   Gray93    .9294,    .9294,    .9294
#define   Gray94    .9412,    .9412,    .9412
#define   Gray95    .949,     .949,     .949
#define   Gray96    .9608,    .9608,    .9608
#define   Gray97    .9686,    .9686,    .9686
#define   Gray98    .9804,    .9804,    .9804
#define   Gray99    .9882,    .9882,    .9882
#define   Green     0,        1,        0
#define   Green1    0,        1,        0
#define   Green2    0,        .9333,    0
#define   Green3    0,        .8039,    0
#define   Green4    0,        .5451,    0
#define   GreenYellow         .6784,    1,        .1843
#define   Grey      .7451,    .7451,    .7451
#define   Grey0     0,        0,        0
#define   Grey1     .01176,   .01176,   .01176
#define   Grey10    .102,     .102,     .102
#define   Grey100   1,        1,        1
#define   Grey11    .1098,    .1098,    .1098
#define   Grey12    .1216,    .1216,    .1216
#define   Grey13    .1294,    .1294,    .1294
#define   Grey14    .1412,    .1412,    .1412
#define   Grey15    .149,     .149,     .149
#define   Grey16    .1608,    .1608,    .1608
#define   Grey17    .1686,    .1686,    .1686
#define   Grey18    .1804,    .1804,    .1804
#define   Grey19    .1882,    .1882,    .1882
#define   Grey2     .01961,   .01961,   .01961
#define   Grey20    .2,       .2,       .2
#define   Grey21    .2118,    .2118,    .2118
#define   Grey22    .2196,    .2196,    .2196
#define   Grey23    .2314,    .2314,    .2314
#define   Grey24    .2392,    .2392,    .2392
#define   Grey25    .251,     .251,     .251
#define   Grey26    .2588,    .2588,    .2588
#define   Grey27    .2706,    .2706,    .2706
#define   Grey28    .2784,    .2784,    .2784
#define   Grey29    .2902,    .2902,    .2902
#define   Grey3     .03137,   .03137,   .03137
#define   Grey30    .302,     .302,     .302
#define   Grey31    .3098,    .3098,    .3098
#define   Grey32    .3216,    .3216,    .3216
#define   Grey33    .3294,    .3294,    .3294
#define   Grey34    .3412,    .3412,    .3412
#define   Grey35    .349,     .349,     .349
#define   Grey36    .3608,    .3608,    .3608
#define   Grey37    .3686,    .3686,    .3686
#define   Grey38    .3804,    .3804,    .3804
#define   Grey39    .3882,    .3882,    .3882
#define   Grey4     .03922,   .03922,   .03922
#define   Grey40    .4,       .4,       .4
#define   Grey41    .4118,    .4118,    .4118
#define   Grey42    .4196,    .4196,    .4196
#define   Grey43    .4314,    .4314,    .4314
#define   Grey44    .4392,    .4392,    .4392
#define   Grey45    .451,     .451,     .451
#define   Grey46    .4588,    .4588,    .4588
#define   Grey47    .4706,    .4706,    .4706
#define   Grey48    .4784,    .4784,    .4784
#define   Grey49    .4902,    .4902,    .4902
#define   Grey5     .05098,   .05098,   .05098
#define   Grey50    .498,     .498,     .498
#define   Grey51    .5098,    .5098,    .5098
#define   Grey52    .5216,    .5216,    .5216
#define   Grey53    .5294,    .5294,    .5294
#define   Grey54    .5412,    .5412,    .5412
#define   Grey55    .549,     .549,     .549
#define   Grey56    .5608,    .5608,    .5608
#define   Grey57    .5686,    .5686,    .5686
#define   Grey58    .5804,    .5804,    .5804
#define   Grey59    .5882,    .5882,    .5882
#define   Grey6     .05882,   .05882,   .05882
#define   Grey60    .6,       .6,       .6
#define   Grey61    .6118,    .6118,    .6118
#define   Grey62    .6196,    .6196,    .6196
#define   Grey63    .6314,    .6314,    .6314
#define   Grey64    .6392,    .6392,    .6392
#define   Grey65    .651,     .651,     .651
#define   Grey66    .6588,    .6588,    .6588
#define   Grey67    .6706,    .6706,    .6706
#define   Grey68    .6784,    .6784,    .6784
#define   Grey69    .6902,    .6902,    .6902
#define   Grey7     .07059,   .07059,   .07059
#define   Grey70    .702,     .702,     .702
#define   Grey71    .7098,    .7098,    .7098
#define   Grey72    .7216,    .7216,    .7216
#define   Grey73    .7294,    .7294,    .7294
#define   Grey74    .7412,    .7412,    .7412
#define   Grey75    .749,     .749,     .749
#define   Grey76    .7608,    .7608,    .7608
#define   Grey77    .7686,    .7686,    .7686
#define   Grey78    .7804,    .7804,    .7804
#define   Grey79    .7882,    .7882,    .7882
#define   Grey8     .07843,   .07843,   .07843
#define   Grey80    .8,       .8,       .8
#define   Grey81    .8118,    .8118,    .8118
#define   Grey82    .8196,    .8196,    .8196
#define   Grey83    .8314,    .8314,    .8314
#define   Grey84    .8392,    .8392,    .8392
#define   Grey85    .851,     .851,     .851
#define   Grey86    .8588,    .8588,    .8588
#define   Grey87    .8706,    .8706,    .8706
#define   Grey88    .8784,    .8784,    .8784
#define   Grey89    .8902,    .8902,    .8902
#define   Grey9     .0902,    .0902,    .0902
#define   Grey90    .898,     .898,     .898
#define   Grey91    .9098,    .9098,    .9098
#define   Grey92    .9216,    .9216,    .9216
#define   Grey93    .9294,    .9294,    .9294
#define   Grey94    .9412,    .9412,    .9412
#define   Grey95    .949,     .949,     .949
#define   Grey96    .9608,    .9608,    .9608
#define   Grey97    .9686,    .9686,    .9686
#define   Grey98    .9804,    .9804,    .9804
#define   Grey99    .9882,    .9882,    .9882
#define   Honeydew  .9412,    1,        .9412
#define   Honeydew1 .9412,    1,        .9412
#define   Honeydew2 .8784,    .9333,    .8784
#define   Honeydew3 .7569,    .8039,    .7569
#define   Honeydew4 .5137,    .5451,    .5137
#define   HotPink   1,        .4118,    .7059
#define   HotPink1  1,        .4314,    .7059
#define   HotPink2  .9333,    .4157,    .6549
#define   HotPink3  .8039,    .3765,    .5647
#define   HotPink4  .5451,    .2275,    .3843
#define   IndianRed .8039,    .3608,    .3608
#define   IndianRed1          1,        .4157,    .4157
#define   IndianRed2          .9333,    .3882,    .3882
#define   IndianRed3          .8039,    .3333,    .3333
#define   IndianRed4          .5451,    .2275,    .2275
#define   Ivory     1,        1,        .9412
#define   Ivory1    1,        1,        .9412
#define   Ivory2    .9333,    .9333,    .8784
#define   Ivory3    .8039,    .8039,    .7569
#define   Ivory4    .5451,    .5451,    .5137
#define   Khaki     .9412,    .902,     .549
#define   Khaki1    1,        .9647,    .5608
#define   Khaki2    .9333,    .902,     .5216
#define   Khaki3    .8039,    .7765,    .451
#define   Khaki4    .5451,    .5255,    .3059
#define   Lavender  .902,     .902,     .9804
#define   LavenderBlush       1,        .9412,    .9608
#define   LavenderBlush1      1,        .9412,    .9608
#define   LavenderBlush2      .9333,    .8784,    .898
#define   LavenderBlush3      .8039,    .7569,    .7725
#define   LavenderBlush4      .5451,    .5137,    .5255
#define   LawnGreen .4863,    .9882,    0
#define   LemonChiffon        1,        .9804,    .8039
#define   LemonChiffon1       1,        .9804,    .8039
#define   LemonChiffon2       .9333,    .9137,    .749
#define   LemonChiffon3       .8039,    .7882,    .6471
#define   LemonChiffon4       .5451,    .5373,    .4392
#define   LightBlue .6784,    .8471,    .902
#define   LightBlue1          .749,     .9373,    1
#define   LightBlue2          .698,     .8745,    .9333
#define   LightBlue3          .6039,    .7529,    .8039
#define   LightBlue4          .4078,    .5137,    .5451
#define   LightCoral          .9412,    .502,     .502
#define   LightCyan .8784,    1,        1
#define   LightCyan1          .8784,    1,        1
#define   LightCyan2          .8196,    .9333,    .9333
#define   LightCyan3          .7059,    .8039,    .8039
#define   LightCyan4          .4784,    .5451,    .5451
#define   LightGoldenrod      .9333,    .8667,    .5098
#define   LightGoldenrod1     1,        .9255,    .5451
#define   LightGoldenrod2     .9333,    .8627,    .5098
#define   LightGoldenrod3     .8039,    .7451,    .4392
#define   LightGoldenrod4     .5451,    .5059,    .298
#define   LightGoldenrodYellow          .9804,    .9804,    .8235
#define   LightGray .8275,    .8275,    .8275
#define   LightGrey .8275,    .8275,    .8275
#define   LightPink 1,        .7137,    .7569
#define   LightPink1          1,        .6824,    .7255
#define   LightPink2          .9333,    .6353,    .6784
#define   LightPink3          .8039,    .549,     .5843
#define   LightPink4          .5451,    .3725,    .3961
#define   LightSalmon         1,        .6275,    .4784
#define   LightSalmon1        1,        .6275,    .4784
#define   LightSalmon2        .9333,    .5843,    .4471
#define   LightSalmon3        .8039,    .5059,    .3843
#define   LightSalmon4        .5451,    .3412,    .2588
#define   LightSeaGreen       .1255,    .698,     .6667
#define   LightSkyBlue        .5294,    .8078,    .9804
#define   LightSkyBlue1       .6902,    .8863,    1
#define   LightSkyBlue2       .6431,    .8275,    .9333
#define   LightSkyBlue3       .5529,    .7137,    .8039
#define   LightSkyBlue4       .3765,    .4824,    .5451
#define   LightSlateBlue      .5176,    .4392,    1
#define   LightSlateGray      .4667,    .5333,    .6
#define   LightSlateGrey      .4667,    .5333,    .6
#define   LightSteelBlue      .6902,    .7686,    .8706
#define   LightSteelBlue1     .7922,    .8824,    1
#define   LightSteelBlue2     .7373,    .8235,    .9333
#define   LightSteelBlue3     .6353,    .7098,    .8039
#define   LightSteelBlue4     .4314,    .4824,    .5451
#define   LightYellow         1,        1,        .8784
#define   LightYellow1        1,        1,        .8784
#define   LightYellow2        .9333,    .9333,    .8196
#define   LightYellow3        .8039,    .8039,    .7059
#define   LightYellow4        .5451,    .5451,    .4784
#define   LimeGreen .1961,    .8039,    .1961
#define   Linen     .9804,    .9412,    .902
#define   Magenta   1,        0,        1
#define   Magenta1  1,        0,        1
#define   Magenta2  .9333,    0,        .9333
#define   Magenta3  .8039,    0,        .8039
#define   Magenta4  .5451,    0,        .5451
#define   Maroon    .6902,    .1882,    .3765
#define   Maroon1   1,        .2039,    .702
#define   Maroon2   .9333,    .1882,    .6549
#define   Maroon3   .8039,    .1608,    .5647
#define   Maroon4   .5451,    .1098,    .3843
#define   MediumAquamarine    .4,       .8039,    .6667
#define   MediumBlue          0,        0,        .8039
#define   MediumOrchid        .7294,    .3333,    .8275
#define   MediumOrchid1       .8784,    .4,       1
#define   MediumOrchid2       .8196,    .3725,    .9333
#define   MediumOrchid3       .7059,    .3216,    .8039
#define   MediumOrchid4       .4784,    .2157,    .5451
#define   MediumPurple        .5765,    .4392,    .8588
#define   MediumPurple1       .6706,    .5098,    1
#define   MediumPurple2       .6235,    .4745,    .9333
#define   MediumPurple3       .5373,    .4078,    .8039
#define   MediumPurple4       .3647,    .2784,    .5451
#define   MediumSeaGreen      .2353,    .702,     .4431
#define   MediumSlateBlue     .4824,    .4078,    .9333
#define   MediumSpringGreen   0,        .9804,    .6039
#define   MediumTurquoise     .2824,    .8196,    .8
#define   MediumVioletRed     .7804,    .08235,   .5216
#define   MidnightBlue        .09804,   .09804,   .4392
#define   MintCream .9608,    1,        .9804
#define   MistyRose 1,        .8941,    .8824
#define   MistyRose1          1,        .8941,    .8824
#define   MistyRose2          .9333,    .8353,    .8235
#define   MistyRose3          .8039,    .7176,    .7098
#define   MistyRose4          .5451,    .4902,    .4824
#define   Moccasin  1,        .8941,    .7098
#define   NavajoWhite         1,        .8706,    .6784
#define   NavajoWhite1        1,        .8706,    .6784
#define   NavajoWhite2        .9333,    .8118,    .6314
#define   NavajoWhite3        .8039,    .702,     .5451
#define   NavajoWhite4        .5451,    .4745,    .3686
#define   Navy      0,        0,        .502
#define   NavyBlue  0,        0,        .502
#define   OldLace   .9922,    .9608,    .902
#define   OliveDrab .4196,    .5569,    .1373
#define   OliveDrab1          .7529,    1,        .2431
#define   OliveDrab2          .702,     .9333,    .2275
#define   OliveDrab3          .6039,    .8039,    .1961
#define   OliveDrab4          .4118,    .5451,    .1333
#define   Orange    1,        .6471,    0
#define   Orange1   1,        .6471,    0
#define   Orange2   .9333,    .6039,    0
#define   Orange3   .8039,    .5216,    0
#define   Orange4   .5451,    .3529,    0
#define   OrangeRed 1,        .2706,    0
#define   OrangeRed1          1,        .2706,    0
#define   OrangeRed2          .9333,    .251,     0
#define   OrangeRed3          .8039,    .2157,    0
#define   OrangeRed4          .5451,    .1451,    0
#define   Orchid    .8549,    .4392,    .8392
#define   Orchid1   1,        .5137,    .9804
#define   Orchid2   .9333,    .4784,    .9137
#define   Orchid3   .8039,    .4118,    .7882
#define   Orchid4   .5451,    .2784,    .5373
#define   PaleGoldenrod       .9333,    .9098,    .6667
#define   PaleGreen .5961,    .9843,    .5961
#define   PaleGreen1          .6039,    1,        .6039
#define   PaleGreen2          .5647,    .9333,    .5647
#define   PaleGreen3          .4863,    .8039,    .4863
#define   PaleGreen4          .3294,    .5451,    .3294
#define   PaleTurquoise       .6863,    .9333,    .9333
#define   PaleTurquoise1      .7333,    1,        1
#define   PaleTurquoise2      .6824,    .9333,    .9333
#define   PaleTurquoise3      .5882,    .8039,    .8039
#define   PaleTurquoise4      .4,       .5451,    .5451
#define   PaleVioletRed       .8588,    .4392,    .5765
#define   PaleVioletRed1      1,        .5098,    .6706
#define   PaleVioletRed2      .9333,    .4745,    .6235
#define   PaleVioletRed3      .8039,    .4078,    .5373
#define   PaleVioletRed4      .5451,    .2784,    .3647
#define   PapayaWhip          1,        .9373,    .8353
#define   PeachPuff 1,        .8549,    .7255
#define   PeachPuff1          1,        .8549,    .7255
#define   PeachPuff2          .9333,    .7961,    .6784
#define   PeachPuff3          .8039,    .6863,    .5843
#define   PeachPuff4          .5451,    .4667,    .3961
#define   Peru      .8039,    .5216,    .2471
#define   Pink      1,        .7529,    .7961
#define   Pink1     1,        .7098,    .7725
#define   Pink2     .9333,    .6627,    .7216
#define   Pink3     .8039,    .5686,    .6196
#define   Pink4     .5451,    .3882,    .4235
#define   Plum      .8667,    .6275,    .8667
#define   Plum1     1,        .7333,    1
#define   Plum2     .9333,    .6824,    .9333
#define   Plum3     .8039,    .5882,    .8039
#define   Plum4     .5451,    .4,       .5451
#define   PowderBlue          .6902,    .8784,    .902
#define   Purple    .6275,    .1255,    .9412
#define   Purple1   .6078,    .1882,    1
#define   Purple2   .5686,    .1725,    .9333
#define   Purple3   .4902,    .149,     .8039
#define   Purple4   .3333,    .102,     .5451
#define   Red       1,        0,        0
#define   Red1      1,        0,        0
#define   Red2      .9333,    0,        0
#define   Red3      .8039,    0,        0
#define   Red4      .5451,    0,        0
#define   RosyBrown .7373,    .5608,    .5608
#define   RosyBrown1          1,        .7569,    .7569
#define   RosyBrown2          .9333,    .7059,    .7059
#define   RosyBrown3          .8039,    .6078,    .6078
#define   RosyBrown4          .5451,    .4118,    .4118
#define   RoyalBlue .2549,    .4118,    .8824
#define   RoyalBlue1          .2824,    .4627,    1
#define   RoyalBlue2          .2627,    .4314,    .9333
#define   RoyalBlue3          .2275,    .3725,    .8039
#define   RoyalBlue4          .1529,    .251,     .5451
#define   SaddleBrown         .5451,    .2706,    .07451
#define   Salmon    .9804,    .502,     .4471
#define   Salmon1   1,        .549,     .4118
#define   Salmon2   .9333,    .5098,    .3843
#define   Salmon3   .8039,    .4392,    .3294
#define   Salmon4   .5451,    .298,     .2235
#define   SandyBrown          .9569,    .6431,    .3765
#define   SeaGreen  .1804,    .5451,    .3412
#define   SeaGreen1 .3294,    1,        .6235
#define   SeaGreen2 .3059,    .9333,    .5804
#define   SeaGreen3 .2627,    .8039,    .502
#define   SeaGreen4 .1804,    .5451,    .3412
#define   Seashell  1,        .9608,    .9333
#define   Seashell1 1,        .9608,    .9333
#define   Seashell2 .9333,    .898,     .8706
#define   Seashell3 .8039,    .7725,    .749
#define   Seashell4 .5451,    .5255,    .5098
#define   Sienna    .6275,    .3216,    .1765
#define   Sienna1   1,        .5098,    .2784
#define   Sienna2   .9333,    .4745,    .2588
#define   Sienna3   .8039,    .4078,    .2235
#define   Sienna4   .5451,    .2784,    .149
#define   SkyBlue   .5294,    .8078,    .9216
#define   SkyBlue1  .5294,    .8078,    1
#define   SkyBlue2  .4941,    .7529,    .9333
#define   SkyBlue3  .4235,    .651,     .8039
#define   SkyBlue4  .2902,    .4392,    .5451
#define   SlateBlue .4157,    .3529,    .8039
#define   SlateBlue1          .5137,    .4353,    1
#define   SlateBlue2          .4784,    .4039,    .9333
#define   SlateBlue3          .4118,    .349,     .8039
#define   SlateBlue4          .2784,    .2353,    .5451
#define   SlateGray .4392,    .502,     .5647
#define   SlateGray1          .7765,    .8863,    1
#define   SlateGray2          .7255,    .8275,    .9333
#define   SlateGray3          .6235,    .7137,    .8039
#define   SlateGray4          .4235,    .4824,    .5451
#define   SlateGrey .4392,    .502,     .5647
#define   Snow      1,        .9804,    .9804
#define   Snow1     1,        .9804,    .9804
#define   Snow2     .9333,    .9137,    .9137
#define   Snow3     .8039,    .7882,    .7882
#define   Snow4     .5451,    .5373,    .5373
#define   SpringGreen         0,        1,        .498
#define   SpringGreen1        0,        1,        .498
#define   SpringGreen2        0,        .9333,    .4627
#define   SpringGreen3        0,        .8039,    .4
#define   SpringGreen4        0,        .5451,    .2706
#define   SteelBlue .2745,    .5098,    .7059
#define   SteelBlue1          .3882,    .7216,    1
#define   SteelBlue2          .3608,    .6745,    .9333
#define   SteelBlue3          .3098,    .5804,    .8039
#define   SteelBlue4          .2118,    .3922,    .5451
#define   Tan       .8235,    .7059,    .549
#define   Tan1      1,        .6471,    .3098
#define   Tan2      .9333,    .6039,    .2863
#define   Tan3      .8039,    .5216,    .2471
#define   Tan4      .5451,    .3529,    .1686
#define   Thistle   .8471,    .749,     .8471
#define   Thistle1  1,        .8824,    1
#define   Thistle2  .9333,    .8235,    .9333
#define   Thistle3  .8039,    .7098,    .8039
#define   Thistle4  .5451,    .4824,    .5451
#define   Tomato    1,        .3882,    .2784
#define   Tomato1   1,        .3882,    .2784
#define   Tomato2   .9333,    .3608,    .2588
#define   Tomato3   .8039,    .3098,    .2235
#define   Tomato4   .5451,    .2118,    .149
#define   Turquoise .251,     .8784,    .8157
#define   Turquoise1          0,        .9608,    1
#define   Turquoise2          0,        .898,     .9333
#define   Turquoise3          0,        .7725,    .8039
#define   Turquoise4          0,        .5255,    .5451
#define   Violet    .9333,    .5098,    .9333
#define   VioletRed .8157,    .1255,    .5647
#define   VioletRed1          1,        .2431,    .5882
#define   VioletRed2          .9333,    .2275,    .549
#define   VioletRed3          .8039,    .1961,    .4706
#define   VioletRed4          .5451,    .1333,    .3216
#define   Wheat     .9608,    .8706,    .702
#define   Wheat1    1,        .9059,    .7294
#define   Wheat2    .9333,    .8471,    .6824
#define   Wheat3    .8039,    .7294,    .5882
#define   Wheat4    .5451,    .4941,    .4
#define   White     1,        1,        1
#define   WhiteSmoke          .9608,    .9608,    .9608
#define   Yellow    1,        1,        0
#define   Yellow1   1,        1,        0
#define   Yellow2   .9333,    .9333,    0
#define   Yellow3   .8039,    .8039,    0
#define   Yellow4   .5451,    .5451,    0
#define   YellowGreen         .6039,    .8039,    .1961

char	*P_nu2str(float num);
void	P_arc(float xcentr, float ycentr, float radius, float angl, float arc, void (*func)(float x,float y,int dash), int dash);
void	P_arcr(float dx, float dy, float a, void (*func)(float x,float y,int dash), int dash);
void	P_clip(float xmi, float ymi, float xma, float yma, int mm);
void	P_clipbs(void);
void	P_dm(float xd, float yd, float zd, float *xm, float *ym, float *zm);
void	P_dp(float xx, float yy, float *x, float *y);
void	P_err(int errno,char *str);
int	P_font(char *fontname, float *widths,float *Xsize);
void	P_hrinv(void);
void	P_mp(float xmm,float ymm,float *xplit,float *yplit);
void	P_p(float x, float y, int dash);
void	P_pd(float xx, float yy, float *x, float *y);
void	P_plotr(float x, float y, int dash);
float	P_pop(void);
int	P_popi(void);
void	P_push(float v);
void	P_pushi(int v);
void	P_rect(float x1, float y1, float x2, float y2, void (*)(float, float, 
	       float *,float *) );
void	P_set(void);
void	P_swap(float *a, float *b);
void	P_update(void);
void	P_winupd(float x, float y);
void	plarc(float xcentr, float ycentr, float radius, float angl, float arc,
	      int dash);
void	plarcm(float xcentr, float ycentr, float radius, float angl, float arc,
	       int dash);
void	plarcr(float dx, float dy, float a, int dash);
void	plarcrm(float dx, float dy, float a, int dash);
void	plarrow(float dx, float dy, float dptr, float angs, float angl,
		int dubbel, int open, int filled, int perp, char *text);
void	plarrowm(float dx, float dy, float dptr, float angs, float angl,
		int dubbel, int open, int filled, int perp, char *text);
void	plaxes(float xleft, float ybot, float xright, float ytop, float xlen,
	       float ylen, char *xtext, char *ytext, char *text);
void	plaxfit(float *x, float *y, int n, float dproc, float xl, float yl,
		char *xtext, char *ytext, char *text);
void	plblock(float x1, float y1, float z1, float x2, float y2, float z2);
void	plblockm(float x1, float y1, float z1, float x2, float y2, float z2);
void	plbox(float x1, float y1, float x2, float y2, float r);
void	plboxm(float x1, float y1, float x2, float y2, float r);
void	plbutton(char *label,void (*func)(void));
void	plclip(float xmi, float ymi, float xma, float yma);
void	plclipm(float xmi, float ymi, float xma, float yma);
void	plcolor(float red, float green, float blue);
void	plcontor(float *xy, float *x, float *y, int *nx, int *ny, int *nxa,
		  float *height, char *ident, int *dash);
void	pld(float x, float y);
void	pldm(float x,float y);
void	pldot(float x,float y,float pendia);
void	pldraw(void);
void	plend(void);
void	plevent(float x, float y, int key);
void	plexit(char *s);
void	pleye(float xeye, float yeye, float zeye, float xfoc, float yfoc, float zfoc);
void	pleyem(float xey, float yey, float zey, float xfoc, float yfoc, float zfoc);
void	plfcolor(float red, float green, float blue);
void	plfft(float *y, int n, int isign);
void	plfill(void);
void	plfont(void);
float	plformat(float dx, float dy, char *format,...);
void	plframe(float dist, float radius);
void	plfunc(float(*func)(float fx), float xmin, float ymin, float xmax,
	       float ymax, int dash);
void	plfunc3(float(*func)(float xf,float yf),
		float xmin, float ymin, float zmin,
		float xmax, float ymax, float zmax,
		float xcentr, float ycentr, float zcentr,
		float scale, float delta);
float	plget(int name);
void	plgets(char *mess, char *s);
void	plhairs(float x,float y,int hor,int vert);
void	plhiss(float *x, float *y, int n, int type, int baseline, float ybase,
	       int style_contour, float angle, float distance, int style_shading);
void	plhist(float *x, float *y, int n, int type, int baseline, float ybase); 
void	plinit(int drvr, char *file, float xsize, float ysize, float xorg,
	       float yorg, char *font1, char *font2);
void	plloop(void);
void	plmess(char *format,...);
void	plmvorg(float x, float y);
void	plmvorgm(float x, float y);
void	plot(float xx, float yy, int dash);
void	plot3(float x, float y, float z, int dash);
void	plotm3(float x, float y, float z, int dash);
void	plotm(float xx, float yy, int dash);
void	plotr(float xx, float yy, int dash);
void	plotr3(float x, float y, float z, int dash);
void	plotrm(float xx, float yy, int dash);
void	plotrm3(float x, float y, float z, int dash);
void	plpage(void);
void	plpgon(float *x, float *y, int n, int dash, int last);
void	plpie(float *v, int n, string_16 *label, float r, float x, float y, char *toptext, float topfac, char *bottomtext, float bottomfac );
void	plpline(float *x, float *y, int n, char *marker, int dash);
void	plpline3(float *x, float *y, float *z, int n, char *marker, int dash);
void	plpolar(float size, float angle, int dash);
void	plpolarm(float size, float angle, int dash);
void	plpolc(double *p);
void	plpolf(float *x, float *y, int n, int kk);
float	plpolv(float x);
void	plpoly(float *x, float *y, int n, int kk, float xmin, float xmax, int dash);
void	plpscomt(char *s);
void 	pllabels(float *x, float *y, char **labels, int n, float dx, float dy, float angle, int transparant);
void	plrect(float x1, float y1, float x2, float y2);
void	plrectm(float x1, float y1, float x2, float y2);
void	plrectr(float dx, float dy);
void	plrectrm(float dx, float dy);
void	plreserv(float xrg, float yrg, float yhigh);
void	plrotate(float angle);
void	plsave(void);
void	plscale3(float xmin, float ymin, float zmin, float xmax, float ymax, float zmax, float xl, float yl, float zl);
void	plset(int name, float value);
void	plshade(float *xvert, float *yvert, int nvert, float dir, float wmesh, int dash);
float	plsize(char *s);
void	plsmooth(float *a, int n, int k); 
void	plsort(float *x, float *y, int n);
void	plsymbol(int isym);
void	pltext(char *s); 
void	pltext0(char *text); 
void	pltrace(float(*f)(float, float), float xmin, float ymin, float xmax, float ymax, float resol, float grid, char *ident, int dash);
void	plu(float x, float y);
void	plum(float x,float y);
void	plunclip(void);
void	plunsave(void);
void	plxbar(float v1,float v2);
void	plybar(float v1,float v2);
#endif

// $Id$
