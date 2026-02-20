#ifndef __NUCLEUSOBJECT_H__
#define __NUCLEUSOBJECT_H__

#include "EngineExports.h"

class NUCLEUS_ENGINE_API NucleusObject
{
public:
    NucleusObject(const char* name = "NucleusObject");
private:
    const char* m_name;
};




#endif // __NUCLEUSOBJECT_H__