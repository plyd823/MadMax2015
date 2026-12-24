#ifndef COMPONENT_SAVE_CONTEXT_H
#define COMPONENT_SAVE_CONTEXT_H

#include <cstdint>

#include "GameSystem/SaveSystem/DataSaveHandler.h"
#include "GameSystem/SaveSystem/SaveBitStorage.h"

class CSaveContext {
    public:
    CDataSaveHandler m_DataHandler;
    CSaveBitStorage m_BitStorage;
    uint32_t m_Version;
};

#endif
