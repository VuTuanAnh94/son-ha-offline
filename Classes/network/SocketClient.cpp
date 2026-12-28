//#include "stdafx.h"
#include <errno.h>
#include "../gamecore/KCore.h"
#include "SocketClient.h"
//#include "../gamecore/KCore.h"
#include "../gamecore/CoreShell.h"
//#include "Win32Exception.h"
//#include "Utils.h"
#include "Socket.h"
//#include "Macro.h"
#include <vector>
//#include "event.h"
#ifndef WIN32
#include "unistd.h"
#endif
//CEvent *m_ReadEvent = NULL;
extern iCoreShell*	g_pCoreShell; //ȫ�ֵ���
using std::vector;
/*
CEvent *_CreateEvent(bool bManualReset, bool bInitialState)
{
	CEvent *pEvent = new CEvent(bManualReset, bInitialState);
	assert(pEvent);

	bool bRet = pEvent->CreateEvent();
	assert(bRet);

	return pEvent;
}

unsigned int WaitForSingleObject(CEvent *pEvent, int cms)
{
	assert(pEvent);
	if( pEvent->Wait(cms) )
	{
		return 0;
	}

	return 1;
}
*/
CSocketClient::CSocketClient(
		const std::string &addressToConnectServer,
		unsigned short portToConnectServer,
		size_t maxFreeBuffers,
		size_t bufferSize, /* = 1024 */
		int mSocketNo)
	  : CIOBuffer::Allocator(bufferSize, maxFreeBuffers),
		m_address(addressToConnectServer),
		m_port(portToConnectServer),
		m_connectSocket(INVALID_SOCKET),
		m_SocketState(STATE_NONE),
		m_SocketNo(mSocketNo)
		//m_uKeyMode(0)
		//m_ReadEvent(_CreateEvent(true, true))
{
	m_breakThead = false;
#ifdef WIN32 
	unsigned short wVersionRequested = 0x202;
	if ( 0 != ::WSAStartup(wVersionRequested, &m_data ))
	{
		MessageBox("socket is error..","socket");
		//throw CWin32Exception( _T("CUsesWinsock::CUsesWinsock()"), ::WSAGetLastError() );
	}
#endif
}

CSocketClient::CSocketClient(
		size_t maxFreeBuffers,
		size_t bufferSize, /* = 1024 */
		int   mSocketNo
		)
	: CIOBuffer::Allocator(bufferSize, maxFreeBuffers),
	m_port(0),
	m_connectSocket(INVALID_SOCKET),
	m_SocketNo(mSocketNo)
	//m_uKeyMode(0)
{
	m_breakThead = false;
	//m_ReadEvent = _CreateEvent(true, true);
#ifdef WIN32 
	unsigned short wVersionRequested = 0x202;
	if ( 0 != ::WSAStartup(wVersionRequested, &m_data ))
	{
		MessageBox("socket is error..","socket");
		//throw CWin32Exception( _T("CUsesWinsock::CUsesWinsock()"), ::WSAGetLastError() );
	}
#endif

}
void CSocketClient::Connect(
			   const std::string &addressToConnectServer,
			   unsigned short portToConnectServer
			   )
{
	m_address = addressToConnectServer;
	m_port = portToConnectServer;
}

CSocketClient::~CSocketClient()
{
	//if (m_ReadEvent)
	  // CloseHandle(m_ReadEvent);
	try
	{
		StopConnections();
	}
	catch(...)
	{	
	}
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
	::WSACleanup();
#endif
}

bool CSocketClient::StartConnections()
{
	CCriticalSection::Owner lock(m_criticalSection_s);
    
	if (INVALID_SOCKET == m_connectSocket)
	{//����ǿ����ӵĻ� �ʹ���һ������
		/*
		 * Call to unqualified virtual function
		 */
		  // OnStartConnections();
		/*
		 * call to unqualified virtual function
		 */
		//ccMessageBox_new("CreateConnectionSocket","Socket");
        //m_address = "103.137.184.163";
		m_connectSocket = CreateConnectionSocket(m_address, m_port);

		if (!WaitAndVerifyCipher())
		{//�ȴ���֤����
			//ccMessageBox_new("WaitAndVerifyCipher false","Socket");
			return false;
		}

		//m_eventSelect.AssociateEvent( m_connectSocket, FD_CONNECT | FD_CLOSE | FD_READ );
		//m_ReadEvent->Set();
		m_SocketState   =STATE_START;
		OnStartConnections();
		return true;
	}
	return false;
}

void CSocketClient::StopConnections()
{
	//CCriticalSection::Owner lock(m_criticalSection_s);

	if (INVALID_SOCKET != m_connectSocket)
	{
		/*
		 * Change the sockH to be blocking
		 */
		/*
		 * Force an abortive close.

		 2. 如果要已经处于连接状态的soket在调用closesocket后强制关闭，不经历
		 TIME_WAIT的过程：
		 BOOL bDontLinger = FALSE;
		 setsockopt(s,SOL_SOCKET,SO_DONTLINGER,(const char*)&bDontLinger,sizeof(BOOL));
		 */	
		LINGER lingerStruct;
		lingerStruct.l_onoff =0;
		lingerStruct.l_linger=0;
		//等待数据完成后 关闭
		if (SOCKET_ERROR == ::setsockopt(m_connectSocket, 
								SOL_SOCKET, 
								SO_LINGER, 
								(char *)&lingerStruct, 
								sizeof(lingerStruct)))
		{
		}

		//BOOL bDontLinger = FALSE;
		//::setsockopt(m_connectSocket,SOL_SOCKET,SO_DONTLINGER, (const char*)&bDontLinger, sizeof(BOOL));
#ifdef WIN32
	if (0!= ::closesocket(m_connectSocket))
		{
		}
#else
      close(m_connectSocket);
#endif

		m_connectSocket =INVALID_SOCKET;
		m_SocketState   =STATE_STOP;
		/*
		 * Call to unqualified virtual function
		 */
		OnStopConnections();
	}
}

SOCKET CSocketClient::CreateConnectionSocket( 
					  const std::string &addressToConnectServer,
					  unsigned short port)
{
#ifdef WIN32
	//WORD wVersionRequested = 0x202;
	//WSAStartup(wVersionRequested, &wsaData);
	SOCKET s = ::WSASocket(AF_INET,SOCK_STREAM,IPPROTO_IP,NULL,0,0);
	unsigned long ul=1;
	int ret;
	ret=ioctlsocket(s,FIONBIO,(unsigned long *)&ul);//���óɷ�����ģʽ��
	if(ret==SOCKET_ERROR)//����ʧ�ܡ�
	{
	  MessageBox("ioctlsocket is fail..","ioctlsocket");
	}
#else
	SOCKET s = socket(AF_INET, SOCK_STREAM,IPPROTO_IP);
	int flags = fcntl(s,F_GETFL,0);                        //��ȡ�ļ���flagsֵ��
	fcntl(s,F_SETFL,flags|O_NONBLOCK);                     //���óɷ�����ģʽ��
#endif
	char ninfo[64]={0};
	if ( INVALID_SOCKET == s )
	{
		t_sprintf(ninfo,"INVALID_SOCKET:%d",s);
		MessageBox(ninfo,"CreateConnectionSocket");
		return INVALID_SOCKET;
	}
	//struct timeval timeout = {5,0}; 
	////���÷��ͳ�ʱ
	//::setsockopt(s,SOL_SOCKET,SO_SNDTIMEO,(char *)&timeout,sizeof(struct timeval));
	////���ý��ճ�ʱ
	//::setsockopt(s,SOL_SOCKET,SO_RCVTIMEO,(char *)&timeout,sizeof(struct timeval));
	//t_sprintf(ninfo,"SOCKET:%d",s);
	//ccMessageBox_new(ninfo,"CreateConnectionSocket");

	CSocket connectionSocket(s);
#ifdef WIN32
	CSocket::InternetAddress localAddress(addressToConnectServer,port);
	//connectionSocket.NewConnect(localAddress);
	//connectionSocket.Connect(localAddress);
	connectionSocket.Connect_(addressToConnectServer,port);
#else
	connectionSocket.Connect_(addressToConnectServer,port);
#endif
	connectionSocket.Detatch();	
	return s;
}

void CSocketClient::InitiateShutdown()
{
	/*
	 * Signal that the dispatch thread should shut down all worker threads and then exit
	 */
	//m_ReadEvent->Reset();
	StopConnections();
	/*
	 * Call to unqualified virtual function
	 */
	OnShutdownInitiated();
}

void CSocketClient::WaitForShutdownToComplete(int isCleartheThread)
{
	/*
	 * If we havent already started a shut down, do so...
	 */
#ifdef WIN32
	if (isCleartheThread)
		Terminate();
	else
	{
		InitiateShutdown();
		//Join(5000);
		Terminate();
	}
#else
	if (isCleartheThread)
		Terminate(1);
	else
	{
		InitiateShutdown();
		Terminate(1);
	}
#endif 
}

void CSocketClient::setBreakTheead(bool ver)
{
	m_breakThead = ver;

}

bool CSocketClient::Run()
{
		timeval pstTime = {0,0};
        unsigned int  g_nServiceLoop = 0;

		 while (true)
		 {

			if (m_breakThead)
				break;

			if (m_SocketNo==0 && m_bIsGameSevConnecting)
			{
				if (++g_nServiceLoop & 0x80000000)
				{
					g_nServiceLoop = 0;
				}
				if (g_nServiceLoop & 0x1)
#ifdef WIN32
					Sleep(10); 
#else
				    usleep(10000);
#endif

				continue;

			}
			CIOBuffer *pReadContext = Allocate();
			if (pReadContext)
			{
				OnRead(pReadContext);
				pReadContext->Release();
			}

			if (++g_nServiceLoop & 0x80000000)
			{
				g_nServiceLoop = 0;
			}
			if (g_nServiceLoop & 0x1)
#ifdef WIN32
				Sleep(10); 
#else
			    usleep(10000);
#endif
		} // while ( ...

		 while (true)
		 {//阻塞线程
#ifndef WIN32
			 sleep(500);
#else
			 Sleep(500);
#endif
		 }

	return  true;
}

void CSocketClient::ReleaseBuffers()
{
	Flush();
}

void CSocketClient::OnError( const std::string &message )
{
}

void CSocketClient::OnRead( CIOBuffer *pBuffer )
{
	DWORD dwNumBytes = 0;
	DWORD dwFlags = 0;
	pBuffer->SetupRead();
	dwNumBytes = recv(m_connectSocket,pBuffer->GetWSABUF()->buf,pBuffer->GetWSABUF()->len,dwFlags);
	if (dwNumBytes>0)
	{
		pBuffer->Use(dwNumBytes);
		ReadCompleted(pBuffer);
		OnStartConnections();
	}
	else
	{
#ifndef WIN32
		if (errno == EAGAIN || errno == EWOULDBLOCK)
			return;
#endif
		OnStopConnections();
		return;
	}
}

void CSocketClient::Write( const char *pData, size_t dataLength )
{
	if ( INVALID_SOCKET != m_connectSocket &&
		dataLength > 0 && pData )
	{
		CIOBuffer *pBuffer = Allocate();
		
		pBuffer->AddData( pData, dataLength );

		Write( pBuffer );
		
		pBuffer->Release();
	}
}

//static struct timeval gs_CheckRW_timeout = {0,0};
//��ʼ����
bool CSocketClient::Write( CIOBuffer *pBuffer )
{
	size_t uDataLength = 0;
	size_t ubakDataLength = 0;
	if (NULL== pBuffer ||\
		(0 == (uDataLength = pBuffer->GetUsed())) ||\
		INVALID_SOCKET == m_connectSocket)
	{
		return false;
	}

	ubakDataLength=uDataLength;
	/*
	 * Begin to send data
	 */

	int nError = 0;
	DWORD lastError= 0;
	
	DWORD dwFlags = 0;//MSG_NOSIGNAL;
	DWORD dwSendNumBytes = 0;
	timeval gs_CheckRW_timeout = {0,0};
	pBuffer->SetupWrite();
	int  loopCount=0;
#ifdef WIN32
	WSABUF_ &wsa = *(pBuffer->GetWSABUF());
#else
	WSABUF  &wsa = *(pBuffer->GetWSABUF());
#endif
		do
		{   //ѭ����� ָ�����Է���
				//ccMessageBox_new("send is ok","send");
				wsa.len		-= dwSendNumBytes;
				wsa.buf		+= dwSendNumBytes;//���͵��ӽ�
				uDataLength-= dwSendNumBytes;
				dwSendNumBytes =send(m_connectSocket,wsa.buf,wsa.len,dwFlags);
			
				if (dwSendNumBytes>0 && dwSendNumBytes >= uDataLength)  //uDataLength
				{//��������,ֱ�ӷ�����
					return true;
				}

				if(SOCKET_ERROR == dwSendNumBytes)
				{
					if(_get_error_status() == SS_NOT_READY)
					{
						_wait(150*1000 ,0, false);
					}
					else
					{
						return false;
					}
				}

		} while (true);
	return false;
}

static const DWORD g_dwTimeout = 50;//�� 5

bool CSocketClient::WaitAndVerifyCipher()
{
	fd_set	fdRead  = { 0 };
	timeval  m_nTimeStart;
	gettimeofday(&m_nTimeStart,NULL);
	//return (m_pEndtime.tv_sec - m_nTimeStart.tv_sec) * 1000 + m_pEndtime.tv_usec/1000;  //����
	int loopCount=0;
	DWORD dwTotalLength = 0;
	while (true)
	{
		DWORD dwBytesRead = 0L;
		FD_ZERO(&fdRead);
		FD_SET(m_connectSocket,&fdRead);
		int res;
//#ifdef WIN32
//		res = select(m_connectSocket+1,&fdRead,NULL,NULL,pstTime); //FD_SETSIZE 0
//#else
//		res = select(m_connectSocket+1,&fdRead,NULL,NULL,pstTime);
//#endif

		res = recv(m_connectSocket,(LPSTR)&m_theSendAccountBegin + dwTotalLength, sizeof( m_theSendAccountBegin ) - dwTotalLength,0);
		if (res > 0)
		{
			dwBytesRead = res;
			dwTotalLength += dwBytesRead;

			if (loopCount>0)
				loopCount=0;

			gettimeofday(&m_nTimeStart,NULL);
		}

		if (dwTotalLength >= sizeof(m_theSendAccountBegin))
		{
			ACCOUNT_BEGIN *pAccountBegin = ( ACCOUNT_BEGIN * )(&m_theSendAccountBegin.AccountBegin);
			
			if (pAccountBegin->ProtocolType == CIPHER_PROTOCOL_TYPE)
			{
				if (pAccountBegin->nMode != 0)
				{
					MessageBox("Server send cliper mode error","cliper");
                #ifdef WIN32
					if (0 != ::closesocket(m_connectSocket))
					{
					}
                #else
                     close(m_connectSocket);
                #endif

					m_connectSocket = INVALID_SOCKET;
					return false;
				}
                m_uKeyMode   = pAccountBegin->nMode;
				m_uServerKey = ~(pAccountBegin->ServerKey);
				m_uClientKey = ~(pAccountBegin->ClientKey);
				return true;
			}
		}

		if (res<=0) 
		{
			loopCount++;
			timeval  m_pEndtime;
			gettimeofday(&m_pEndtime,NULL);
			if  (m_pEndtime.tv_sec - m_nTimeStart.tv_sec >=g_dwTimeout)
				break;

		}
	}
	return false;
}

int CSocketClient::_wait(int ms_,int sec_, bool read_)
{
	if (m_connectSocket == -1)
	{
		return 0;
	}
	fd_set selector;
	FD_ZERO(&selector);
	FD_SET(m_connectSocket, &selector);
	timeval time;
	time.tv_sec =sec_;
	time.tv_usec=ms_;
	if(read_) //����
		return ::select(m_connectSocket+1, &selector, 0, 0, &time);
	else      //����
		return ::select(m_connectSocket+1, 0, &selector, 0, &time);
}

e_socket_status CSocketClient::_get_error_status() const
{
#ifdef WIN32
	int xx = WSAGetLastError();
	switch (xx)
	{
	case WSAEWOULDBLOCK:
	case WSAENOBUFS:return SS_NOT_READY;      // ����
	case WSAECONNABORTED:
	case WSAECONNRESET:  
	case WSAETIMEDOUT: 
	case WSAENETRESET: 
	case WSAENOTCONN:return SS_DISCONNECTED;  //���ӶϿ�
	default:return SS_ERROR;                  //����
	}
#else 
	if ((errno == EAGAIN) || (errno == EINPROGRESS))
		return SS_NOT_READY;
	switch (errno)
	{
	case EINPROGRESS:
	case EWOULDBLOCK:return SS_NOT_READY; 
	case ECONNABORTED:
	case ECONNRESET: 
	case ETIMEDOUT: 
	case ENETRESET: 
	case ENOTCONN:return SS_DISCONNECTED;
	default:return SS_ERROR;
	}
#endif
}
