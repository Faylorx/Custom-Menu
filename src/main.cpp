#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto ruta = Mod::get()->getConfigDir() / "custom_menu.png";
        if (std::filesystem::exists(ruta)) {
            if (auto bg = this->getChildByID("background")) {
                bg->setVisible(false);
            }

            auto sprite = CCSprite::create(ruta.string().c_str());
            if (sprite) {
                auto tamano = CCDirector::sharedDirector()->getWinSize();
                sprite->setPosition({tamano.width / 2, tamano.height / 2});
                auto sprSize = sprite->getContentSize();
                sprite->setScaleX(tamano.width / sprSize.width);
                sprite->setScaleY(tamano.height / sprSize.height);
                sprite->setZOrder(-10);
                this->addChild(sprite);
            }
        }

        return true;
    }
};
