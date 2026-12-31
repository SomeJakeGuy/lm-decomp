#ifndef KOGA_FIND_HPP
#define KOGA_FIND_HPP

#include <algorithm>

namespace Koga {
    template<typename T, typename Key>
    class IsMatch {
        public:
            IsMatch(const Key& rKey) : mKey(rKey) {}
            bool operator()(const T& rElem) const;

        private:
            /* 0x0 */ Key mKey;
    };

    template<class InputIterator, class T>
    inline bool isInList(InputIterator first, InputIterator last, T value) {
        return std::find(first, last, value) != last;
    }
}

#endif
