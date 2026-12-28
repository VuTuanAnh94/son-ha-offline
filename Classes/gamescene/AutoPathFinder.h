//#pragma once
#ifndef A_AutoPathFinder_H
#define A_AutoPathFinder_H
#include "../engine/KbugInfo.h"
#include <vector>
using namespace std;
//kind
enum P_FACE_BOOK
{
	P_FACE_NONE, //普通的寻路
	P_FACE_AUTO,  //挂机的寻路
	P_FACE_COUNT,
};

//state
enum P_FACE_STATE
{
	P_STATE_NONE,            //空闲
	P_STATE_RUN_NEXT,   //正往前走
	P_STATE_RUN_BACK,   //正往回走
	P_STATE_ACT,               //正在攻击
	P_STATE_PICK,              //正在拾取东西
	P_STATE_NEAR,            //已经走到附近了可以攻击或拾取了  取消寻路。
	P_STATE_COUNT,
};


enum P_FACE_MODEL
{
	P_MODEL_NONE,                     //空闲
	P_MODEL_GOWHERE,            //鼠标点击
	P_MODEL_COUNT,
};

class FaceBook_link
{
	struct node
	{
		pair<int, int> cnt;
		pair<int, int> pre;
	};

public:
	FaceBook_link(bool *map, int row, int col);
	FaceBook_link(void);
	~FaceBook_link();
	void InitFaceBook(int row, int col, RECT _infoRect);
	void setLink(int row, int col, bool bar);
	void reSet(bool remove=false);
	vector<pair<int, int>> getFaceBook(pair<int, int> start, pair<int, int> end,int nNpcDwIndex =0);
	void Activate();
	//setFindPathState
	void setFaceBookState(int ver, bool synServer=false);
	int    getFaceBookState() { return findPathState; }

	void setFaceBooktime(int ver) { findPathtime = ver; }

	void setFaceBookStep(int ver) { curPathStep = ver; }
	int    getFaceBookStep() { return curPathStep; }

	void  setFaceDwID(unsigned int ver) {
		nNpcDwId = ver;
	}

	unsigned int getFaceDwID() {
		return nNpcDwId;
	}
	vector<pair<int, int>> getCurFaceBook() {
		return path;
	}

	int  getFaceKind() {
		return pathKind;
	}
	void setFaceKind(int ver) {
		pathKind = ver;
	}
	int  getFaceState() {
		return pathState;
	}
	void setFaceState(int ver) {
		pathState = ver;
	}
	void setFaceModel(int ver) {
		nIsdrawLine = ver;
	}
	int getFaceModel() {
		return nIsdrawLine;
	}
private:
	//const int dir[8][2] = { { 1, 1 },{ 1, 0 },{ 1, -1 },{ 0, 1 },{ 0, -1 },{ -1, 1 },{ -1, 0 },{ -1, -1 } };
	//const int dir[8][2] = { { 1, 0 },{ -1, 0 },{ 0, 1 },{ 0, -1 },{ 1, 1 },{ 1, -1 },{ -1, 1 },{ -1, -1 } };
	const int dir[8][2] = { { 1, 0 },{ -1, 0 },{ 0, 1 },{ 0, -1 },{ 1, 1 },{ 1, -1 },{ -1, -1 },{ -1, 1 } };
	//const int dir[8][2] = { { 1, 0 },{ 1, 1 },{ 0, 1 },{ -1, 1 },{ -1, 0 },{ -1, -1 },{ 0, -1 },{ 1,-1 } };
	vector<pair<int, int>> genFaceBook(pair<int, int> end);
	void  setFaceBookInfo();
	vector<vector<bool>> _map;
	vector<vector<bool>> _vis;
	vector<vector<pair<int, int>>> _pre;
	int width_map;
	int high_map;
	unsigned int findPathtime;
	int  findPathState;
	int  curPathStep;
	vector<pair<int, int>> path;
	RECT m_infoRect;
	unsigned int nNpcDwId;
	int  pathKind;
	int  pathState;
	int  nStarMapsX;
	int  nStarMapsY;
	int  nIsdrawLine;
	int  nPathMapId;
};

extern FaceBook_link	 g_fp;

#endif