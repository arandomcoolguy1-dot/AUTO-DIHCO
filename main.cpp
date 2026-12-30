#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <set>
using namespace geode::prelude;

class $modify(DecoPause, EditorPauseLayer) {
    bool init(LevelEditorLayer* editor) {
        if (!EditorPauseLayer::init(editor)) return false;
        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Decorate"), this, menu_selector(DecoPause::onDecorate));
        auto menu = CCMenu::create();
        menu->addChild(button);
        menu->setPosition({CCDirector::get()->getWinSize().width / 2, 30.f});
        this->addChild(menu, 100);
        return true;
    }

    void onDecorate(CCObject*) {
        int id = Mod::get()->getSettingValue<int64_t>("deco-id");
        std::set<std::pair<int, int>> used;
        std::vector<CCPoint> solids;
        auto cell = [](CCPoint p) {
            return std::make_pair(int(std::floor(p.x / 30)), int(std::floor(p.y / 30)));
        };
        for (auto obj : CCArrayExt<GameObject*>(m_editorLayer->m_objects)) {
            used.insert(cell(obj->getPosition()));
            if (obj->m_objectType == GameObjectType::Solid) solids.push_back(obj->getPosition());
        }
        int added = 0;
        for (auto pos : solids) {
            CCPoint above = {pos.x, pos.y + 30.f};
            if (!used.insert(cell(above)).second) continue;
            if (m_editorLayer->createObject(id, above, false)) added++;
        }
        FLAlertLayer::create("Auto Decorator",
            fmt::format("Added {} decorations.", added), "OK")->show();
    }
};
