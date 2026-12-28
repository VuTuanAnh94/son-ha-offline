#pragma once

#ifndef UiglobaldataVN_H
#define UiglobaldataVN_H

#include "cocos2d.h"
#include "../../gamecore/KCore.h"

#define UOC_VIEWROLESTATE 100
//#define UOC_PLAYERSHOP 101
#define UOC_DYNAMICSHOP 102
#define MAX_INTNUM 0x7FFFFF
#define  SCHEME_INI_AUTO_SETING "jx50ai/autoset/%u_set.ini"

#define  SCHEME_INI_AUTO_NEED_PICKUP  "jx50ai/itemName.txt"
#define  SCHEME_INI_AUTO_DONT_NEED_PICKUP  "jx50ai/itemDontNeedName.txt"
#define  SCHEME_INI_AUTO_USE_ITEM_DOUBLE    "jx50ai/itemUseName.txt"
#define  SCHEME_INI_AUTO_NEED_SELL  "jx50ai/itemSellName.txt"
#define  SCHEME_INI_AUTO_AVOID_TEAM  "jx50ai/teamAvoidName.txt"
#define	 FILE_ITEM_ATTRIB_AND_NAME "jx50ai/itemNameAttr.txt"

#define BLOCKNUM 9

std::string InitAuto(char* path);
std::string creatAutoPlayDir(std::string nTempPath);
int CreateFolder(char* nPath);
int DelFile(char* nPath);
bool  isFileExist(const char* pFileName, bool iscreate = false);
void  copyData(const char* SrcName, const char* DstName);
void  copyFileResource(const char* SrcName, const char* DstName);
vector<string> split_str(char* phrase, string delimiter);
std::string getTempDirectory();
int32_t KSG_GetCurSec();
int32_t KSG_StringGetValue(int t, int n, int p);
#endif