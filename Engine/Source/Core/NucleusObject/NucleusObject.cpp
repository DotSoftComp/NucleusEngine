#include "NucleusObject.h"

#include "Log.hpp"

NucleusObject::NucleusObject(const char *name) : m_name(name)
{
    Nucleus::Log("Creating a new Object", Nucleus::LogLevel::Info);
}