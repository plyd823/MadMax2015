#ifndef COMPONENTS_SAVE_INFO_H
#define COMPONENTS_SAVE_INFO_H

#include <cstdint>

class CSaveInfo {
    public:
    uint32_t m_WorldSaveIndex;

    CSaveInfo();
    // Placeholder that gives the class its vtable pointer; the real virtuals are unknown.
    // No virtual destructor: ~CLootBag does nothing to m_SaveInfo in the game.
    virtual void Unknown0();
};

#endif
