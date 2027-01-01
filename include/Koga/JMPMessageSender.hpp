#ifndef JMP_MESSAGE_SENDER_HPP
#define JMP_MESSAGE_SENDER_HPP

#include <JSystem/JORReflexible.hpp>
#include "Koga/Message.hpp"
#include "MR/Array.hpp"
#include "Koga/ToolData.hpp"

#define MAX_JMP_MESSAGE_SENDERS 200

class unkJmpMessageSender1 {
public:
    unkJmpMessageSender1();
    unkJmpMessageSender1(s32 param_1, const Koga::ToolDataIter& rIter, u32 param_3) : _0(param_1), mIter(rIter), _C(param_3) {}

    /* 0x0 */ s32 _0;
    /* 0x4 */ Koga::ToolDataIter mIter;
    /* 0x4 */ u32 _C;
};

class JmpMessageSender : public MessageSender, public JORReflexible {
public:

    JmpMessageSender();

    /* 0x08 */ virtual ~JmpMessageSender();
    /* 0x0C */ virtual void vt_0C();
    /* 0x10 */ virtual void vt_10();

    BOOL add(Koga::ToolData* pData);
    BOOL remove(Koga::ToolData* pData);

    void fn_800EB634(Koga::ToolData*, s32, bool);
    bool sendMessage(const char* pCodeName, char* pMessage);
    void fn_800EAB1C();

    // Something with checking events, specifically pos, appear/disappear flags, and event set no;
    static void fn_800EAC0C(Koga::ToolData*, void*); // Unsure of return / if static or arg 2
    static void fn_800EAF00(u8*); // Looks to reset a bunch of bool flags? Unsure of return / if static

    void fn_800EB1DC();
    void fn_800EB27C();
    void fn_800EB528();
    void fn_800EB5CC(u8*);
    void fn_800EB564(u8*);

public:
    /* 0x038 */ MR::AssignableArray<unkJmpMessageSender1, MAX_JMP_MESSAGE_SENDERS> _38;
    /* 0xCBC */ MR::ArrayHolder<Koga::ToolData*, 10> _CBC;
    /* 0xCE8 */ u8 _CE8;
    /* 0xCE8 */ u8 _CE9[262];
};

#endif
