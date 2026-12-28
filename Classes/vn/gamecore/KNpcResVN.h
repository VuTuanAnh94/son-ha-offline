//
// Created by FongKieu on 1/4/2022.
//


#include "gamecore/KNpcRes.h"
#ifndef PROJ_ANDROID_KNPCRESVN_H
#define PROJ_ANDROID_KNPCRESVN_H


class KNpcResVN : public KNpcRes{
public:
    void			Draw(int nNpcIdx, int nDir, int nAllFrame, int nCurFrame, BOOL bInMenu = FALSE) override;		// 绘制
};


#endif //PROJ_ANDROID_KNPCRESVN_H
