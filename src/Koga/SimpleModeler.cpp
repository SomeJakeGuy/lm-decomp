#include <algorithm>

#include "Koga/SimpleModeler.hpp"
#include "System/Camera.hpp"
#include "Unsorted/SimpleDraw.hpp"

dummy_float_data()

namespace Koga {
    void drawCylinder(const Vec& rTranslation, f32 width, f32 height, const GXColor& rColor) {
        FORCE_DONT_INLINE;

        Mtx objectMtx;
        Mtx translation;
        Mtx scale;
        Mtx rotation;

        MTXTrans(translation, rTranslation.x, rTranslation.y + height / 2.0f, rTranslation.z);
        MTXScale(scale, width, height / 2.0f, width);
        MTXRotRad(rotation, 'x', DEG_TO_RAD(90.0f));

        PSMTXConcat(gCamera._18C, translation, objectMtx);
        PSMTXConcat(objectMtx, scale, objectMtx);
        PSMTXConcat(objectMtx, rotation, objectMtx);
        GXLoadPosMtxImm(objectMtx, 0);
        GXSetCurrentMtx(0);
        setSimpleTevSettings(rColor, true);
        GXDrawCylinder(32);
    }

    //https://decomp.me/scratch/ILg4C
    SimpleModeler::~SimpleModeler() {}

    //https://decomp.me/scratch/kmGpk
    void SimpleModeler::newSimpleModeler() {
        if (isSimpleModelerInitialized() == 0) {
            sCurSimpleModeler = new SimpleModeler();
        }
    }

    void SimpleModeler::deleteSimpleModeler() {
        if (isSimpleModelerInitialized() == 1) {
            delete sCurSimpleModeler;
        }
    }

    bool SimpleModeler::addCylinder(const Vec& rTranslation, f32 width, f32 height, const GXColor& rColor) {
        if (mCylinders.getSize() >= 32) {
            return false;
        }

        CylinderInfo cylinder;
        cylinder.mTranslation = rTranslation;
        cylinder.mWidth = width;
        cylinder.mHeight = height;
        cylinder.mColor = rColor;
        mCylinders.addMember(cylinder);
        return true;
    }

    bool SimpleModeler::addCube(Mtx mtx, const GXColor& rColor) {
        if (mCubes.getSize() >= 32) {
            return true;  // bug?
        }

        CubeInfo cube;
        PSMTXCopy(mtx, cube.mMtx);
        cube.mColor = rColor;
        mCubes.addMember(cube);
        return true;
    }

    void SimpleModeler::drawSphereInfo(const SphereInfo& rSphere) {
        drawSimpleSphere(rSphere.mSize, rSphere.mTranslation, rSphere.mColor, 1);
    }

    void SimpleModeler::drawCylinderInfo(const CylinderInfo& rCylinder) {
        drawCylinder(rCylinder.mTranslation, rCylinder.mWidth, rCylinder.mHeight, rCylinder.mColor);
    }

    void SimpleModeler::drawCubeInfo(CubeInfo& rCube) {
        Mtx cubeMtx;
        PSMTXCopy(rCube.mMtx, cubeMtx);
        drawSimpleCube(cubeMtx, rCube.mColor);
    }

    void SimpleModeler::draw() {
        std::for_each(mSpheres.getFirstMember(), mSpheres.getLastMember(), drawSphereInfo);
        std::for_each(mCylinders.getFirstMember(), mCylinders.getLastMember(), drawCylinderInfo);
        std::for_each(mCubes.getFirstMember(), mCubes.getLastMember(), drawCubeInfo);

        mSpheres.resetSize();
        mCylinders.resetSize();
        mCubes.resetSize();
    }

    SimpleModelerBase::SimpleModelerBase() {
        setInitialized();
    }

    void SimpleModelerBase::setInitialized() {
        sSimpleModelerInitialized += 1;
    }
}
