#ifndef SIMPLE_MODELER_H_
#define SIMPLE_MODELER_H_

#include "MR/Array.hpp"
#include <dolphin/gx.h>
#include <JSystem/JGeometry/JGVec3.hpp>

namespace Koga {
    class SimpleModelerBase {
        public:
            static s32 sSimpleModelerInitialized;
            
            SimpleModelerBase();
            inline ~SimpleModelerBase() { sSimpleModelerInitialized -= 1;}

            inline static s32 isSimpleModelerInitialized() { return sSimpleModelerInitialized; }
            static void setInitialized();
    };

    class SimpleModeler : private SimpleModelerBase {
    public:
        struct SphereInfo {
            /* 0x00 */ Vec mTranslation;
            /* 0x0C */ f32 mSize;
            /* 0x10 */ GXColor mColor;
        };

        struct CylinderInfo {
            /* 0x00 */ Vec mTranslation;
            /* 0x0C */ f32 mWidth;
            /* 0x10 */ f32 mHeight;
            /* 0x14 */ GXColor mColor;
        };

        struct CubeInfo {
            /* 0x00 */ Mtx mMtx;
            /* 0x30 */ GXColor mColor;
        };

        SimpleModeler() {}
        /* 0x08 */ virtual ~SimpleModeler();

        static void newSimpleModeler();
        static void deleteSimpleModeler();
        static SimpleModeler* getCurSimpleModeler() { return sCurSimpleModeler; }

        bool addCylinder(const Vec& rTranslation, f32 width, f32 height, const GXColor& rColor);
        bool addCube(Mtx, const GXColor& rColor);

        static inline void drawSphereInfo(const SphereInfo& rSphere);
        static inline void drawCylinderInfo(const CylinderInfo& rCylinder);
        static inline void drawCubeInfo(CubeInfo& rCube);
        void draw(); //Draws the models of each class in a loop.
    public:
        /* 0x004 */ MR::AssignableArray<SphereInfo, 32> mSpheres;
        /* 0x288 */ MR::AssignableArray<CylinderInfo, 32> mCylinders;
        /* 0x58C */ MR::AssignableArray<CubeInfo, 32> mCubes;

        static SimpleModeler* sCurSimpleModeler;
    };

};

#endif
