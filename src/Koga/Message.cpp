#include "Koga/Message.hpp"

dummy_float_data()

inline IMessageReceiver::~IMessageReceiver() {}

MessageReceiver::MessageReceiver() {}

MessageReceiver::~MessageReceiver() {}

bool MessageReceiver::vt_0C(Koga::ToolDataIter* pIter) { return 0; }

bool MessageReceiver::vt_10(Koga::ToolDataIter* pIter) { return 0; }

bool MessageReceiver::vt_14(Koga::ToolDataIter* pIter, char* pName) { return 0; }

MessageSender::MessageSender() { }

MessageSender::~MessageSender() { }

bool MessageSender::addReceiver(MessageReceiver* pReceiver) {
    if (_4.getSize() < 12) {
        _4.addMember(pReceiver);
        return true;
    }

    return false;
}

bool MessageSender::vt_14(MessageCallback1 fn, Koga::ToolDataIter* pIter) {
    s32 receiverCount = _4.getSize();
    MessageReceiver** instance = _4.getArray();

    for (s32 i = 0; i < receiverCount; ++instance, ++i) {
        if ((*instance->*fn)(pIter) != 0) {
            return true;
        }
    }

    return false;
}

bool MessageSender::vt_18(MessageCallback2 fn, Koga::ToolDataIter* pIter, char* pName) {
    s32 receiverCount = _4.getSize();
    MessageReceiver** recv = _4.getArray();

    for (s32 i = 0; i < receiverCount; ++recv, ++i) {
        if ((*recv->*fn)(pIter, pName) != 0) {
            return true;
        }
    }

    return false;
}
