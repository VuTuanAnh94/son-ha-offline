//有按钮的　ｔａｌｋ　对话框
//
#include "../gamecore/KCore.h"

#ifndef WIN32

#include <sys/select.h>
#include <ctype.h>
//typedef struct fd_set FD_SET;
#endif

#include "../network/Socket.h"

#include "../engine/KbugInfo.h"
#include "../engine/CXmlStream.h"
#include "KuiAccreg.h"
#include "Klogin_f.h"
#include "../engine/Text.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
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
#include "../gameui/KuiWarnInfo.h"

extern iCoreShell *g_pCoreShell;

#include <list>

USING_NS_CC;

KuiAccreg::KuiAccreg() {
    isOpen = false;
    colorLayer = NULL;
    red = NULL;
    AccNode = NULL;
    PasNode = NULL;
    ePasNode = NULL;
    m_AnswerCount = 0;

    s = INVALID_SOCKET;
    nport = INVALID_SOCKET;
    naccIp = "";
}

KuiAccreg::~KuiAccreg() {
    colseSockets();
    isOpen = false;
    colorLayer = NULL;
}

//创建确定弹出框
KuiAccreg *KuiAccreg::create(CCObject *callbackListener, SEL_CallFuncN callfun) {
    KuiAccreg *popLayer = KuiAccreg::create();
    //popLayer->setTitle(title);
    popLayer->addDialogData();
    //设置按钮
    popLayer->setcoloseButton(callbackListener, callfun);
    popLayer->isOpen = true;
    return popLayer;
}

//初始化
bool KuiAccreg::init() {
    if (!CCLayer::init()) {
        return false;
    }
    //开启触摸响应
    this->setTouchEnabled(true);
    this->scheduleUpdate();                   //调用函数
    this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
    CCSize winSize = CCDirector::sharedDirector()->getWinSize();
    char nSprName[128] = {0};
    ZeroMemory(nSprName, sizeof(nSprName));
    t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\图标\\帐号注册.spr");
    g_StrLower(nSprName);
    int m_nWidth, m_nHeight, nFrams;
    CCTexture2D *bgCur = NULL;
    SPRFRAMSINFO nSprInfo;
    ZeroMemory(&nSprInfo, sizeof(nSprInfo));
    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return false;
    CCSprite *spriteBox = CCSprite::createWithTexture(bgCur);
    ParentNode_ItemEx = spriteBox;
    spriteBox->setPosition(ccp(origin.x + visibleSize.width / 2, origin.y + visibleSize.height / 2 -
                                                                 bgCur->getContentSize().height /
                                                                 2));

    ccColor4B color = ccc4(112, 128, 144, 150);
    colorLayer = CCLayerColor::create(color);//颜色层
    colorLayer->setPosition(CCPointMake(0, 0));
    colorLayer->setContentSize(visibleSize);//设置和窗口的大小
    colorLayer->addChild(spriteBox);
    this->addChild(colorLayer);

    //获得背景图片的大小
    CCSize contentSize = spriteBox->getContentSize();
    m_size = contentSize;
    m_origin = spriteBox->getPosition();
    //colorLayer->setContentSize(contentSize);//设置和窗口的大小

    return true;
}

void KuiAccreg::addDialogData() {
    CCSize nSize;
    nSize.width = 128;
    nSize.height = 24;

    ui::Scale9Sprite *pAccBg = ui::Scale9Sprite::create(/*"loadingEnd.png"*/);  //"boxgb.png"
    pAccBg->setOpacity(0);

    AccNode = ui::EditBox::create(CCSize(200, 24), pAccBg);
    const ccColor3B nfcolor = {255, 255, 255};
    if (AccNode) {
        //pEditBox->setContentSize()
        //AccNode->setText("input your account");
        AccNode->setFontName(_language_FontPath.c_str());
        AccNode->setPlaceHolder("input your account");
        AccNode->setFontColor(nfcolor);
        AccNode->setFontSize(15);
        AccNode->setMaxLength(8);
        AccNode->setInputFlag(ui::EditBox::InputFlag::INITIAL_CAPS_ALL_CHARACTERS);
        AccNode->setInputMode(ui::EditBox::InputMode::ANY);
        AccNode->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
        //AccNode->setDelegate((ui::EditBoxDelegate*)this);
        AccNode->setPosition(ccp(m_size.width / 2 + 16, 135));
        ParentNode_ItemEx->addChild(AccNode, 5);
    }

    //密码输入框
    ui::Scale9Sprite *pPassBg = ui::Scale9Sprite::create(/*"loadingEnd.png"*/); //"boxgb.png"
    pPassBg->setOpacity(0);
    PasNode = ui::EditBox::create(CCSize(200, 24), pPassBg);
    if (PasNode) {
        PasNode->setFontName(_language_FontPath.c_str());
        PasNode->setPlaceHolder("input your password");
        //PasNode->setText("input your password");
        PasNode->setFontColor(nfcolor);
        PasNode->setFontSize(16);
        PasNode->setInputFlag(ui::EditBox::InputFlag::PASSWORD);
        PasNode->setMaxLength(16);
        PasNode->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
        //CCTouchDelegate *pDelegate
        //PasNode->setDelegate(this);
        PasNode->setPosition(ccp(m_size.width / 2 + 16, 100));
        ParentNode_ItemEx->addChild(PasNode, 5);
    }
    //二级密码
    ui::Scale9Sprite *pePassBg = ui::Scale9Sprite::create(/*"loadingEnd.png"*/); //"boxgb.png"
    pePassBg->setOpacity(0);
    ePasNode = ui::EditBox::create(CCSize(200, 24), pePassBg);
    if (ePasNode) {
        ePasNode->setFontName(_language_FontPath.c_str());
        ePasNode->setPlaceHolder("input your epassword");
        ePasNode->setFontColor(nfcolor);
        ePasNode->setFontSize(16);
        ePasNode->setInputFlag(ui::EditBox::InputFlag::PASSWORD);
        ePasNode->setMaxLength(16);
        //ePasNode->setDelegate(this);
        ePasNode->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
        ePasNode->setPosition(ccp(m_size.width / 2 + 16, 65));
        ParentNode_ItemEx->addChild(ePasNode, 5);
    }

    //
    char nSprName[128] = {0};
    int nFrams = 0, m_nWidth, m_nHeight;
    t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\okbtn\\loginui_6_ok.spr");
    g_StrLower(nSprName);
    CCMenuItemImage *pCancelItem = NULL;
    CCMenuItemImage *pLoginItem = NULL;
    CCTexture2D *Login = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
    if (Login) {
        char nSprFilePath[64] = {0};
        DWORD nFielpahtdwid = g_FileName2Id(nSprName);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
        CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
        CCTexture2D *pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        pLoginItem = CCMenuItemImage::createWithTexture(
                pNormalTexture,
                pDisabledTexture,
                pSelectedTexture, this, menu_selector(KuiAccreg::mianLoginCallback));
        pLoginItem->setPosition(ccp(5 + pLoginItem->getContentSize().width / 2,
                                    pLoginItem->getContentSize().height / 2 + 7));//一个按钮
    }

    nFrams = 0;
    t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\okbtn\\loginui_6_cancel.spr");
    g_StrLower(nSprName);
    CCTexture2D *Cancel = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
    if (Cancel) {
        char nSprFilePath[64] = {0};
        DWORD nFielpahtdwid = g_FileName2Id(nSprName);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
        CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
        CCTexture2D *pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        pCancelItem = CCMenuItemImage::createWithTexture(
                pNormalTexture,
                pDisabledTexture,
                pSelectedTexture, this, menu_selector(KuiAccreg::mianCancelCallback));
        pCancelItem->setPosition(
                ccp(Login->getContentSize().width + pCancelItem->getContentSize().width / 2 + 10,
                    pCancelItem->getContentSize().height / 2 + 7));//一个按钮
    }

    CCMenu *pMenu = NULL;
    if (Login && Cancel) {
        pMenu = CCMenu::create(pLoginItem, pCancelItem, NULL);
        pMenu->setPosition(ccp(0, 0));//
        ParentNode_ItemEx->addChild(pMenu, 2);
    }
    //获取登陆器的服务器的连接数据
    m_WritablePath = CCFileUtils::sharedFileUtils()->getWritablePath();
    KIniFile pPakList;
    if (pPakList.Load("data/paklist.ini")) {
        char nstrName[64];
        char nstrmak[64] = {0}, bstrmak[64] = {0};
        ZeroMemory(nstrmak, sizeof(nstrmak));
        ZeroMemory(bstrmak, sizeof(bstrmak));
        dataChecksum njjj;
        pPakList.GetString("list", "accinfo", "", nstrName, sizeof(nstrName));
        njjj.SimplyDecrypt(bstrmak, nstrName);
        naccIp = bstrmak;
        pPakList.GetString("list", "accpint", "", nstrName, sizeof(nstrName));
        njjj.SimplyDecrypt(nstrmak, nstrName);
        nport = g_Atoui(nstrmak);

        pPakList.Clear();
    }
}

void KuiAccreg::mianCancelCallback(CCObject *pSender) {
    buttonCallBackFunc(NULL);
}

void KuiAccreg::mianLoginCallback(CCObject *pSender) {
    std::string strAcc;
    std::string strPas;
    std::string strePas;

    char str[128];

    if (AccNode && PasNode && ePasNode) {
        strAcc = AccNode->getText();
        strPas = PasNode->getText();
        strePas = ePasNode->getText();
        if (strAcc.length() > 16 || strAcc.length() <= 0 || strPas.length() > 16 ||
            strPas.length() <= 0 || strePas.length() > 16 || strePas.length() <= 0) {
            t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_INVALID_MIN"].c_str()).c_str());
            this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
            //	this->addChild(KuiWarnInfo::ccMessageBox_new("帐号或密码,不能为空并长度不能大于16"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
            return;
        }
    } else {
        t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
        this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        //this->addChild(KuiWarnInfo::ccMessageBox_new("数据有误．．"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
        return;
    }
    //开始检测字符的合法性
    std::string strcheck = "check";
    strcheck += strAcc;
    strcheck += strPas;
    strcheck += strePas;
    int count = 0, spaceNum = 0, chineseNum = 0, other = 0, letter = 0, xiaoxie = 0;

    //char mesInfo[128];
    //t_sprintf(mesInfo, "%s,%s,%s,%d\n%s", strAcc.c_str(), strPas.c_str(), strePas.c_str(), strcheck_.length(), strcheck_.c_str());
    //MessageBox(mesInfo,"test");

    //std::string strcheck = G2U(strcheck_.c_str());

    for (int i = 0; i < strcheck.length(); i++) {
        if (isdigit((unsigned char) strcheck[i]))           //是否为十进制数字
            count++;
        else if (isspace((unsigned char) strcheck[i]))//空格
            ++spaceNum;
        else if (isupper((unsigned char) strcheck[i]))
            //else if (isalpha((unsigned char)strcheck[i]) == 1)//大写 isupper
            ++letter;
        else if (islower((unsigned char) strcheck[i]))
            //else if (isalpha((unsigned char)strcheck[i]) == 2)//小写 islower
            ++xiaoxie;
            //else if ((unsigned char)strcheck[i] > 0x80) //中文
        else if (strcheck[i] & 0x80)//if(strcheck[0]>=0x80)
            ++chineseNum;    //中文
        else//其他得 特殊符号
            ++other;
    }

    /*t_sprintf(mesInfo, "1:%d,2:%d,3:%d,4:%d,5:%d,6:%d", count, spaceNum , letter, xiaoxie, chineseNum, other);
    MessageBox(mesInfo,strcheck.c_str());
    return;*/

    if (spaceNum > 0 || chineseNum > 0 || other > 0) {    //system("pause");
        t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_INVALID_STRING"].c_str()).c_str());
        this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        return;
    }

    //开始连接服务器
    //开始创建一个套子节
    //char msg[64];
    //t_sprintf(msg,"%d",nport);
    //ccMessageBox_new(naccIp.c_str(),msg);
    s = socket(AF_INET, SOCK_STREAM, IPPROTO_IP);

    if (s == INVALID_SOCKET) {
        t_sprintf(str, "%s", translate(strCoreInfo["G_ERROR_GAMESERVER_CONNECT_FAILED"].c_str()).c_str());
        this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        //	this->addChild(KuiWarnInfo::ccMessageBox_new("连接服务器失败"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
        CCDirector::sharedDirector()->replaceScene(Klogin_f::scene());
        return;
    }

/*#ifndef WIN32
	int flags = fcntl(s,F_GETFL,0);                        //获取文件的flags值。
	fcntl(s,F_SETFL,flags|O_NONBLOCK);                     //设置成非阻塞模式；
#endif*/

    KSG_PASSWORD pcPassword;
    ZeroMemory(&pcPassword, sizeof(pcPassword));
    struct sockaddr_in svraddr;
    svraddr.sin_family = AF_INET;
    svraddr.sin_addr.s_addr = inet_addr(naccIp.c_str());
    svraddr.sin_port = htons(nport);
    int ret = ::connect(s, (struct sockaddr *) &svraddr, sizeof(svraddr));
    if (ret == SOCKET_ERROR) {
        t_sprintf(str, "%s", translate(strCoreInfo["G_ERROR_GAMESERVER_CONNECT_FAILED"].c_str()).c_str());
        this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        //	this->addChild(KuiWarnInfo::ccMessageBox_new("连接服务器失败A"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
        return;
    }
    std::string strMsg = "SEND MSG";
    strMsg += strAcc;
    strMsg += " ";
    KSG_StringToMD5String(pcPassword.szPassword, strPas.c_str());
    strMsg += pcPassword.szPassword;   //密码
    strMsg += " ";
    ZeroMemory(&pcPassword, sizeof(pcPassword));
    KSG_StringToMD5String(pcPassword.szPassword, strePas.c_str());
    strMsg += pcPassword.szPassword;   //二级密码
    strMsg += " ";
    strMsg += "ENDMSG";
    strMsg += " ";

    int nLen = strMsg.length();
    fd_set fd;
    FD_ZERO(&fd);
    FD_SET(s, &fd);
    //FD_SET fd = {1,s};
    //memset( &writefds, 0, sizeof( writefds ) );
    //fd.fd_count = 1;
    //fd.fd_array[0] = s;
    TIMEVAL tv = {TIME_OUT, 0};
    if (select(s + 1, NULL, &fd, NULL, &tv) == 0) {
        colseSockets();

        t_sprintf(str, "%s", translate(strCoreInfo["G_ACC_REG_END_TIME"].c_str()).c_str());

        this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        //this->addChild(KuiWarnInfo::ccMessageBox_new("提交注册申请超时"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
        return;
    }

    int nBytesSent;
    if ((nBytesSent = ::send(s, strMsg.c_str(), nLen, 0)) == SOCKET_ERROR) {

        t_sprintf(str, "%s", translate(strCoreInfo["G_ACC_REG_CAN_NOT_SEND"].c_str()).c_str());

        this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        //	this->addChild(KuiWarnInfo::ccMessageBox_new("提交注册申请失败"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
        colseSockets();
        return;
    }

    if (nBytesSent == nLen)          // 发送成功
    {
        t_sprintf(str, "%s", translate(strCoreInfo["G_ACC_REG_CAN_SEND_SUCCES"].c_str()).c_str());

        this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        //	this->addChild(KuiWarnInfo::ccMessageBox_new("提交注册申请成功"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
        char m_pReadBuf[256] = {0};
        //循环等待服务器的相应消息
        while (1) {//给接受数据缓冲区清零
            memset(m_pReadBuf, 0, sizeof(m_pReadBuf));
            if (select(s + 1, &fd, NULL, NULL, &tv) == 0) {
                t_sprintf(str, "%s",
                          translate(strCoreInfo["G_ACC_REG_REGISTER_FAIL"].c_str()).c_str());

                this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD,
                               OBJ_NODE_WARNING);
                //this->addChild(KuiWarnInfo::ccMessageBox_new("注册失败A"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
                colseSockets();
                return;
            }
            //接收数据
            int nBytesReceived;
            if ((nBytesReceived = recv(s, m_pReadBuf, sizeof(m_pReadBuf), 0)) == SOCKET_ERROR) {
                t_sprintf(str, "%s",
                          translate(strCoreInfo["G_ACC_REG_REGISTER_FAIL"].c_str()).c_str());

                this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD,
                               OBJ_NODE_WARNING);
                //this->addChild(KuiWarnInfo::ccMessageBox_new("注册失败B"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
                colseSockets();
                return;
            }
            //如果接受到的数据长度大于0，则退出循环，否则循环等待
            if (nBytesReceived > 0)
                break;
        };
        char strCommand[9];
        memset(strCommand, 0, 9);          //清零
        strncpy(strCommand, m_pReadBuf, 7);//复制m_pReadBuf前七个字符窜到strCommand
        if (strcmp(strCommand, "ACK MSG") == 0)   //只处理服务器端对原消息的应答数据  比较大小区别
        {
            t_sprintf(str, "%s",
                      translate(strCoreInfo["G_ACC_REG_REGISTER_SUCCESS"].c_str()).c_str());

            this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
            //this->addChild(KuiWarnInfo::ccMessageBox_new("注册成功！"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
            CCDirector::sharedDirector()->replaceScene(Klogin_f::scene());
        } else if (strcmp(strCommand, "YCK MSG") == 0) {
            t_sprintf(str, "%s", translate(strCoreInfo["G_ACC_REG_ACCOUNT_EXIST"].c_str()).c_str());

            this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
            //this->addChild(KuiWarnInfo::ccMessageBox_new("该用户名已经注册！"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
        } else if (strcmp(strCommand, "IGNORED") == 0) {
            t_sprintf(str, "%s",
                      translate(strCoreInfo["G_ACC_REG_REGISTER_FAIL_GM"].c_str()).c_str());

            this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
            //	this->addChild(KuiWarnInfo::ccMessageBox_new("注册失败！请联系GM处理！"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
        }
    }
    colseSockets();
    //ccMessageBox_new(naccIp.c_str(),"连接服务器成功");
}


// 关闭Socket
void KuiAccreg::colseSockets() {
    LINGER lingerStruct;
    lingerStruct.l_onoff = 1;
    lingerStruct.l_linger = 0;
    if (SOCKET_ERROR == ::setsockopt(s,
                                     SOL_SOCKET,
                                     SO_LINGER,
                                     (char *) &lingerStruct,
                                     sizeof(lingerStruct))) {
    }
#ifdef WIN32
    if(closesocket(s) == SOCKET_ERROR)
        s = INVALID_SOCKET;
#else
    close(s);
#endif
    s = INVALID_SOCKET;
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiAccreg::setcoloseButton(CCObject *callbackListener, SEL_CallFuncN callfun) {
    m_callbackListener = callbackListener;
    m_callfun = callfun;

}

//执行上层对象的回调函数，关闭弹出框
void KuiAccreg::buttonCallBackFunc(CCObject *pSender) {
    CCNode *node = NULL;
    if (pSender)
        node = dynamic_cast<CCNode *>(pSender);
    //node->setTag(3000);//设置tag，在调用层可以获取到
    if (m_callfun && m_callbackListener)
        (m_callbackListener->*m_callfun)(node);

    this->removeFromParent();
}

//关闭弹出框
void KuiAccreg::closePopLayer(CCObject *pSender) {
    this->removeFromParent();
}

////重写触摸注册函数，重新给定触摸级别
//void KuiAccreg::registerWithTouchDispatcher()
//{
//	//这里的触摸优先级设置为－128，与CCMenu同级，保证了屏蔽下方的触摸
//	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this,2, true);
//}

CCRect KuiAccreg::getRect(CCNode *pNode, int i) {
    CCRect rc;
    rc.origin = pNode->getPosition(); //这个因该是图内偏移
    //visibleSize
    rc.size = pNode->getContentSize();

    rc.origin.x = m_origin.x - m_size.width / 2 + rc.origin.x; //起点最左边
    rc.origin.y = m_origin.y - m_size.height / 2 + rc.origin.y; //最上边    //- rc.origin.y

    return rc;
}

//触摸函数onTouchBegan，返回true
bool KuiAccreg::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent) {
    //CCSetIterator it = pTouch->begin();
    //CCTouch* touch = (CCTouch*)(*it);
    //containsPoint(convertTouchToNodeSpaceAR(touch))
    CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
    //case SMCT_UI_RENASCENCE:	             //选择重生
    //buttonCallBackFunc(NULL);
    return true;
}

void KuiAccreg::update(float delta) {
    //ccMessageBox_new("无限循环","update");
    if (isOpen) {
        // m_nMoney = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_MONEY, 0, 0);
        //	m_nXu    = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_XU, 0, 0);
    }
}

void KuiAccreg::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags) {
    //ccMessageBox_new("无限循环","draw");
}

void KuiAccreg::editBoxEditingDidBegin(ui::EditBox *editBox)//开始时的函数
{
//	MessageBox("点击开始","点击开始");
}

void KuiAccreg::editBoxEditingDidEnd(ui::EditBox *editBox) //结束时的函数
{

}

void KuiAccreg::editBoxReturn(ui::EditBox *editBox)         //输入完后点击回车时的处理
{

}

void KuiAccreg::editBoxTextChanged(ui::EditBox *editBox, const std::string &text)//文字更改函数
{

}
