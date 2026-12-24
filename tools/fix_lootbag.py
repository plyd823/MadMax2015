p = ("src/Volumes/Products/MadMax/Source/perforce/mm/branch/world/source/build/Win64/"
     "Final/project/Game/GameObject/batch_Game_826130353_15_50.cxx")
s = open(p, newline="").read()
crlf = "\r\n" in s
s = s.replace("\r\n", "\n")

def sub(old, new, count=1):
    global s
    assert s.count(old) == count, (old, s.count(old))
    s = s.replace(old, new)

# CGameObject is 0xC8 bytes; the padding belongs to it, not to CLootBag
sub("class CGameObject : public CRtti {\n    public:\n",
    "class CGameObject : public CRtti {\n    char m_Unknown[0xc0];\n\n    public:\n")
sub("        char padding[0xd0];\n", "")
# CEventHandler is 0x10 bytes
sub("    CEventHandler();\n    virtual ~CEventHandler();\n};\n\nclass CSaveInfo",
    "    void* m_Unknown;\n\n    CEventHandler();\n    virtual ~CEventHandler();\n};\n\nclass CSaveInfo")
# Each event is a single pointer: no vtable
sub("virtual ~CEventBase();", "~CEventBase();")
sub("virtual ~CBaseSendEvent();", "~CBaseSendEvent();")
# Events start right after m_SaveInfo; this member lives elsewhere (offset unconfirmed)
sub("        SObjectID m_EconomyResourceId;\n", "")
sub("        float m_BonusPointsAccumulated;\n", "        static float m_BonusPointsAccumulated;\n")
sub("        bool m_BonusCollected;\n", "        bool m_BonusCollected;\n        SObjectID m_EconomyResourceId;\n")

open(p, "w", newline="").write(s.replace("\n", "\r\n") if crlf else s)
