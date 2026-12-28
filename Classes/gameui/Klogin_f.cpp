#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "Klogin_f.h"
#include "Klogin.h"
#include "KuiSelserver.h"
#include "../engine/CXmlStream.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
//#include "../gameui/PopupLayer.h"
#include "../gameui/KuiAccreg.h"
//#include "../engine/KPalette.h"
#include "../engine/KCodec.h"
#include "../engine/KCodecLzo.h"
#include "../engine/KFile.h"
#include "../engine/KFilePath.h"
#include "../engine/KList.h"
#include "../engine/KMemBase.h"
#include "../engine/KMemClass.h"
#include "../engine/KMemStack.h"
#include "../engine/KNode.h"
#include "../engine/KPakFile.h"
#include "../engine/KStrBase.h"
#include "../engine/KPakList.h"
#include "../engine/XPackFile.h"
#include "../engine/dataChecksum.h"
#include "../gamescene/KUpdateLayer.h"
#include "../gameui/KuiOptions.h"
#include "../gameui/KuiWarnInfo.h"
#include "../gameui/KuiShowSprite.h"
#include "../gameui/KuiEffectMenu.h"
#include "../manager/SoundManager.h"

#ifdef WIN32
#include <tchar.h>
#endif

#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)

#include "jni/Java_org_cocos2dx_lib_Cocos2dxHelper.h"

#endif
extern iCoreShell *g_pCoreShell;
extern KImageStore2 m_ImageStore; //全局调用

KClientCallback g_ClientCallback;

#include <list>

USING_NS_CC;

Scene *Klogin_f::scene() {
    // 'scene' is an autorelease object
    Scene *scene = Scene::create();

    // 'layer' is an autorelease object
    Klogin_f *layer = Klogin_f::create();

    // add layer as a child to scene
    scene->addChild(layer);

    // return the scene
    return scene;
}

// on "init" you need to initialize your instance
bool Klogin_f::init() {
    //////////////////////////////
    // 1. super init first
    if (!Layer::init()) {
        return false;
    }
    _one = false;
    palletes[0][0] = 0;
    palletes[0][1] = 0;
    palletes[0][2] = 0;
    palletes[0][3] = 0;
    palletes[1][0] = -1;
    palletes[1][1] = -128;
    palletes[1][2] = 0;
    palletes[1][3] = 0;
    palletes[2][0] = -1;
    palletes[2][1] = 0;
    palletes[2][2] = -128;
    palletes[2][3] = 0;
    palletes[3][0] = -1;
    palletes[3][1] = -128;
    palletes[3][2] = -128;
    palletes[3][3] = 0;
    palletes[4][0] = -1;
    palletes[4][1] = 0;
    palletes[4][2] = 0;
    palletes[4][3] = -128;
    palletes[5][0] = -1;
    palletes[5][1] = -128;
    palletes[5][2] = 0;
    palletes[5][3] = -128;
    palletes[6][0] = -1;
    palletes[6][1] = 0;
    palletes[6][2] = -128;
    palletes[6][3] = -128;
    palletes[7][0] = -1;
    palletes[7][1] = -64;
    palletes[7][2] = -64;
    palletes[7][3] = -64;
    palletes[8][0] = -1;
    palletes[8][1] = 85;
    palletes[8][2] = -128;
    palletes[8][3] = -105;
    palletes[9][0] = -1;
    palletes[9][1] = -99;
    palletes[9][2] = -71;
    palletes[9][3] = -56;
    palletes[10][0] = -1;
    palletes[10][1] = 123;
    palletes[10][2] = 115;
    palletes[10][3] = 115;
    palletes[11][0] = -1;
    palletes[11][1] = 45;
    palletes[11][2] = 41;
    palletes[11][3] = 41;
    palletes[12][0] = -1;
    palletes[12][1] = 90;
    palletes[12][2] = 82;
    palletes[12][3] = 82;
    palletes[13][0] = -1;
    palletes[13][1] = 99;
    palletes[13][2] = 90;
    palletes[13][3] = 90;
    palletes[14][0] = -1;
    palletes[14][1] = 66;
    palletes[14][2] = 57;
    palletes[14][3] = 57;
    palletes[15][0] = -1;
    palletes[15][1] = 29;
    palletes[15][2] = 24;
    palletes[15][3] = 24;
    palletes[16][0] = -1;
    palletes[16][1] = 24;
    palletes[16][2] = 16;
    palletes[16][3] = 16;
    palletes[17][0] = -1;
    palletes[17][1] = 41;
    palletes[17][2] = 24;
    palletes[17][3] = 24;
    palletes[18][0] = -1;
    palletes[18][1] = 16;
    palletes[18][2] = 8;
    palletes[18][3] = 8;
    palletes[19][0] = -1;
    palletes[19][1] = -14;
    palletes[19][2] = 121;
    palletes[19][3] = 113;
    palletes[20][0] = -1;
    palletes[20][1] = -31;
    palletes[20][2] = 103;
    palletes[20][3] = 95;
    palletes[21][0] = -1;
    palletes[21][1] = -1;
    palletes[21][2] = 90;
    palletes[21][3] = 90;
    palletes[22][0] = -1;
    palletes[22][1] = -1;
    palletes[22][2] = 49;
    palletes[22][3] = 49;
    palletes[23][0] = -1;
    palletes[23][1] = -42;
    palletes[23][2] = 90;
    palletes[23][3] = 82;
    palletes[24][0] = -1;
    palletes[24][1] = -108;
    palletes[24][2] = 16;
    palletes[24][3] = 0;
    palletes[25][0] = -1;
    palletes[25][1] = -108;
    palletes[25][2] = 41;
    palletes[25][3] = 24;
    palletes[26][0] = -1;
    palletes[26][1] = 57;
    palletes[26][2] = 8;
    palletes[26][3] = 0;
    palletes[27][0] = -1;
    palletes[27][1] = 115;
    palletes[27][2] = 16;
    palletes[27][3] = 0;
    palletes[28][0] = -1;
    palletes[28][1] = -75;
    palletes[28][2] = 24;
    palletes[28][3] = 0;
    palletes[29][0] = -1;
    palletes[29][1] = -67;
    palletes[29][2] = 99;
    palletes[29][3] = 82;
    palletes[30][0] = -1;
    palletes[30][1] = 66;
    palletes[30][2] = 24;
    palletes[30][3] = 16;
    palletes[31][0] = -1;
    palletes[31][1] = -1;
    palletes[31][2] = -86;
    palletes[31][3] = -103;
    palletes[32][0] = -1;
    palletes[32][1] = 90;
    palletes[32][2] = 16;
    palletes[32][3] = 0;
    palletes[33][0] = -1;
    palletes[33][1] = 115;
    palletes[33][2] = 57;
    palletes[33][3] = 41;
    palletes[34][0] = -1;
    palletes[34][1] = -91;
    palletes[34][2] = 74;
    palletes[34][3] = 49;
    palletes[35][0] = -1;
    palletes[35][1] = -108;
    palletes[35][2] = 123;
    palletes[35][3] = 115;
    palletes[36][0] = -1;
    palletes[36][1] = -67;
    palletes[36][2] = 82;
    palletes[36][3] = 49;
    palletes[37][0] = -1;
    palletes[37][1] = 82;
    palletes[37][2] = 33;
    palletes[37][3] = 16;
    palletes[38][0] = -1;
    palletes[38][1] = 123;
    palletes[38][2] = 49;
    palletes[38][3] = 24;
    palletes[39][0] = -1;
    palletes[39][1] = 45;
    palletes[39][2] = 24;
    palletes[39][3] = 16;
    palletes[40][0] = -1;
    palletes[40][1] = -116;
    palletes[40][2] = 74;
    palletes[40][3] = 49;
    palletes[41][0] = -1;
    palletes[41][1] = -108;
    palletes[41][2] = 41;
    palletes[41][3] = 0;
    palletes[42][0] = -1;
    palletes[42][1] = -67;
    palletes[42][2] = 49;
    palletes[42][3] = 0;
    palletes[43][0] = -1;
    palletes[43][1] = -58;
    palletes[43][2] = 115;
    palletes[43][3] = 82;
    palletes[44][0] = -1;
    palletes[44][1] = 107;
    palletes[44][2] = 49;
    palletes[44][3] = 24;
    palletes[45][0] = -1;
    palletes[45][1] = -58;
    palletes[45][2] = 107;
    palletes[45][3] = 66;
    palletes[46][0] = -1;
    palletes[46][1] = -50;
    palletes[46][2] = 74;
    palletes[46][3] = 0;
    palletes[47][0] = -1;
    palletes[47][1] = -91;
    palletes[47][2] = 99;
    palletes[47][3] = 57;
    palletes[48][0] = -1;
    palletes[48][1] = 90;
    palletes[48][2] = 49;
    palletes[48][3] = 24;
    palletes[49][0] = -1;
    palletes[49][1] = 42;
    palletes[49][2] = 16;
    palletes[49][3] = 0;
    palletes[50][0] = -1;
    palletes[50][1] = 21;
    palletes[50][2] = 8;
    palletes[50][3] = 0;
    palletes[51][0] = -1;
    palletes[51][1] = 58;
    palletes[51][2] = 24;
    palletes[51][3] = 0;
    palletes[52][0] = 255;
    palletes[52][1] = 8;
    palletes[52][2] = 0;
    palletes[52][3] = 0;
    palletes[53][0] = -1;
    palletes[53][1] = 41;
    palletes[53][2] = 0;
    palletes[53][3] = 0;
    palletes[54][0] = -1;
    palletes[54][1] = 74;
    palletes[54][2] = 0;
    palletes[54][3] = 0;
    palletes[55][0] = -1;
    palletes[55][1] = -99;
    palletes[55][2] = 0;
    palletes[55][3] = 0;
    palletes[56][0] = -1;
    palletes[56][1] = -36;
    palletes[56][2] = 0;
    palletes[56][3] = 0;
    palletes[57][0] = -1;
    palletes[57][1] = -34;
    palletes[57][2] = 0;
    palletes[57][3] = 0;
    palletes[58][0] = -1;
    palletes[58][1] = -5;
    palletes[58][2] = 0;
    palletes[58][3] = 0;
    palletes[59][0] = -1;
    palletes[59][1] = -100;
    palletes[59][2] = 115;
    palletes[59][3] = 82;
    palletes[60][0] = -1;
    palletes[60][1] = -108;
    palletes[60][2] = 107;
    palletes[60][3] = 74;
    palletes[61][0] = -1;
    palletes[61][1] = 115;
    palletes[61][2] = 74;
    palletes[61][3] = 41;
    palletes[62][0] = -1;
    palletes[62][1] = 82;
    palletes[62][2] = 49;
    palletes[62][3] = 24;
    palletes[63][0] = -1;
    palletes[63][1] = -116;
    palletes[63][2] = 74;
    palletes[63][3] = 24;
    palletes[64][0] = -1;
    palletes[64][1] = -120;
    palletes[64][2] = 68;
    palletes[64][3] = 17;
    palletes[65][0] = -1;
    palletes[65][1] = 74;
    palletes[65][2] = 33;
    palletes[65][3] = 0;
    palletes[66][0] = -1;
    palletes[66][1] = 33;
    palletes[66][2] = 24;
    palletes[66][3] = 16;
    palletes[67][0] = -1;
    palletes[67][1] = -42;
    palletes[67][2] = -108;
    palletes[67][3] = 90;
    palletes[68][0] = -1;
    palletes[68][1] = -58;
    palletes[68][2] = 107;
    palletes[68][3] = 33;
    palletes[69][0] = -1;
    palletes[69][1] = -17;
    palletes[69][2] = 107;
    palletes[69][3] = 0;
    palletes[70][0] = -1;
    palletes[70][1] = -1;
    palletes[70][2] = 119;
    palletes[70][3] = 0;
    palletes[71][0] = -1;
    palletes[71][1] = -91;
    palletes[71][2] = -108;
    palletes[71][3] = -124;
    palletes[72][0] = -1;
    palletes[72][1] = 66;
    palletes[72][2] = 49;
    palletes[72][3] = 33;
    palletes[73][0] = -1;
    palletes[73][1] = 24;
    palletes[73][2] = 16;
    palletes[73][3] = 8;
    palletes[74][0] = -1;
    palletes[74][1] = 41;
    palletes[74][2] = 24;
    palletes[74][3] = 8;
    palletes[75][0] = -1;
    palletes[75][1] = 33;
    palletes[75][2] = 16;
    palletes[75][3] = 0;
    palletes[76][0] = -1;
    palletes[76][1] = 57;
    palletes[76][2] = 41;
    palletes[76][3] = 24;
    palletes[77][0] = -1;
    palletes[77][1] = -116;
    palletes[77][2] = 99;
    palletes[77][3] = 57;
    palletes[78][0] = -1;
    palletes[78][1] = 66;
    palletes[78][2] = 41;
    palletes[78][3] = 16;
    palletes[79][0] = -1;
    palletes[79][1] = 107;
    palletes[79][2] = 66;
    palletes[79][3] = 24;
    palletes[80][0] = -1;
    palletes[80][1] = 123;
    palletes[80][2] = 74;
    palletes[80][3] = 24;
    palletes[81][0] = -1;
    palletes[81][1] = -108;
    palletes[81][2] = 74;
    palletes[81][3] = 0;
    palletes[82][0] = -1;
    palletes[82][1] = -116;
    palletes[82][2] = -124;
    palletes[82][3] = 123;
    palletes[83][0] = -1;
    palletes[83][1] = 107;
    palletes[83][2] = 99;
    palletes[83][3] = 90;
    palletes[84][0] = -1;
    palletes[84][1] = 74;
    palletes[84][2] = 66;
    palletes[84][3] = 57;
    palletes[85][0] = -1;
    palletes[85][1] = 41;
    palletes[85][2] = 33;
    palletes[85][3] = 24;
    palletes[86][0] = -1;
    palletes[86][1] = 70;
    palletes[86][2] = 57;
    palletes[86][3] = 41;
    palletes[87][0] = -1;
    palletes[87][1] = -75;
    palletes[87][2] = -91;
    palletes[87][3] = -108;
    palletes[88][0] = -1;
    palletes[88][1] = 123;
    palletes[88][2] = 107;
    palletes[88][3] = 90;
    palletes[89][0] = -1;
    palletes[89][1] = -50;
    palletes[89][2] = -79;
    palletes[89][3] = -108;
    palletes[90][0] = -1;
    palletes[90][1] = -91;
    palletes[90][2] = -116;
    palletes[90][3] = 115;
    palletes[91][0] = -1;
    palletes[91][1] = -116;
    palletes[91][2] = 115;
    palletes[91][3] = 90;
    palletes[92][0] = -1;
    palletes[92][1] = -75;
    palletes[92][2] = -108;
    palletes[92][3] = 115;
    palletes[93][0] = -1;
    palletes[93][1] = -42;
    palletes[93][2] = -91;
    palletes[93][3] = 115;
    palletes[94][0] = -1;
    palletes[94][1] = -17;
    palletes[94][2] = -91;
    palletes[94][3] = 74;
    palletes[95][0] = -1;
    palletes[95][1] = -17;
    palletes[95][2] = -58;
    palletes[95][3] = -116;
    palletes[96][0] = -1;
    palletes[96][1] = 123;
    palletes[96][2] = 99;
    palletes[96][3] = 66;
    palletes[97][0] = -1;
    palletes[97][1] = 107;
    palletes[97][2] = 86;
    palletes[97][3] = 57;
    palletes[98][0] = -1;
    palletes[98][1] = -67;
    palletes[98][2] = -108;
    palletes[98][3] = 90;
    palletes[99][0] = -1;
    palletes[99][1] = 99;
    palletes[99][2] = 57;
    palletes[99][3] = 0;
    palletes[100][0] = -1;
    palletes[100][1] = -42;
    palletes[100][2] = -58;
    palletes[100][3] = -83;
    palletes[101][0] = -1;
    palletes[101][1] = 82;
    palletes[101][2] = 66;
    palletes[101][3] = 41;
    palletes[102][0] = -1;
    palletes[102][1] = -108;
    palletes[102][2] = 99;
    palletes[102][3] = 24;
    palletes[103][0] = -1;
    palletes[103][1] = -17;
    palletes[103][2] = -42;
    palletes[103][3] = -83;
    palletes[104][0] = -1;
    palletes[104][1] = -91;
    palletes[104][2] = -116;
    palletes[104][3] = 99;
    palletes[105][0] = -1;
    palletes[105][1] = 99;
    palletes[105][2] = 90;
    palletes[105][3] = 74;
    palletes[106][0] = -1;
    palletes[106][1] = -67;
    palletes[106][2] = -91;
    palletes[106][3] = 123;
    palletes[107][0] = -1;
    palletes[107][1] = 90;
    palletes[107][2] = 66;
    palletes[107][3] = 24;
    palletes[108][0] = -1;
    palletes[108][1] = -67;
    palletes[108][2] = -116;
    palletes[108][3] = 49;
    palletes[109][0] = -1;
    palletes[109][1] = 53;
    palletes[109][2] = 49;
    palletes[109][3] = 41;
    palletes[110][0] = -1;
    palletes[110][1] = -108;
    palletes[110][2] = -124;
    palletes[110][3] = 99;
    palletes[111][0] = -1;
    palletes[111][1] = 123;
    palletes[111][2] = 107;
    palletes[111][3] = 74;
    palletes[112][0] = -1;
    palletes[112][1] = -91;
    palletes[112][2] = -116;
    palletes[112][3] = 90;
    palletes[113][0] = -1;
    palletes[113][1] = 90;
    palletes[113][2] = 74;
    palletes[113][3] = 41;
    palletes[114][0] = -1;
    palletes[114][1] = -100;
    palletes[114][2] = 123;
    palletes[114][3] = 57;
    palletes[115][0] = -1;
    palletes[115][1] = 66;
    palletes[115][2] = 49;
    palletes[115][3] = 16;
    palletes[116][0] = -1;
    palletes[116][1] = -17;
    palletes[116][2] = -83;
    palletes[116][3] = 33;
    palletes[117][0] = -1;
    palletes[117][1] = 24;
    palletes[117][2] = 16;
    palletes[117][3] = 0;
    palletes[118][0] = -1;
    palletes[118][1] = 41;
    palletes[118][2] = 33;
    palletes[118][3] = 0;
    palletes[119][0] = -1;
    palletes[119][1] = -100;
    palletes[119][2] = 107;
    palletes[119][3] = 0;
    palletes[120][0] = -1;
    palletes[120][1] = -108;
    palletes[120][2] = -124;
    palletes[120][3] = 90;
    palletes[121][0] = -1;
    palletes[121][1] = 82;
    palletes[121][2] = 66;
    palletes[121][3] = 24;
    palletes[122][0] = -1;
    palletes[122][1] = 107;
    palletes[122][2] = 90;
    palletes[122][3] = 41;
    palletes[123][0] = -1;
    palletes[123][1] = 123;
    palletes[123][2] = 99;
    palletes[123][3] = 33;
    palletes[124][0] = -1;
    palletes[124][1] = -100;
    palletes[124][2] = 123;
    palletes[124][3] = 33;
    palletes[125][0] = -1;
    palletes[125][1] = -34;
    palletes[125][2] = -91;
    palletes[125][3] = 0;
    palletes[126][0] = -1;
    palletes[126][1] = 90;
    palletes[126][2] = 82;
    palletes[126][3] = 57;
    palletes[127][0] = -1;
    palletes[127][1] = 49;
    palletes[127][2] = 41;
    palletes[127][3] = 16;
    palletes[128][0] = -1;
    palletes[128][1] = -50;
    palletes[128][2] = -67;
    palletes[128][3] = 123;
    palletes[129][0] = -1;
    palletes[129][1] = 99;
    palletes[129][2] = 90;
    palletes[129][3] = 57;
    palletes[130][0] = -1;
    palletes[130][1] = -108;
    palletes[130][2] = -124;
    palletes[130][3] = 74;
    palletes[131][0] = -1;
    palletes[131][1] = -58;
    palletes[131][2] = -91;
    palletes[131][3] = 41;
    palletes[132][0] = -1;
    palletes[132][1] = 16;
    palletes[132][2] = -100;
    palletes[132][3] = 24;
    palletes[133][0] = -1;
    palletes[133][1] = 66;
    palletes[133][2] = -116;
    palletes[133][3] = 74;
    palletes[134][0] = -1;
    palletes[134][1] = 49;
    palletes[134][2] = -116;
    palletes[134][3] = 66;
    palletes[135][0] = -1;
    palletes[135][1] = 16;
    palletes[135][2] = -108;
    palletes[135][3] = 41;
    palletes[136][0] = -1;
    palletes[136][1] = 8;
    palletes[136][2] = 24;
    palletes[136][3] = 16;
    palletes[137][0] = -1;
    palletes[137][1] = 8;
    palletes[137][2] = 24;
    palletes[137][3] = 24;
    palletes[138][0] = -1;
    palletes[138][1] = 8;
    palletes[138][2] = 41;
    palletes[138][3] = 16;
    palletes[139][0] = -1;
    palletes[139][1] = 24;
    palletes[139][2] = 66;
    palletes[139][3] = 41;
    palletes[140][0] = -1;
    palletes[140][1] = -91;
    palletes[140][2] = -75;
    palletes[140][3] = -83;
    palletes[141][0] = -1;
    palletes[141][1] = 107;
    palletes[141][2] = 115;
    palletes[141][3] = 115;
    palletes[142][0] = -1;
    palletes[142][1] = 24;
    palletes[142][2] = 41;
    palletes[142][3] = 41;
    palletes[143][0] = -1;
    palletes[143][1] = 24;
    palletes[143][2] = 66;
    palletes[143][3] = 74;
    palletes[144][0] = -1;
    palletes[144][1] = 49;
    palletes[144][2] = 66;
    palletes[144][3] = 74;
    palletes[145][0] = -1;
    palletes[145][1] = 99;
    palletes[145][2] = -58;
    palletes[145][3] = -34;
    palletes[146][0] = -1;
    palletes[146][1] = 68;
    palletes[146][2] = -35;
    palletes[146][3] = -1;
    palletes[147][0] = -1;
    palletes[147][1] = -116;
    palletes[147][2] = -42;
    palletes[147][3] = -17;
    palletes[148][0] = -1;
    palletes[148][1] = 115;
    palletes[148][2] = 107;
    palletes[148][3] = 57;
    palletes[149][0] = -1;
    palletes[149][1] = -9;
    palletes[149][2] = -34;
    palletes[149][3] = 57;
    palletes[150][0] = -1;
    palletes[150][1] = -9;
    palletes[150][2] = -17;
    palletes[150][3] = -116;
    palletes[151][0] = -1;
    palletes[151][1] = -9;
    palletes[151][2] = -25;
    palletes[151][3] = 0;
    palletes[152][0] = -1;
    palletes[152][1] = 107;
    palletes[152][2] = 107;
    palletes[152][3] = 90;
    palletes[153][0] = -1;
    palletes[153][1] = 90;
    palletes[153][2] = -116;
    palletes[153][3] = -91;
    palletes[154][0] = -1;
    palletes[154][1] = 57;
    palletes[154][2] = -75;
    palletes[154][3] = -17;
    palletes[155][0] = -1;
    palletes[155][1] = 74;
    palletes[155][2] = -100;
    palletes[155][3] = -50;
    palletes[156][0] = -1;
    palletes[156][1] = 49;
    palletes[156][2] = -124;
    palletes[156][3] = -75;
    palletes[157][0] = -1;
    palletes[157][1] = 49;
    palletes[157][2] = 82;
    palletes[157][3] = 107;
    palletes[158][0] = -1;
    palletes[158][1] = -34;
    palletes[158][2] = -34;
    palletes[158][3] = -42;
    palletes[159][0] = -1;
    palletes[159][1] = -67;
    palletes[159][2] = -67;
    palletes[159][3] = -75;
    palletes[160][0] = -1;
    palletes[160][1] = -116;
    palletes[160][2] = -116;
    palletes[160][3] = -124;
    palletes[161][0] = -1;
    palletes[161][1] = -9;
    palletes[161][2] = -9;
    palletes[161][3] = -34;
    palletes[162][0] = -1;
    palletes[162][1] = 0;
    palletes[162][2] = 8;
    palletes[162][3] = 24;
    palletes[163][0] = -1;
    palletes[163][1] = 8;
    palletes[163][2] = 24;
    palletes[163][3] = 57;
    palletes[164][0] = -1;
    palletes[164][1] = 8;
    palletes[164][2] = 16;
    palletes[164][3] = 41;
    palletes[165][0] = -1;
    palletes[165][1] = 8;
    palletes[165][2] = 24;
    palletes[165][3] = 0;
    palletes[166][0] = -1;
    palletes[166][1] = 8;
    palletes[166][2] = 41;
    palletes[166][3] = 0;
    palletes[167][0] = -1;
    palletes[167][1] = 0;
    palletes[167][2] = 82;
    palletes[167][3] = -91;
    palletes[168][0] = -1;
    palletes[168][1] = 0;
    palletes[168][2] = 123;
    palletes[168][3] = -34;
    palletes[169][0] = -1;
    palletes[169][1] = 16;
    palletes[169][2] = 41;
    palletes[169][3] = 74;
    palletes[170][0] = -1;
    palletes[170][1] = 16;
    palletes[170][2] = 57;
    palletes[170][3] = 107;
    palletes[171][0] = -1;
    palletes[171][1] = 16;
    palletes[171][2] = 82;
    palletes[171][3] = -116;
    palletes[172][0] = -1;
    palletes[172][1] = 33;
    palletes[172][2] = 90;
    palletes[172][3] = -91;
    palletes[173][0] = -1;
    palletes[173][1] = 16;
    palletes[173][2] = 49;
    palletes[173][3] = 90;
    palletes[174][0] = -1;
    palletes[174][1] = 16;
    palletes[174][2] = 66;
    palletes[174][3] = -124;
    palletes[175][0] = -1;
    palletes[175][1] = 49;
    palletes[175][2] = 82;
    palletes[175][3] = -124;
    palletes[176][0] = -1;
    palletes[176][1] = 24;
    palletes[176][2] = 33;
    palletes[176][3] = 49;
    palletes[177][0] = -1;
    palletes[177][1] = 74;
    palletes[177][2] = 90;
    palletes[177][3] = 123;
    palletes[178][0] = -1;
    palletes[178][1] = 82;
    palletes[178][2] = 107;
    palletes[178][3] = -91;
    palletes[179][0] = -1;
    palletes[179][1] = 41;
    palletes[179][2] = 57;
    palletes[179][3] = 99;
    palletes[180][0] = -1;
    palletes[180][1] = 16;
    palletes[180][2] = 74;
    palletes[180][3] = -34;
    palletes[181][0] = -1;
    palletes[181][1] = 41;
    palletes[181][2] = 41;
    palletes[181][3] = 33;
    palletes[182][0] = -1;
    palletes[182][1] = 74;
    palletes[182][2] = 74;
    palletes[182][3] = 57;
    palletes[183][0] = -1;
    palletes[183][1] = 41;
    palletes[183][2] = 41;
    palletes[183][3] = 24;
    palletes[184][0] = -1;
    palletes[184][1] = 74;
    palletes[184][2] = 74;
    palletes[184][3] = 41;
    palletes[185][0] = -1;
    palletes[185][1] = 123;
    palletes[185][2] = 123;
    palletes[185][3] = 66;
    palletes[186][0] = -1;
    palletes[186][1] = -100;
    palletes[186][2] = -100;
    palletes[186][3] = 74;
    palletes[187][0] = -1;
    palletes[187][1] = 90;
    palletes[187][2] = 90;
    palletes[187][3] = 41;
    palletes[188][0] = -1;
    palletes[188][1] = 66;
    palletes[188][2] = 66;
    palletes[188][3] = 20;
    palletes[189][0] = -1;
    palletes[189][1] = 57;
    palletes[189][2] = 57;
    palletes[189][3] = 0;
    palletes[190][0] = -1;
    palletes[190][1] = 89;
    palletes[190][2] = 89;
    palletes[190][3] = 0;
    palletes[191][0] = -1;
    palletes[191][1] = -54;
    palletes[191][2] = 53;
    palletes[191][3] = 44;
    palletes[192][0] = -1;
    palletes[192][1] = 107;
    palletes[192][2] = 115;
    palletes[192][3] = 33;
    palletes[193][0] = -1;
    palletes[193][1] = 41;
    palletes[193][2] = 49;
    palletes[193][3] = 0;
    palletes[194][0] = -1;
    palletes[194][1] = 49;
    palletes[194][2] = 57;
    palletes[194][3] = 16;
    palletes[195][0] = -1;
    palletes[195][1] = 49;
    palletes[195][2] = 57;
    palletes[195][3] = 24;
    palletes[196][0] = -1;
    palletes[196][1] = 66;
    palletes[196][2] = 74;
    palletes[196][3] = 0;
    palletes[197][0] = -1;
    palletes[197][1] = 82;
    palletes[197][2] = 99;
    palletes[197][3] = 24;
    palletes[198][0] = -1;
    palletes[198][1] = 90;
    palletes[198][2] = 115;
    palletes[198][3] = 41;
    palletes[199][0] = -1;
    palletes[199][1] = 49;
    palletes[199][2] = 74;
    palletes[199][3] = 24;
    palletes[200][0] = -1;
    palletes[200][1] = 24;
    palletes[200][2] = 33;
    palletes[200][3] = 0;
    palletes[201][0] = -1;
    palletes[201][1] = 24;
    palletes[201][2] = 49;
    palletes[201][3] = 0;
    palletes[202][0] = -1;
    palletes[202][1] = 24;
    palletes[202][2] = 57;
    palletes[202][3] = 16;
    palletes[203][0] = -1;
    palletes[203][1] = 99;
    palletes[203][2] = -124;
    palletes[203][3] = 74;
    palletes[204][0] = -1;
    palletes[204][1] = 107;
    palletes[204][2] = -67;
    palletes[204][3] = 74;
    palletes[205][0] = -1;
    palletes[205][1] = 99;
    palletes[205][2] = -75;
    palletes[205][3] = 74;
    palletes[206][0] = -1;
    palletes[206][1] = 99;
    palletes[206][2] = -67;
    palletes[206][3] = 74;
    palletes[207][0] = -1;
    palletes[207][1] = 90;
    palletes[207][2] = -100;
    palletes[207][3] = 74;
    palletes[208][0] = -1;
    palletes[208][1] = 74;
    palletes[208][2] = -116;
    palletes[208][3] = 57;
    palletes[209][0] = -1;
    palletes[209][1] = 99;
    palletes[209][2] = -58;
    palletes[209][3] = 74;
    palletes[210][0] = -1;
    palletes[210][1] = 99;
    palletes[210][2] = -42;
    palletes[210][3] = 74;
    palletes[211][0] = -1;
    palletes[211][1] = 82;
    palletes[211][2] = -124;
    palletes[211][3] = 74;
    palletes[212][0] = -1;
    palletes[212][1] = 49;
    palletes[212][2] = 115;
    palletes[212][3] = 41;
    palletes[213][0] = -1;
    palletes[213][1] = 99;
    palletes[213][2] = -58;
    palletes[213][3] = 90;
    palletes[214][0] = -1;
    palletes[214][1] = 82;
    palletes[214][2] = -67;
    palletes[214][3] = 74;
    palletes[215][0] = -1;
    palletes[215][1] = 16;
    palletes[215][2] = -1;
    palletes[215][3] = 0;
    palletes[216][0] = -1;
    palletes[216][1] = 24;
    palletes[216][2] = 41;
    palletes[216][3] = 24;
    palletes[217][0] = -1;
    palletes[217][1] = 74;
    palletes[217][2] = -120;
    palletes[217][3] = 74;
    palletes[218][0] = -1;
    palletes[218][1] = 74;
    palletes[218][2] = -25;
    palletes[218][3] = 74;
    palletes[219][0] = -1;
    palletes[219][1] = 0;
    palletes[219][2] = 90;
    palletes[219][3] = 0;
    palletes[220][0] = -1;
    palletes[220][1] = 0;
    palletes[220][2] = -120;
    palletes[220][3] = 0;
    palletes[221][0] = -1;
    palletes[221][1] = 0;
    palletes[221][2] = -108;
    palletes[221][3] = 0;
    palletes[222][0] = -1;
    palletes[222][1] = 0;
    palletes[222][2] = -34;
    palletes[222][3] = 0;
    palletes[223][0] = -1;
    palletes[223][1] = 0;
    palletes[223][2] = -18;
    palletes[223][3] = 0;
    palletes[224][0] = -1;
    palletes[224][1] = 0;
    palletes[224][2] = -5;
    palletes[224][3] = 0;
    palletes[225][0] = -1;
    palletes[225][1] = 74;
    palletes[225][2] = 90;
    palletes[225][3] = -108;
    palletes[226][0] = -1;
    palletes[226][1] = 99;
    palletes[226][2] = 115;
    palletes[226][3] = -75;
    palletes[227][0] = -1;
    palletes[227][1] = 123;
    palletes[227][2] = -116;
    palletes[227][3] = -42;
    palletes[228][0] = -1;
    palletes[228][1] = 107;
    palletes[228][2] = 123;
    palletes[228][3] = -42;
    palletes[229][0] = -1;
    palletes[229][1] = 119;
    palletes[229][2] = -120;
    palletes[229][3] = -1;
    palletes[230][0] = -1;
    palletes[230][1] = -58;
    palletes[230][2] = -58;
    palletes[230][3] = -50;
    palletes[231][0] = -1;
    palletes[231][1] = -108;
    palletes[231][2] = -108;
    palletes[231][3] = -100;
    palletes[232][0] = -1;
    palletes[232][1] = -100;
    palletes[232][2] = -108;
    palletes[232][3] = -58;
    palletes[233][0] = -1;
    palletes[233][1] = 49;
    palletes[233][2] = 49;
    palletes[233][3] = 57;
    palletes[234][0] = -1;
    palletes[234][1] = 41;
    palletes[234][2] = 24;
    palletes[234][3] = -124;
    palletes[235][0] = -1;
    palletes[235][1] = 24;
    palletes[235][2] = 0;
    palletes[235][3] = -124;
    palletes[236][0] = -1;
    palletes[236][1] = 74;
    palletes[236][2] = 66;
    palletes[236][3] = 82;
    palletes[237][0] = -1;
    palletes[237][1] = 82;
    palletes[237][2] = 66;
    palletes[237][3] = 123;
    palletes[238][0] = -1;
    palletes[238][1] = 99;
    palletes[238][2] = 90;
    palletes[238][3] = 115;
    palletes[239][0] = -1;
    palletes[239][1] = -50;
    palletes[239][2] = -75;
    palletes[239][3] = -9;
    palletes[240][0] = -1;
    palletes[240][1] = -116;
    palletes[240][2] = 123;
    palletes[240][3] = -100;
    palletes[241][0] = -1;
    palletes[241][1] = 119;
    palletes[241][2] = 34;
    palletes[241][3] = -52;
    palletes[242][0] = -1;
    palletes[242][1] = -35;
    palletes[242][2] = -86;
    palletes[242][3] = -1;
    palletes[243][0] = -1;
    palletes[243][1] = -16;
    palletes[243][2] = -76;
    palletes[243][3] = 42;
    palletes[244][0] = -1;
    palletes[244][1] = -33;
    palletes[244][2] = 0;
    palletes[244][3] = -97;
    palletes[245][0] = -1;
    palletes[245][1] = -29;
    palletes[245][2] = 23;
    palletes[245][3] = -77;
    palletes[246][0] = -1;
    palletes[246][1] = -1;
    palletes[246][2] = -5;
    palletes[246][3] = -16;
    palletes[247][0] = -1;
    palletes[247][1] = -96;
    palletes[247][2] = -96;
    palletes[247][3] = -92;
    palletes[248][0] = -1;
    palletes[248][1] = -128;
    palletes[248][2] = -128;
    palletes[248][3] = -128;
    palletes[249][0] = -1;
    palletes[249][1] = -1;
    palletes[249][2] = 0;
    palletes[249][3] = 0;
    palletes[250][0] = -1;
    palletes[250][1] = 0;
    palletes[250][2] = -1;
    palletes[250][3] = 0;
    palletes[251][0] = -1;
    palletes[251][1] = -1;
    palletes[251][2] = -1;
    palletes[251][3] = 0;
    palletes[252][0] = -1;
    palletes[252][1] = 0;
    palletes[252][2] = 0;
    palletes[252][3] = -1;
    palletes[253][0] = -1;
    palletes[253][1] = -1;
    palletes[253][2] = 0;
    palletes[253][3] = -1;
    palletes[254][0] = -1;
    palletes[254][1] = 0;
    palletes[254][2] = -1;
    palletes[254][3] = -1;
    palletes[255][0] = -1;
    palletes[255][1] = -1;
    palletes[255][2] = -1;
    palletes[255][3] = -1;

#ifdef WIN32
    TCHAR szExePath[MAX_PATH + 1] = { 0 };
    KPIGetExePath(szExePath, MAX_PATH); //程序运行的目录
    const char log_directory[] = "client_log";
    const size_t log_threshold = 512 * 1024;

    TCHAR szLogDir[MAX_PATH + 1] = { 0 };
    _tcscpy(szLogDir, szExePath);
    _tcscat(szLogDir, log_directory);
    //_tcscat(szLogDir, "\\");
    //_tcscat(szLogDir, nParmName);

    ::CreateDirectory(szLogDir, NULL);

    if (g_LogFile.Initialize(szLogDir, log_threshold))
        g_LogFile.sLogProgram(TRUE, "client");

#endif

    bool isHave = false;
    std::string m_WritablePath = FileUtils::getInstance()->getWritablePath();
    //m_WritablePath +="music/Music001.mp3";
    int n = GetRandomNumber(1, 3);
    switch (n) {
        case 1: {
            m_WritablePath += "music/music001.mp3";
            isHave = true;
        }
            break;
        case 2: {
            isHave = true;
            m_WritablePath += "music/music002.mp3";
        }
            break;
        case 3: {
            isHave = true;
            m_WritablePath += "music/music003.mp3";
        }
            break;
        default:
            break;
    }

    if (isHave && __pSound)
        __pSound->playBackgroundMusic(m_WritablePath.c_str(), false);//播放音乐
    //	SoundManager::GetInstance()->MyPlaySound("/music/music003.mp3");
    //AudioEngine::play2d(m_WritablePath.c_str(), false);
    //experimental::AudioPlayer::play2d();
    // AudioEngine::preload();

    m_sprCount = 0;
    nTimeCount = 0;
    m_nWidth = 0;
    m_nHeight = 0;
    pMenu = NULL;
    m_AccPadIsOpen = false;

    m_bIsPlayerInGame = false;
    mainlayer = NULL;
    Animate *animate = NULL;
    setTouchEnabled(true);
    this->scheduleUpdate();
    this->setTouchMode(Touch::DispatchMode::ONE_BY_ONE); //禁止多点触摸

    char nSprName[128] = {0};
    int nFrams = 0;
    MenuItemImage *pCancelItem = NULL;
    MenuItemImage *pLoginItem = NULL;
    MenuItemImage *pGameConfigItem = NULL;
    MenuItemImage *pOpenRepItem = NULL;
    if (!nIsGaldInit) {
        if ((g_pCoreShell = CoreGetShell())) {
            g_pCoreShell->SetRepresentAreaSize(visibleSize.width, visibleSize.height);
            g_pCoreShell->SetCallDataChangedNofify(&g_ClientCallback);
        }
        nIsGaldInit = true; //是否已经初始化过了．．．．
    }
//	else
//		timerStart.Passed(1);

#ifndef WIN32
    /*dataChecksum nappInfo;
    char nstrps[64] = { 0 }, destStr[128];
    ZeroMemory(destStr, sizeof(destStr));
    ZeroMemory(nstrps, sizeof(nstrps));
    nappInfo.SimplyDecrypt(nstrps, APP_STRINFO_1);
    strcat(destStr, nstrps);
    ZeroMemory(nstrps, sizeof(nstrps));
    nappInfo.SimplyDecrypt(nstrps, APP_STRINFO_2);
    strcat(destStr, nstrps);
    if (g_StrCmp(m_MobileKey.c_str(), destStr))
        nisgetinfo = true;
    else
        nisgetinfo = false;*/
    nisgetinfo = true;
#else
    nisgetinfo = true;
#endif

    t_sprintf(nSprName, "%s","\\spr\\ui3\\登入界面\\登入开始游戏按钮\\登陆界面_2_开始游戏.spr"); //"\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
    g_StrLower(nSprName);

    mainlayer = Layer::create();
    Texture2D *Login = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams,
                                                   TYPE_CONVER_UTF2GBK);
    if (Login) {
        char nSprFilePath[64] = {0};
        unsigned long nFielpahtdwid = g_FileName2Id(nSprName);//这个市用来标记缓存的 不需要转换编码
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        Texture2D *pNormalTexture = Director::getInstance()->getTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
        Texture2D *pSelectedTexture = Director::getInstance()->getTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
        Texture2D *pDisabledTexture = Director::getInstance()->getTextureCache()->isFileExist(
                nSprFilePath);
        pLoginItem = MenuItemImage::createWithTexture(
                pNormalTexture,
                pDisabledTexture,
                pSelectedTexture, this, menu_selector(Klogin_f::mianLoginCallback));
        pLoginItem->setPosition(Vec2(visibleSize.width / 2 + origin.x,
                                     visibleSize.height / 2 + origin.y + 280));//一个按钮
        //pLoginItem->setOrderOfArrival(1);
    }
    //系统选项
    nFrams = 0;
    t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\登入界面\\登入开始游戏按钮\\登陆界面_2_系统选项.spr");
    g_StrLower(nSprName);
    Texture2D *GameConfig = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams,
                                                        TYPE_CONVER_UTF2GBK);
    if (GameConfig) {
        char nSprFilePath[64] = {0};
        unsigned long nFielpahtdwid = g_FileName2Id(nSprName);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        Texture2D *pNormalTexture = Director::getInstance()->getTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
        Texture2D *pSelectedTexture = Director::getInstance()->getTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
        Texture2D *pDisabledTexture = Director::getInstance()->getTextureCache()->isFileExist(
                nSprFilePath);
        pGameConfigItem = MenuItemImage::createWithTexture(
                pNormalTexture,
                pDisabledTexture,
                pSelectedTexture, this, menu_selector(Klogin_f::mianCancelCallback));
        pGameConfigItem->setPosition(Vec2(visibleSize.width / 2 + origin.x,
                                          visibleSize.height / 2 + origin.y + 230));//一个按钮
        //pGameConfigItem->setOrderOfArrival(1);
    }
    //注册帐号
    nFrams = 0;
    t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\startbtn\\log_2_rep.spr");
    g_StrLower(nSprName);
    Texture2D *Rep = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
    if (Rep) {
        char nSprFilePath[64] = {0};
        unsigned long nFielpahtdwid = g_FileName2Id(nSprName);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        Texture2D *pNormalTexture = Director::getInstance()->getTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
        Texture2D *pSelectedTexture = Director::getInstance()->getTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
        Texture2D *pDisabledTexture = Director::getInstance()->getTextureCache()->isFileExist(
                nSprFilePath);
        pOpenRepItem = MenuItemImage::createWithTexture(
                pNormalTexture,
                pDisabledTexture,
                pSelectedTexture, this, menu_selector(Klogin_f::accRegCallback));
        pOpenRepItem->setPosition(Vec2(visibleSize.width / 2 + origin.x,
                                       visibleSize.height / 2 + origin.y + 120));//一个按钮
        //pOpenRepItem->setOrderOfArrival(1);
    }
    //退出游戏
    nFrams = 0;
    t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\登入界面\\登入开始游戏按钮\\登陆界面_2_退出游戏.spr");
    g_StrLower(nSprName);
    Texture2D *Cancel = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams,
                                                    TYPE_CONVER_UTF2GBK);
    if (Cancel) {
        char nSprFilePath[64] = {0};
        unsigned long nFielpahtdwid = g_FileName2Id(nSprName);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        Texture2D *pNormalTexture = Director::getInstance()->getTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
        Texture2D *pSelectedTexture = Director::getInstance()->getTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
        Texture2D *pDisabledTexture = Director::getInstance()->getTextureCache()->isFileExist(
                nSprFilePath);
        pCancelItem = MenuItemImage::createWithTexture(
                pNormalTexture,
                pDisabledTexture,
                pSelectedTexture, this, menu_selector(Klogin_f::mExit));
        pCancelItem->setPosition(Vec2(visibleSize.width / 2 + origin.x,
                                      visibleSize.height / 2 + origin.y + 400));//一个按钮
        //pCancelItem->setOrderOfArrival(1);
    }


    if (Login && Cancel) {
        pMenu = Menu::create(pLoginItem, pGameConfigItem, pOpenRepItem, pCancelItem, NULL);

        t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\登入界面\\登入开始游戏按钮\\登陆界面_2_边框.spr");  // \\spr\\Ui3\\loginui\\startbtn\\log_2_b.spr
        g_StrLower(nSprName);
        Texture2D *bgSpr = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams,
                                                       TYPE_CONVER_UTF2GBK);
        Sprite *lonbgspr;
        Sprite *setbgspr;
        Sprite *repbgspr;
        Sprite *Canbgspr;
        if (bgSpr) {
            lonbgspr = Sprite::createWithTexture(bgSpr);
            lonbgspr->setPosition(Vec2(visibleSize.width / 2 + origin.x,
                                       visibleSize.height / 2 + origin.y - 164));
            lonbgspr->_setLocalZOrder(0);
            mainlayer->addChild(lonbgspr, 0);

            setbgspr = Sprite::createWithTexture(bgSpr);
            setbgspr->setPosition(Vec2(visibleSize.width / 2 + origin.x,
                                       visibleSize.height / 2 + origin.y - 122));
            setbgspr->_setLocalZOrder(0);
            mainlayer->addChild(setbgspr, 0);
            repbgspr = Sprite::createWithTexture(bgSpr);
            repbgspr->setPosition(
                    ccp(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y - 80));
            repbgspr->_setLocalZOrder(0);
            mainlayer->addChild(repbgspr, 0);
            Canbgspr = Sprite::createWithTexture(bgSpr);
            Canbgspr->setPosition(
                    ccp(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y - 38));
            Canbgspr->_setLocalZOrder(0);
            mainlayer->addChild(Canbgspr, 0);
        }
        pMenu->alignItemsVertically();     //设置为竖排排列
        //pMenu->alignItemsHorizontally();//默认间隔是kDefaultPadding=5??
        //pMenu->alignItemsHorizontallyWithPadding(20);//指定间隔??
        //pMenu->alignItemsVertically();//默认间隔也是kDefaultPadding=5?
        //pMenu->alignItemsInRows(3,2,1,NULL);  ?
        pMenu->alignItemsVerticallyWithPadding(20);//指定间隔
        pMenu->setPosition(Vec2(visibleSize.width / 2 + origin.x,
                                visibleSize.height / 2 + origin.y - 100));//CCPointMake(0,0)
        m_sprCount++;
        //this->addChild(pMenu,2,m_sprCount);
        mainlayer->addChild(pMenu, 0);
        this->addChild(mainlayer, 2, m_sprCount);
    }
    Sprite *bgSprite = NULL;
    KIniFile loginInfo;
    char picPaht[256];
    int ImgType = 0;//0 为spr 1 为jpg
    ZeroMemory(picPaht, sizeof(picPaht));
    if (loginInfo.Load("\\ui\\ui3_800\\uinewlogin\\登陆过程背景窗口.ini")) {
        loginInfo.GetString("Login", "Image", "", picPaht, sizeof(picPaht));
        loginInfo.GetInteger("Login", "ImgType", 0, &ImgType);
        if (picPaht[0]) {
            g_StrLower(picPaht);
            Texture2D *bgSpr = NULL;
            switch (ImgType) {
                case 0:
                    bgSpr = _getinidata.findinidata_new(picPaht, 0, &m_nWidth, &m_nHeight, &nFrams,
                                                        TYPE_CONVER_ALL);
                    break;
                case 1:
                    bgSpr = _getinidata.getpicPath(picPaht, TYPE_CONVER_ALL);
                    break;
                default:
                    break;
            }

            if (bgSpr)
                bgSprite = Sprite::createWithTexture(bgSpr);//登陆背景
            else
                bgSprite = Sprite::create("longin_bg.png");//登陆背景
        } else
            bgSprite = Sprite::create("longin_bg.png");//登陆背景

        //LOGO
        Sprite *logoSprite = NULL;
        ZeroMemory(picPaht, sizeof(picPaht));
        loginInfo.GetString("Login_Butterfly_2", "Image", "", picPaht, sizeof(picPaht));
        loginInfo.GetInteger("Login_Butterfly_2", "ImgType", 0, &ImgType);

        if (picPaht[0]) {
            g_StrLower(picPaht);
            Texture2D *bgSpr = NULL;
            switch (ImgType) {
                case 0:
                    bgSpr = _getinidata.findinidata_new(picPaht, 0, &m_nWidth, &m_nHeight, &nFrams,
                                                        TYPE_CONVER_ALL);
                    break;
                case 1:
                    bgSpr = _getinidata.getpicPath(picPaht, TYPE_CONVER_ALL);
                    break;
                default:
                    break;
            }

            if (bgSpr)
                logoSprite = Sprite::createWithTexture(bgSpr);

            if (logoSprite) {
                logoSprite = Sprite::createWithTexture(bgSpr);
                logoSprite->setAnchorPoint(Vec2(0, 0));
                logoSprite->setScale(0.8);
                logoSprite->setPosition(Vec2(origin.x + logoSprite->getContentSize().width,
                                             origin.y + visibleSize.height -
                                             logoSprite->getContentSize().height));
                this->addChild(logoSprite, 2, m_sprCount);
            }
        }
        loginInfo.Clear();
    } else
        bgSprite = Sprite::create("longin_bg.png");//登陆背景

    bgSprite->setPosition(
            Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y));
    float winw = visibleSize.width;   //获取屏幕宽度
    float winh = visibleSize.height;  //获取屏幕高度
    float spx = bgSprite->getTextureRect().getMaxX();
    float spy = bgSprite->getTextureRect().getMaxY();
    bgSprite->setScaleX(winw / spx); //设置精灵宽度缩放比例
    bgSprite->setScaleY(winh / spy);
    m_sprCount++;
    this->addChild(bgSprite, 0, m_sprCount);


    SPRFRAMSINFO nSprInfo;
    ZeroMemory(&nSprInfo, sizeof(nSprInfo));
    t_sprintf(nSprName, "%s", "\\游戏资源\\logo.spr");
    //g_StrLower(nSprName);
    nSprInfo.nIsClear = true;  //需要
    nSprInfo.nModel = true;  //
    Texture2D *bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams,
                                                   &nSprInfo, TYPE_CONVER_UTF2GBK);
    if (bgCur) {
        Sprite *ySprite = Sprite::createWithTexture(bgCur);
        ySprite->setScale(0.2);
        ySprite->setOpacity(200);
        ySprite->setPosition(
                Vec2(origin.x + visibleSize.width - ySprite->getContentSize().width / 6 - 10,
                     ySprite->getContentSize().height / 6 + origin.y + 5));
        m_sprCount++;
        this->addChild(ySprite, 2, m_sprCount);
    }

    t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\登入界面\\界面小动画\\叶子飘过.spr");
    //t_sprintf(nSprName, "%s", "\\游戏资源\\地图动画\\熔岩\\10160.spr");
    g_StrLower(nSprName);
    bgCur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams,
                                        TYPE_CONVER_UTF2GBK);
    if (bgCur) {
        Sprite *ySprite = Sprite::createWithTexture(bgCur);
        ySprite->setPosition(
                Vec2(visibleSize.width / 2 + origin.x - 100, visibleSize.height / 2 + origin.y));
        m_sprCount++;
        this->addChild(ySprite, 2, m_sprCount);
        char nySprFilePath[64] = {0};
        Animation *animation = Animation::create();//创建一个动画
        unsigned long nFielpahtdwid = g_FileName2Id(nSprName);
        for (int i = 0; i < nFrams; i++) {
            t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, i);
            animation->addSpriteFrameWithSprName(nySprFilePath);//往这个动画增加纹理帧
        }
        //设置动画帧的时间间隔
        animation->setDelayPerUnit(0.10f);
        //设置播放循环 一直播放 为-1
        animation->setLoops(-1);
        //设置动画结束后恢复到第一帧 setRestoreOriginalFrame
        animation->setRestoreOriginalFrame(TRUE);
        // 创建一个永远循环的动画
        animate = Animate::create(animation);
        //CCRepeatForever* forever = CCRepeatForever::create(animate);
        if (ySprite)
            ySprite->runAction(Sequence::create(animate, CallFunc::create(this, callfunc_selector(
                    Klogin_f::finish)), NULL));
    }

    //mBatchLable = BatchLable::GetInstance()->InitializeWithTTF(_language_FontPath, __FontSize);
    //this->addChild(mBatchLable);
    //mBatchLable->setAnchorPoint(Vec2(0,0));//-0.5,0
    //mBatchLable->setPosition(origin.x+visibleSize.width/2, origin.y + visibleSize.height / 2);

    /*Label *A = Label::createWithTTF(G2U("aa测试测试测试测试1"), _language_FontPath, __FontSize);
    A->setPosition(visibleSize.width / 2, visibleSize.height / 2+100);
    this->addChild(A);
    Label *B = Label::createWithTTF(G2U("bb好好好好好好2"), _language_FontPath, __FontSize);
    B->setPosition(visibleSize.width / 2, visibleSize.height / 2+20);
    this->addChild(B);
    Label *C = Label::createWithTTF(G2U("cc坏坏坏坏3"), _language_FontPath, __FontSize);
    C->setPosition(visibleSize.width / 2, visibleSize.height / 2+40);
    this->addChild(C);
    Label *D = Label::createWithTTF(G2U("dd剑侠剑侠剑侠剑侠剑侠4"), _language_FontPath, __FontSize);
    D->setPosition(visibleSize.width / 2, visibleSize.height / 2+60);
    this->addChild(D);
    Label *E = Label::createWithTTF(G2U("ee世界世界世界世界世界世界5"), _language_FontPath, __FontSize);
    E->setPosition(visibleSize.width / 2, visibleSize.height / 2+80);
    this->addChild(E);*/

    //lifeBatchNode = SpriteBatchNode::create("test.png"/*, 300*/);
    //this->addChild(lifeBatchNode);
    //文本框
    //auto textField = TextField::create("11111111", _language_FontPath, 30);
    //textField->addTouchEventListener([&](Ref* sender, Widget::TouchEventType type) {
    //	std::cout << "editing a TextField" << std::endl;
    //});
    //// make this TextField password enabled
    ////textField->setPasswordEnabled(true);
    //textField->setPosition(Vec2(visibleSize.width/2, visibleSize.height/2+50));
    //this->addChild(textField);

    return true;
}


void Klogin_f::closeShowSpritePad(CCNode *_node) {

}

void Klogin_f::accRegCallback(CCObject *pSender) {//开始创建注册窗口
    if (m_AccPadIsOpen)
        return;

    char szTemp[128] = {0}; //add by tuanln dang ky tai khoan
    t_sprintf(szTemp,CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_URL_DANGKY"));
    CCApplication::sharedApplication()->openURL(szTemp);

    /*CCLayer * sAccLayer = KuiAccreg::create(this,callfuncN_selector(Klogin_f::closeAccCallback));
    m_AccPadIsOpen = true;
    this->addChild(sAccLayer,ORDER_UI_DIALOD);
    if (m_AccPadIsOpen && mainlayer)
    {
        mainlayer->setVisible(false);
    }*/
}

void Klogin_f::closeAccCallback(CCNode *pNode) {
    m_AccPadIsOpen = false;

    if (mainlayer && !mainlayer->isVisible())
        mainlayer->setVisible(true);
}

//系统选项按钮回调
void Klogin_f::mianCancelCallback(CCObject *pSender) {

    CCLayer *LayerNode = KuiOptions::create("", this,callfuncN_selector(Klogin_f::closeOptionCallback));
    this->addChild(LayerNode, ORDER_UI_DIALOD);
    pMenu->setVisible(false);
    mainlayer->setVisible(false);
    setTouchEnabled(false);
}

void Klogin_f::closeOptionCallback(CCNode *pNode) {
    setTouchEnabled(true);
    if(pMenu)   //fix by tuanln button close option bi out game
        pMenu->setVisible(true);
    if(mainlayer && !mainlayer->isVisible())
        mainlayer->setVisible(true);
}

void Klogin_f::mianLoginCallback(CCObject *pSender) {
    //开始检测是否配套客户端
	
    char str[128] = {0};
    KIniFile _mver;
    if (_mver.Load("\\settings\\ver\\xfsverjx.ini")) {
        int nCurVer = 0;
        _mver.GetInteger("CilentVer", "mobilever", 0, &nCurVer);
        if (curMobileVer == nCurVer) 
		{
            _mver.Clear();
            Director::getInstance()->replaceScene(KuiSelserver::scene());
        }
		else 
		{
            char nTempChar[128];
            ZeroMemory(nTempChar, sizeof(nTempChar));
            //_mver.GetString("CilentVer","mobileinfo",UTEXT("请下载最新app版本",1).c_str(),nTempChar,sizeof(nTempChar));
            _mver.GetString("CilentVer", "mobileinfo",translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str(),nTempChar, sizeof(nTempChar));
            t_sprintf(nTempChar, "%s", translate(nTempChar).c_str());
            //ccMessageBox_new(UTEXT(nTempChar,1).c_str(),UTEXT("提示:",1).c_str());
            this->addChild(KuiWarnInfo::ccMessageBox_new(nTempChar, "提示"), ORDER_UI_DIALOD,OBJ_NODE_WARNING);
            _mver.Clear();
        }
    }
	else
        //ccMessageBox_new(UTEXT("请下载最新app版本",1).c_str(),UTEXT("提示:",1).c_str());
        t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
    this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
    // this->addChild(KuiWarnInfo::ccMessageBox_new("请下载最新app版本","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
}


void Klogin_f::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags) {

}

//
bool Klogin_f::isFileExist(const char *pFileName) {
    if (!pFileName) return false;
    //strFilePathName is :/data/data/ + package name
    std::string filePath = FileUtils::getInstance()->getWritablePath();//getWriteablePath();

    filePath += pFileName;

    FILE *fp = fopen(filePath.c_str(), "r");
    if (fp) {
        fclose(fp);
        fp = NULL;
        return true;
    }
    return false;
}

void Klogin_f::copyData(const char *pFileName) {
    std::string strPath = FileUtils::getInstance()->fullPathForFilename(pFileName);
    ssize_t len = 0;
    unsigned char *data = NULL;
    data = FileUtils::getInstance()->getFileData(strPath.c_str(), "rb+", &len);
    std::string destPath = FileUtils::getInstance()->getWritablePath();//getWriteablePath();
    destPath += pFileName;
    FILE *fp = fopen(destPath.c_str(), "wb+");
    fwrite(data, sizeof(unsigned char), len, fp);
    fclose(fp);
    fp = NULL;
    delete[] data;
    data = NULL;
}


void Klogin_f::finish() {
    //if (!nisgetinfo)
    //   mExit(NULL);
}

/*
void Klogin_f::onEnter()
{

}

void Klogin_f::onExit()
{

}
//进入后 有 过渡完成
void Klogin_f::onEnterTransitionDidFinish()
{

}*/

bool Klogin_f::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent) {

    // 创建2千个精灵
    //for (int i = 0; i < 2000; i++)
    //{
    //	CCSprite* sprite = CCSprite::createWithTexture(lifeBatchNode->getTexture());
    //	lifeBatchNode->addChild(sprite);
    //	sprite->setPosition(ccp(CCRANDOM_0_1() * visibleSize.width, CCRANDOM_0_1() * visibleSize.height));

    //	sprite->setScaleX(CCRANDOM_0_1());

    //	//if (CCRANDOM_0_1())
    //	//	sprite->setColor(ccColor3B::RED);
    //	//else
    //	sprite->setColor(ccColor3B::GREEN);
    //}

    return true;
}

void Klogin_f::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent) {

}

void Klogin_f::onTouchCancelled(CCTouch *pTouch, CCEvent *pEvent) {

}

void Klogin_f::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent) {//convertTouchToNodeSpace
    /*CCPoint touchLocation = convertTouchToNodeSpace(pTouch);
    if(CCRect::CCRectContainsPoint(getRect(pSprite), touchLocation))
     {
        printf("我被点中了!\n");
     }*/
}

void Klogin_f::mExit(CCObject *pSender) {
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WINRT) || (CC_TARGET_PLATFORM == CC_PLATFORM_WP8)
    ccMessageBox_new("You pressed the close button. Windows Store Apps do not implement a close button.","Alert");
#else
    CCDirector::sharedDirector()->end();
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
    exit(0);
#endif
#endif

}

//循环更新虚函数 默认自动调用
void Klogin_f::update(float delta) {
    /*BatchLable::GetInstance()->ClearAllSubLable();
    BatchLable::GetInstance()->DrawSubLable(0, 0, 0xff0000ff, 0, G2U("aa测试测试测试测试1"));
    BatchLable::GetInstance()->DrawSubLable(0, 20, 0xffffffff, 0, G2U("bb好好好好好好2"));
    BatchLable::GetInstance()->DrawSubLable(0, 40, 0x00000000, 0, G2U("cc坏坏坏坏3"));
    BatchLable::GetInstance()->DrawSubLable(0, 60, 0xffffffff, 0, G2U("dd剑侠剑侠剑侠剑侠剑侠4"));
    BatchLable::GetInstance()->DrawSubLable(0, 80, 0xffffffff, 0, G2U("ee世界世界世界世界世界世界5"));
    BatchLable::GetInstance()->DrawSubLable(0, 100, 0xffffffff, 0, G2U("ff天王天王天王天王6"));
    BatchLable::GetInstance()->DrawSubLable(0, 120, 0xffffffff, 0, G2U("gg高浮雕广泛豆腐干广泛大概7"));
    BatchLable::GetInstance()->DrawSubLable(0, 140, 0xffffffff, 0, "111111 111111");*/
}

//BatchLable* BatchLable::GetInstance()
//{
//	static BatchLable* instance = NULL;
//	if (NULL == instance) {
//		if (instance = new (std::nothrow) BatchLable()) instance->retain();
//	}
//	return instance;
//}
//
//BatchLable* BatchLable::InitializeWithTTF(std::string font, int fontsize)
//{
//	TTFConfig ttfConfig;
//	ttfConfig.fontFilePath = font;// "fonts/msyh.ttf"
//	ttfConfig.fontSize = fontsize;
//	ttfConfig.distanceFieldEnabled = true;
//	ttfConfig.outlineSize = 0;
//	ttfConfig.glyphs = GlyphCollection::DYNAMIC;
//	ttfConfig.customGlyphs = nullptr;
//
//	if (!this->initWithTTF(ttfConfig,G2U("剑侠归来剑侠归来剑侠归来剑侠归来").c_str(), TextHAlignment::CENTER, 0)) return NULL;
//	this->setAlignment(TextHAlignment::CENTER, TextVAlignment::CENTER);
//	this->setTextColor(Color4B(255, 255, 255, 255));
//	this->enableOutline(Color4B::BLACK,1);
//	this->autorelease();
//	return this;
//}
//
//void BatchLable::ClearAllSubLable()
//{
//	for (auto&& batchNode : _batchNodes)
//	{
//		batchNode->getTextureAtlas()->removeAllQuads();
//	}
//}
//
//void BatchLable::DrawSubLable(int x, int y, int fcolor, int bcolor, const std::string& str, int WDiv2, int HDiv2)
//{
//	std::u32string utf32String;
//	if (StringUtils::UTF8ToUTF32(str, utf32String))
//	{
//		_utf32Text = utf32String;
//		_lengthOfString = static_cast<int>(_utf32Text.length());
//		_fontAtlas->prepareLetterDefinitions(_utf32Text);
//		auto& textures = _fontAtlas->getTextures();
//		if (textures.size() > _batchNodes.size())
//		{
//			for (auto index = _batchNodes.size(); index < textures.size(); ++index)
//			{
//				auto batchNode = SpriteBatchNode::createWithTexture(textures.at(index));
//				if (batchNode)
//				{
//					_isOpacityModifyRGB = batchNode->getTexture()->hasPremultipliedAlpha();
//					_blendFunc = batchNode->getBlendFunc();
//					batchNode->setAnchorPoint(Vec2::ANCHOR_TOP_LEFT);
//					batchNode->setPosition(Vec2::ZERO);
//					_batchNodes.pushBack(batchNode);
//				}
//			}
//		}
//		//multilineTextWrapByWord();
//		multilineTextWrapByChar();
//		updateQuadsTest(x, y, fcolor, bcolor);
//		_utf32Text.clear();
//		_contentDirty = false;
//	}
//}
//
//bool BatchLable::updateQuads()
//{
//	return true;
//}
//
//bool BatchLable::updateQuadsTest(int x, int y, int fcolor, int bcolor)
//{
//	bool ret = true;
//
//	_reusedLetter->setAtlasIndex(-1);
//
//	if (fcolor >= 0 && fcolor <= 255)
//		_reusedLetter->setColor(Color3B(palletes[fcolor][1], palletes[fcolor][2], palletes[fcolor][3]));
//	else
//		_reusedLetter->setColor(Color3B((fcolor >> 24) & 0xff, (fcolor >> 16) & 0xff, (fcolor >> 8) & 0xff));
//
//
//	FontLetterDefinition letterDef;
//	_fontAtlas->getLetterDefinitionForChar(_lettersInfo[_lengthOfString - 1].utf32Char, letterDef);
//
//	int offsetX = _lengthOfString > 0 ? ((_lettersInfo[_lengthOfString - 1].positionX - _lettersInfo[0].positionX + letterDef.width) * 0.5) : 0;
//
//	for (int ctr = 0; ctr < _lengthOfString; ++ctr)
//	{
//		if (_lettersInfo[ctr].valid)
//		{
//			_fontAtlas->getLetterDefinitionForChar(_lettersInfo[ctr].utf32Char, letterDef);
//			//auto& letterDef = _fontAtlas->_letterDefinitions[_lettersInfo[ctr].utf32Char];
//			_reusedRect.size.height = letterDef.height;
//			_reusedRect.size.width = letterDef.width;
//			_reusedRect.origin.x = letterDef.U;
//			_reusedRect.origin.y = letterDef.V;
//
//			auto py = _lettersInfo[ctr].positionY + _letterOffsetY;
//
//			//auto lineIndex = _lettersInfo[ctr].lineIndex;
//			//auto px = _lettersInfo[ctr].positionX + letterDef.width / 2 * _bmfontScale;
//			int lineIndex = _lettersInfo[ctr].lineIndex;
//			auto px = _lettersInfo[ctr].positionX + letterDef.width / 2 * _bmfontScale/* + _linesOffsetX[lineIndex]*/;
//			//sprintf(strinfo, "posMaxX:%.2f,pos0X:%.2f,offsetX:%d  strlen:%d", _lettersInfo[ctr].positionX, _lettersInfo[0].positionX, offsetX, ctr);
//			//MessageBox(strinfo, "2222222");
//			//if (_reusedRect.size.height > 0.f && _reusedRect.size.width > 0.f)
//			{
//				_reusedLetter->setTextureRect(_reusedRect, false, _reusedRect.size);
//				float letterPositionX = _lettersInfo[ctr].positionX;
//				_reusedLetter->setPosition(letterPositionX + x - offsetX, py + y /*+ 7*/);
//
//				auto index = static_cast<int>(_batchNodes.at(letterDef.textureID)->getTextureAtlas()->getTotalQuads());
//				_lettersInfo[ctr].atlasIndex = index;
//
//				this->updateLetterSpriteScale(_reusedLetter);
//
//				_batchNodes.at(letterDef.textureID)->insertQuadFromSprite(_reusedLetter, index);
//
//				/*_reusedLetter->setTextureRect(_reusedRect, false, _reusedRect.size);
//				float letterPositionX = _lettersInfo[ctr].positionX + _linesOffsetX[_lettersInfo[ctr].lineIndex];
//				_reusedLetter->setPosition(letterPositionX, py);
//				auto index = static_cast<int>(_batchNodes.at(letterDef.textureID)->getTextureAtlas()->getTotalQuads());
//				_lettersInfo[ctr].atlasIndex = index;
//
//				this->updateLetterSpriteScale(_reusedLetter);
//
//				_batchNodes.at(letterDef.textureID)->insertQuadFromSprite(_reusedLetter, index);*/
//			}
//		}
//	}
//
//	return ret;
//}
//
//
//void BatchLable::draw(Renderer *renderer, const Mat4 &transform, uint32_t flags)
//{
//	if (_batchNodes.empty() || _lengthOfString <= 0)
//		return;
//
//	bool transformUpdated = flags & FLAGS_TRANSFORM_DIRTY;
//	{
//		if (!_shadowEnabled && (_currentLabelType == LabelType::BMFONT || _currentLabelType == LabelType::CHARMAP))
//		{
//			for (auto&& it : _letters)
//			{
//				it.second->updateTransform();
//			}
//			auto textureAtlas = _batchNodes.at(0)->getTextureAtlas();
//			_quadCommand.init(_globalZOrder, textureAtlas->getTexture()->getName(), getGLProgramState(),
//				_blendFunc, textureAtlas->getQuads(), textureAtlas->getTotalQuads(), transform, flags);
//			renderer->addCommand(&_quadCommand);
//		}
//		else
//		{
//			_customCommand.init(_globalZOrder, transform, flags);
//			_customCommand.func = CC_CALLBACK_0(BatchLable::onDraw, this, transform, transformUpdated);
//			renderer->addCommand(&_customCommand);
//		}
//	}
//}
