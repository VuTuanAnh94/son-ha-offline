//#include "stdafx.h"
#include "Thread.h"
//
#ifdef WIN32
//#include "Macro.h"
#include <process.h>		//Thread define
CThread::CThread()
	: m_hThread( NULL )
{

}
CThread::~CThread()
{
	
#ifdef WIN32
	try{ if (m_hThread) {CloseHandle(m_hThread); (m_hThread) = NULL; } } catch(...) { }
#else
	SAFE_CLOSEHANDLE(m_hThread);
#endif
}

void * CThread::GetHandle() const
{
	return m_hThread;
}

void CThread::Start()
{
	if (m_hThread == NULL)
	{
		unsigned int threadIDc = 0;
		m_hThread = (void *)::_beginthreadex(0,
			0,
			ThreadFunction,
			(void *)this,
			0,
			&threadIDc);

		if (m_hThread == NULL)
			return;
	}
	//std::thread thr(std::bind(&CThread::ThreadFunction, this));
	//this->th = std::move(thr);
	//this->th.detach();//从主进程中分离出来，独立运行

}

void CThread::Wait() const
{
	if (!Wait(INFINITE))
	{
//		throw CException(_T("CThread::Wait()"), _T("Unexpected timeout on infinite wait"));
	}
}

bool CThread::Wait(unsigned long timeoutMillis) const
{
	bool ok;

	if ( !m_hThread )
	{
		return true;
	}

	DWORD result = ::WaitForSingleObject( m_hThread, timeoutMillis );

	if ( result == WAIT_TIMEOUT )
	{
		ok = false;
	}
	else if ( result == WAIT_OBJECT_0 )
	{
		ok = true;
	}
	else
	{
		//throw CWin32Exception( _T( "CThread::Wait() - WaitForSingleObject" ), ::GetLastError() );
	}
    
	return ok;
}
//�̻߳ص����� __stdcall
unsigned int __stdcall  CThread::ThreadFunction( void *pV )
{
	bool result = 0;

	CThread* pThis = ( CThread * )pV;
   
	if (pThis)
	{
		try
		{
			if (result = pThis->Run())
			{//开始销毁线程
				//pThis->Terminate();
				//_endthread();
			}
		}
		catch(...)
		{
		}
	}
	
	return result;
}
//��ֹ�߳�
void CThread::Terminate(unsigned long exitCode /* = 0 */)
{
	::GetExitCodeThread((void *)m_hThread, &exitCode);
	if (m_hThread && ::TerminateThread(m_hThread,exitCode))
	{
		try { if (m_hThread) { CloseHandle(m_hThread); (m_hThread) = NULL; } } catch (...) {}
	}
}

void CThread::Join(int timeout/* = -1*/)			// 等待超时时间(毫秒)为负时, 表示无限等待
{
	if (m_hThread)
	{
		if (timeout < 0)
			timeout = INFINITE;

		::WaitForSingleObject(m_hThread, timeout);
	}
	//if (this->th.joinable()) {
	//	this->th.join();
	//}
}

#else
//linux
#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>

CThread::CThread()
	:a_thread(0),
	autoDelete_(false)
{
}

CThread::~CThread()
{
	if (&thread_attr)
		pthread_attr_destroy(&thread_attr);
}

pthread_t CThread::GetHandle() const
{
	return a_thread;
}

void CThread::setAutoDelete(bool autoDelete)
{
	autoDelete_ = autoDelete;
}
//�̻߳ص����� __stdcall  
void * CThread::ThreadFunction(void *pV)
{
	CThread* pThis = (CThread *)pV;
	bool result = 0;
	if (pThis)
	{
		try
		{
			if (result=pThis->Run())
			{
				//pThis->Terminate();
			}
			if (pThis->autoDelete_)
			{
				delete pThis;
				pThis = NULL;
			}
		}
		catch(...)
		{
		}
	}

	//return;
}

void CThread::Start()
{
	pthread_attr_init(&thread_attr);
	pthread_attr_setdetachstate(&thread_attr,PTHREAD_CREATE_DETACHED);
	pthread_create(&a_thread, &thread_attr,ThreadFunction,this);
    //pthread_detach(pthread_self())
    //pthread_detach(a_thread);
    //使线程分离出来。当这个线程执行完成任务后释放释放资源。不然它会保留退出状态，等待别人来取。
    //父线程调用pthread_detach(thread_id)（非阻塞，可立即返回） 　　
    //这将该子线程的状态设置为detached,则该线程运行结束后会自动释放所有资源。
}


void CThread::Terminate( unsigned long exitCode)
{
	if (exitCode && &thread_attr)
    {
		pthread_attr_destroy(&thread_attr);
	}
}


void CThread::Wait() const
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
    if (a_thread != nullptr)
#else
	if (a_thread > 0)
#endif
	{
		pthread_join(a_thread, NULL);
	}

}

void CThread::Wait(unsigned long timeoutMillis) const
{
	if (a_thread == 0)
	{
		return;
	}
	if (timeoutMillis == 0)
	{
		Wait();
	}else
	{
		unsigned long k = 0;
		while (/*threadStatus != THREAD_STATUS_EXIT && */k <= timeoutMillis)
		{
			usleep(100);
			k++;
		}
	}
}


#endif  //end linxu
