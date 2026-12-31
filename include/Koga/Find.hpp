#ifndef KOGA_FIND_HPP
#define KOGA_FIND_HPP

// Managed Resources
namespace Koga {
    template<typename T, typename Key>
    class IsMatch {
        public:
            IsMatch(const Key& rKey) : mKey(rKey) {}
            bool operator()(const T& rElem) const;

        private:
            /* 0x0 */ Key mKey;
    };
}

#endif
