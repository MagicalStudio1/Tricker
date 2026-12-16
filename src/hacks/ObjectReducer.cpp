#include <Geode/Geode.hpp>
#include <Geode/modify/GameObject.hpp>
#include "ObjectReducer.hpp"

using namespace geode::prelude;

// activateObject() is what makes an object visible when it scrolls into view.
// Skipping it for decorations keeps them invisible and out of the draw batch.
class $modify(EclipseReducedObject, GameObject) {
    void activateObject() {
        if (eclipse::reducer::shouldHide(this)) return;
        GameObject::activateObject();
    }
};
