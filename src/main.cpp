#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto mod = Mod::get();
        bool enabled = mod->getSettingValue<bool>("enabled");
        auto imagePath = mod->getSettingValue<std::filesystem::path>("custom-image");

        log::info("MOD FONDO: enabled = {}, path = {}", enabled, imagePath.string());

        if (enabled && !imagePath.empty()) {
            auto winSize = CCDirector::sharedDirector()->getWinSize();

            // PRUEBA, bro. Cuadro rojo, bro.
            auto test = CCLayerColor::create(ccc4(255, 0, 0, 255), winSize.width, winSize.height);
            test->setPosition(0, 0);
            test->setZOrder(2);
            this->addChild(test);

            auto myBg = CCSprite::create(imagePath.string().c_str());
            if (myBg) {
                log::info("MOD FONDO: SI cargo la imagen, bro");
                myBg->setPosition(winSize / 2);
                float scale = std::max(
                    winSize.width / myBg->getContentSize().width,
                    winSize.height / myBg->getContentSize().height
                );
                myBg->setScale(scale);
                myBg->setZOrder(3);
                this->addChild(myBg);
            } else {
                log::info("MOD FONDO: NO cargo la imagen, bro. Path malo, bro");
            }
        }

        return true;
    }
};
