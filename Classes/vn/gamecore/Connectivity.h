//
//  Connectivity.h
//  jxm1client-mobile
//
//  Created by tuanln on 24/03/2022.
//

#ifndef Connectivity_h
#define Connectivity_h

class Connectivity
{
public:
    static bool hasInternetConnection()
    {
        return true;
    }
    
    static bool isConnectionFast()
    {
        return true;
    }
    
    static bool isConnectionTypeMobile()
    {
        return true;
    }
};

#endif /* Connectivity_h */
