#include "AutoPathFinder.h"
#include <queue>
#include <stack>
#include "../gamecore/KSubWorld.h"
#include "../gamecore/KSubWorldSet.h"
#include "../gamecore/KPlayer.h"
#include "../gamecore/KNpcAI.h"
#include "KScenePlaceC.h"

#define  MAX_LOOP_TIME_F 90

using namespace std;

FaceBook_link	 g_fp;

FaceBook_link::FaceBook_link(bool *map, int row, int col)
{
	width_map = row;
	high_map   = col;

	_map.resize(row);
	_vis.resize(row);
	_pre.resize(row);
	
	for (int i = 0; i < row; i++) {
		_map[i].resize(col);
		_vis[i].resize(col);
		_pre[i].resize(col);
		for (int j = 0; j < col; j++) {
			_map[i][j] = map[col * i + j];
			_vis[i][j] = 0;
		}
	}
}


FaceBook_link::FaceBook_link(void)
{
	width_map      = 0;
	high_map       = 0;
	findPathtime   = 0;
	findPathState = 0;
	curPathStep   = 0;
	path.clear();
	nNpcDwId = 0;
	memset(&m_infoRect, 0, sizeof(m_infoRect));
	pathState = P_STATE_NONE;
	pathKind = P_FACE_NONE;
	nIsdrawLine = P_MODEL_NONE;
}

FaceBook_link::~FaceBook_link()
{
	_map.clear();
	_pre.clear();
	_vis.clear();
}

void FaceBook_link::InitFaceBook(int row, int col, RECT _infoRect)
{
	nPathMapId = -1;
	width_map = row;
	 high_map = col;
	_map.clear();
	_pre.clear();
	_vis.clear();
	path.clear();
	nNpcDwId = 0;
	nStarMapsX = 0;
	nStarMapsY = 0;

	_map.resize(row);
	_vis.resize(row);
	_pre.resize(row);
	m_infoRect =_infoRect;
	for (int i = 0; i < row; i++) {
		_map[i].resize(col);
		_vis[i].resize(col);
		_pre[i].resize(col);
		for (int j = 0; j < col; j++) {
			_map[i][j] = 0;
			_vis[i][j] = 0;
			_pre[i][j].first = 0;
			_pre[i][j].second = 0;
		}
	}

	setFaceBookInfo();
}

void FaceBook_link::setLink(int row, int col, bool bar)
{
	if (row < 0 || row >= width_map || col < 0 || col >= high_map) return;

	_map[row][col] = bar;
	//_vis[row][j] = 0;
}

void FaceBook_link::reSet(bool remove)
{
	path.clear();
	findPathtime   = 0;
	curPathStep   = 0;
	findPathState = false;
	nNpcDwId      = 0;
	pathState       = P_STATE_NONE;
	pathKind        = P_FACE_NONE;
	nIsdrawLine   = P_MODEL_NONE;
	for (int i = 0; i < width_map; i++) {
		for (int j = 0; j < high_map; j++) {
			_vis[i][j] = 0;
			_pre[i][j].first = 0;
			_pre[i][j].second = 0;
		}
	}

	if  (remove)
		Player[CLIENT_PLAYER_INDEX].setFindPathState(false, true);
}


vector<pair<int, int>> FaceBook_link::getFaceBook(pair<int, int> start, pair<int,int> end, int nNpcDwIndex)
{
	int npcMpsX = 0, npcMpsY = 0;
	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&npcMpsX, &npcMpsY, &nPathMapId);	
	
	path.clear();
//	bakPos = { 0,0 };
	queue<node> que;
	node st;
	st.cnt = start;
	st.pre = make_pair(-1, -1);
	que.push(st);
	_vis[start.first][start.second] = 1;
	_pre[start.first][start.second] = make_pair(-1, -1);

	bool isC = false;

	if (end.first >=0&& end.first<_map.size() &&
		end.second >=0 && end.second < _map[0].size() &&
		_map[end.first][end.second])
	{//修正最后一个点是障碍物 导致不能生成路线的BUG
		isC = true;
		_map[end.first][end.second] = 0;
	}

	while (que.size()) {
		node st = que.front();
		que.pop();
		//找到就 目标点 就返回
		if (st.cnt == end) 
		{
			if (isC) //复原
			_map[end.first][end.second] = 1;

			nNpcDwId = nNpcDwIndex;
			return genFaceBook(end);
		}

		//8个方向延申
		for (int di = 0; di < 8; di++) {
			//下一个点
			pair<int, int> nxt = make_pair(
				st.cnt.first + dir[di][0],
				st.cnt.second + dir[di][1]);

			if (nxt.first < 0 || nxt.first >= _map.size()) continue;

			if (nxt.second < 0 || nxt.second >= _map[0].size()) continue;

			//不检测终点是否有是障碍物
			if (_map[nxt.first][nxt.second]) continue; //有障碍物

			if (_vis[nxt.first][nxt.second]) continue;   //已经存在

			_vis[nxt.first][nxt.second] = 1;
			_pre[nxt.first][nxt.second] = st.cnt;

			node nxtNode;
			nxtNode.cnt = nxt;     //可以通行的点
			nxtNode.pre = st.cnt; //前一个点
			que.push(nxtNode);   //压入数据
		} //end for
	}//end while
	//如果没有找到，是否要加入附近的那些可以走的点
	if (isC)//复原
	   _map[end.first][end.second] = 1;

	//如果没有找到 就返回起始坐标
	vector<pair<int, int>> bad;
	bad.push_back(start);
	return bad;
}

vector<pair<int, int>> FaceBook_link::genFaceBook(pair<int, int> end)
{
	stack<pair<int, int>> resStack;
	//vector<pair<int, int>> resVec;
	path.clear();
	pair<int, int> cnt = end;
	pair<int, int> done = make_pair(-1, -1);
	//根据栈的 先进后出原则，将路径反转
	while (cnt != done) {
		resStack.push(cnt); //入栈一个，从最后一个到第一个
		cnt = _pre[cnt.first][cnt.second];
	}
	//将路径反转
	while (resStack.size()) {
		path.push_back(resStack.top());//获取栈顶点
		resStack.pop();//出栈
	}
	return path;
}

#define ADD_POINT_COUNT 5

void FaceBook_link::Activate()
{

	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_death || Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_revive)
	{
		findPathtime = 0;
		curPathStep = 0;
		findPathState = false;
		if (Player[CLIENT_PLAYER_INDEX].getFindPathState())//客户端在寻路状态 不检测障碍物
			Player[CLIENT_PLAYER_INDEX].setFindPathState(false,true);

		return;
	}
	//	开始寻路 
	if (findPathState && path.size())              //如果找到了路径
	{
		if (curPathStep >= path.size())
		{//到目标点了  就停止
			findPathtime = 0;
			curPathStep = 0;
			findPathState = false;
			if (Player[CLIENT_PLAYER_INDEX].getFindPathState())//客户端在寻路状态 不检测障碍物
				Player[CLIENT_PLAYER_INDEX].setFindPathState(false,true);

			return;
		}

		POINT curPos = { 0,0 };
		curPos.x = nStarMapsX+ (path[curPathStep].first<< 5);        // g_ScenePlace.getMpsPos(path[curPathStep].first, path[curPathStep].second);
		curPos.y = nStarMapsY + (path[curPathStep].second << 5);

		if (curPos.x == 0 && curPos.y == 0)
		{
			curPathStep += ADD_POINT_COUNT;    //设置下一个点的坐标
			findPathtime = 0;
			return;
		}

		int npcMpsX = 0, npcMpsY = 0, Mmap;

		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&npcMpsX, &npcMpsY, &Mmap);

		if (NpcAI.AiCheckDistance(npcMpsX, npcMpsY, curPos.x, curPos.y, 64+Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentRunSpeed))//16
		{
			curPathStep += ADD_POINT_COUNT;    //设置下一个点的坐标
			findPathtime = 0;
		}

		findPathtime++;

		if (findPathtime > MAX_LOOP_TIME_F)
		{
			findPathtime = 0;
			do {
				curPathStep += ADD_POINT_COUNT;    //设置下一个点的坐标
				curPos.x = nStarMapsX + (path[curPathStep].first << 5) ;
				curPos.y = nStarMapsY + (path[curPathStep].second << 5);

				if (curPos.x != 0 && curPos.y != 0)
					break;
			} while (true);

			//SendClientCmdSunyi(SubWorld[0].m_SubWorldID, curPos.x, curPos.y, 0); //发送瞬移命令
			//CCLOG("Dich chuyen qua thoi gian tim duong");
			return;
		}

		if (Mmap != nPathMapId)
		{
			findPathtime = 0;
			curPathStep = 0;
			findPathState = false;
			if (Player[CLIENT_PLAYER_INDEX].getFindPathState())
				Player[CLIENT_PLAYER_INDEX].setFindPathState(false, true);
			return;
		}



		//if (Player[CLIENT_PLAYER_INDEX].m_nSendMoveFrames >= defMAX_PLAYER_SEND_MOVE_FRAME)
		//{
			if (Player[CLIENT_PLAYER_INDEX].m_RunStatus)
				SendClientCmdRun(curPos.x, curPos.y);
			else
				SendClientCmdWalk(curPos.x, curPos.y); //跑向目标
		
			//Player[CLIENT_PLAYER_INDEX].m_nSendMoveFrames = 0;
		//}

	}
}


void FaceBook_link::setFaceBookInfo()
{

	if (g_ScenePlace.IsInitFindPath) return;

	int r = 0, b = 0, firstMpsX = 0, firstMpsY = 0;
	for (r = m_infoRect.left; r <m_infoRect.left + 1; r++)
	{
		for (b = m_infoRect.top; b <m_infoRect.top + 1; b++)
		{
			KRULine	Line[4];
			int		nNumLine, i, j, nX, nY;
			nX = r * 512;
			for (i = 0; i <1 /*16*/; ++i, nX += 32)
			{//512*
				nY = b * 1024;
				for (j = 0; j < 1/*32*/; ++j, nY += 32)
				{
					int nRegion = (b - m_infoRect.top) *  g_ScenePlace.m_nMapWidth + r - m_infoRect.left;//格子坐标
					if (nRegion<0) continue;
					int *nTmepSr = g_ScenePlace.m_ObstacleInfo[nRegion];
					if (!nTmepSr) continue;
					long nType = (nTmepSr[j * REGION_GRID_WIDTH + i] >> 4) & 0x0000000f;  //判断障碍的 16 32 * 16
					/*if (nType == Obstacle_Empty)
					continue;*/
					Line[2].oEndPos.nX = Line[1].oEndPos.nX = Line[0].oEndPos.nX =
						Line[2].oPosition.nX = Line[1].oPosition.nX = Line[0].oPosition.nX = nX;
					Line[2].oEndPos.nY = Line[1].oEndPos.nY = Line[0].oEndPos.nY =
						Line[2].oPosition.nY = Line[1].oPosition.nY = Line[0].oPosition.nY = nY;
					nNumLine = 0;
					switch (nType)
					{
					case Obstacle_Empty:
						Line[0].oEndPos.nX += 32;	//上
						Line[1].oEndPos.nY += 32;	//左
						Line[2].oPosition.nX += 32;	//右
						Line[2].oEndPos.nX += 32;
						Line[2].oEndPos.nY += 32;
						Line[3].oPosition.nX = Line[0].oPosition.nX;	//下
						Line[3].oPosition.nY = Line[2].oEndPos.nY;
						Line[3].oEndPos.nX = Line[2].oEndPos.nX;
						Line[3].oEndPos.nY = Line[2].oEndPos.nY;
						nNumLine = 4;
						break;
					case Obstacle_Full:
						Line[0].oEndPos.nX += 32;	//上
						Line[1].oEndPos.nY += 32;	//左
						Line[2].oPosition.nX += 32;	//右
						Line[2].oEndPos.nX += 32;
						Line[2].oEndPos.nY += 32;
						Line[3].oPosition.nX = Line[0].oPosition.nX;	//下
						Line[3].oPosition.nY = Line[2].oEndPos.nY;
						Line[3].oEndPos.nX = Line[2].oEndPos.nX;
						Line[3].oEndPos.nY = Line[2].oEndPos.nY;
						nNumLine = 4;
						break;
					case Obstacle_LT:
						Line[0].oEndPos.nX += 32;	//上
						Line[1].oEndPos.nY += 32;	//左
						Line[2].oPosition.nY += 32;	//左斜
						Line[2].oEndPos.nX += 32; //+64
						nNumLine = 3;
						break;
					case Obstacle_RT:
						Line[0].oEndPos.nX += 32;	//上
						Line[1].oPosition.nX += 32;	//右
						Line[1].oEndPos.nX += 32;
						Line[1].oEndPos.nY += 32;
						Line[2].oEndPos.nX += 32;	//右斜
						Line[2].oEndPos.nY += 32;
						nNumLine = 3;
						break;
					case Obstacle_LB:
						Line[0].oEndPos.nY += 32;	//左
						Line[1].oPosition.nY += 32;	//下
						Line[1].oEndPos.nX += 32;
						Line[1].oEndPos.nY += 32;
						Line[2].oEndPos.nX += 32;	//右斜
						Line[2].oEndPos.nY += 32;
						nNumLine = 3;
						break;
					case Obstacle_RB:
						Line[0].oPosition.nX += 32;	//右
						Line[0].oEndPos.nX += 32;
						Line[0].oEndPos.nY += 32;
						Line[1].oPosition.nY += 32;	//左斜
						Line[1].oEndPos.nX += 32;
						Line[2].oPosition.nY += 32;	//下
						Line[2].oEndPos.nX += 32;
						Line[2].oEndPos.nY += 32;
						nNumLine = 3;
						break;
					}

					int p, centerMpsX = 0, centerMpsY = 0;
					//取这个小格子的中心点
					//centerMpsX = (Line[0].oPosition.nX + abs(Line[0].oEndPos.nX - Line[0].oPosition.nX) / 2);
					//centerMpsY = (Line[1].oPosition.nY + abs(Line[1].oPosition.nY - Line[1].oEndPos.nY) / 2);

					if (r == m_infoRect.left && b == m_infoRect.top && i == 0 && j == 0)
					{//第一个区域 第一个点
						centerMpsX = (Line[0].oPosition.nX + abs(Line[0].oEndPos.nX - Line[0].oPosition.nX) / 2);
						centerMpsY = (Line[2].oPosition.nY + abs(Line[2].oPosition.nY - Line[2].oEndPos.nY) / 2);

						firstMpsX = centerMpsX;
						firstMpsY = centerMpsY;
					}
				}//end for j
			}//end for i
		}//end for b
	}//maxMapRc.left  end for r

	nStarMapsX = firstMpsX;
	nStarMapsY = firstMpsY;

	g_ScenePlace.nStartMpsPosX = firstMpsX;
	g_ScenePlace.nStartMpsPosY = firstMpsY;

	int x = 0, y = 0;
	int Width_point = (m_infoRect.right - m_infoRect.left + 1) * REGION_GRID_WIDTH;
	int High_point = (m_infoRect.bottom - m_infoRect.top + 1) * REGION_GRID_HEIGHT;
	//重新构造地图数据结构
	char nkey[64];
	for (x = 0; x< Width_point; x++)
	{
		int nTempMapsX = nStarMapsX + (x<<5);
		for (y = 0; y < High_point; y++)
		{
			    int nTempMapsY = nStarMapsY + (y<<5);

				//t_sprintf(nkey, "%d_%d", x, y);
				//reg_pos nTemp;
				//nTemp.index_x = x;
				//nTemp.index_y = y;
				//nTemp.centerMpsX = nTempMapsX; //其实就是中心坐标
				//nTemp.centerMpsY = nTempMapsY;
				//g_ScenePlace.regPionts.insert(make_pair(nkey, nTemp));

				int nRegion = ((nTempMapsY>>10) - m_infoRect.top) *  g_ScenePlace.m_nMapWidth + (nTempMapsX>>9) - m_infoRect.left;//格子坐标
				if (nRegion < 0) continue;
				int *nTmepSr = g_ScenePlace.m_ObstacleInfo[nRegion];
				if (!nTmepSr) continue;
				int i = x&15; //%16;
				int j = y&31; //%32;
				long nType = (nTmepSr[j * REGION_GRID_WIDTH + i] >>4) & 0x0000000f;  //判断障碍的 16 32 * 16
				if (nType)
					setLink(x, y, 1);
		}//end for y
	} //end for x
	g_ScenePlace.IsInitFindPath = true;
}

void FaceBook_link::setFaceBookState(int ver,bool synServer) 
{ 
	findPathState = ver;
	if  (synServer)
	    Player[CLIENT_PLAYER_INDEX].setFindPathState((bool)findPathState, true);
}