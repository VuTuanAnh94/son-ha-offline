//////////////////////////////////////////////////////////////////////////////////////
//
//  FileName    :   KCriticalSection.h
//  Version     :   1.0
//  Creater     :   Freeway Chen
//  Date        :   2003-9-2 17:17:16
//  Comment     :   参考了刘鹏的的实现 
//
//////////////////////////////////////////////////////////////////////////////////////
#include "KCriticalSection.h"

 KCriticalSection::KCriticalSection()
 {
      #if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
        InitializeCriticalSection(&m_CriticalSection);
      #else
        pthread_mutex_init(&m_CriticalSection,NULL);
      #endif
 }

 KCriticalSection::~KCriticalSection()
 {
       //DeleteCriticalSection(&m_CriticalSection);
     #if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
        DeleteCriticalSection(&m_CriticalSection);
     #else
        pthread_mutex_destroy(&m_CriticalSection);
     #endif
 }

 int KCriticalSection::Lock()
 {
      //  EnterCriticalSection(&m_CriticalSection);
       #if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
          EnterCriticalSection(&m_CriticalSection);
       #else
          pthread_mutex_lock(&m_CriticalSection);
       #endif

       return true;
 }

 int KCriticalSection::UnLock()
 {
        //LeaveCriticalSection(&m_CriticalSection);
      #if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
        LeaveCriticalSection(&m_CriticalSection);
      #else
         pthread_mutex_unlock(&m_CriticalSection);
      #endif
      return false;
 }


KAutoCriticalSection::KAutoCriticalSection(KCriticalSection &CriticalSection)
        : m_CriticalSection(CriticalSection)
{
        m_CriticalSection.Lock();
}

KAutoCriticalSection::~KAutoCriticalSection()
{
        m_CriticalSection.UnLock();
}



