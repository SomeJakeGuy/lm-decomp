#include "Koga/Message.hpp"

dummy_float_data()

MessageReceiver::MessageReceiver() {}

MessageReceiver::~MessageReceiver() {}

bool MessageReceiver::vt_0C(Koga::ToolDataIter* pRef) { return 0; }

bool MessageReceiver::vt_10(Koga::ToolDataIter* pRef) { return 0; }

bool MessageReceiver::vt_14(Koga::ToolDataIter* pRef, char* pName) { return 0; }

MessageSender::MessageSender() { }

MessageSender::~MessageSender() { }

bool MessageSender::addReceiver(MessageReceiver* pReceiver) {
    if (_4.getSize() < 12) {
        _4.addMember(&pReceiver);
        return true;
    }

    return false;
}

bool MessageSender::vt_14(MessageCallback1 fn, Koga::ToolDataIter* pRef) {
    s32 receiverCount = _4.getSize();
    MessageReceiver** instance = _4.getArray();

    for (s32 i = 0; i < receiverCount; ++instance, ++i) {
        if ((*instance->*fn)(pRef) != 0) {
            return true;
        }
    }

    return false;
}

bool MessageSender::vt_18(MessageCallback2 fn, Koga::ToolDataIter* pRef, char* pName) {
    s32 receiverCount = _4.getSize();
    MessageReceiver** recv = _4.getArray();

    for (s32 i = 0; i < receiverCount; ++recv, ++i) {
        if ((*recv->*fn)(pRef, pName) != 0) {
            return true;
        }
    }

    return false;
}
