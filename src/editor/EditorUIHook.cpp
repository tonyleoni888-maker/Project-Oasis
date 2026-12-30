#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/binding/ButtonSprite.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>

#include <algorithm>
#include <unordered_set>

#include "../ui/OasisPopup.hpp"
#include "../ui/OasisPageModel.hpp"
#include "../ui/GroupDiagnostics.hpp"
#include "../analysis/LevelAnalyzer.hpp"

using namespace geode::prelude;

class $modify(ProjectOasisEditorUI, EditorUI) {
    struct Fields {
        LevelEditorLayer* m_oasisEditorLayer = nullptr;
    };

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) {
            return false;
        }
        m_fields->m_oasisEditorLayer = editorLayer;

        auto buttonSprite = ButtonSprite::create(
            "OASIS",
            54,
            0,
            0.65f,
            true,
            "goldFont.fnt",
            "GJ_button_01.png",
            0.f
        );
        if (!buttonSprite) {
            log::warn("Project Oasis: editor launch button sprite could not be created.");
            return true;
        }

        auto button = CCMenuItemSpriteExtra::create(
            buttonSprite,
            this,
            menu_selector(ProjectOasisEditorUI::onOasisButton)
        );
        if (!button) {
            log::warn("Project Oasis: editor launch button could not be created.");
            return true;
        }

        auto menu = CCMenu::create();
        if (!menu) {
            log::warn("Project Oasis: editor launch menu could not be created.");
            return true;
        }

        auto const winSize = CCDirector::sharedDirector()->getWinSize();
        button->setID("project-oasis-editor-launch"_spr);
        menu->addChild(button);
        menu->setPosition(ccp(winSize.width - 52.f, winSize.height - 58.f));
        menu->setID("project-oasis-editor-menu"_spr);
        this->addChild(menu, 1000);

        log::info("Project Oasis editor launch button initialized.");
        return true;
    }

    void onOasisButton(CCObject*) {
        auto editorLayer = m_fields->m_oasisEditorLayer;
        auto objects = editorLayer ? editorLayer->getAllObjects() : nullptr;
        auto const objectCount = objects ? static_cast<int>(objects->count()) : -1;
        int triggerCount = 0;
        int groupedObjectCount = 0;
        int groupMembershipCount = 0;
        std::unordered_set<int> uniqueGroupIds;
        std::vector<oasis::GroupAssignment> groupAssignments;
        std::vector<int> triggerObjectIndices;
        std::vector<oasis::TriggerTargetAssignment> triggerTargets;
        if (objects) {
            for (unsigned int i = 0; i < objects->count(); ++i) {
                auto object = static_cast<GameObject*>(objects->objectAtIndex(i));
                if (!object) continue;
                if (object->isTrigger()) {
                    ++triggerCount;
                    triggerObjectIndices.push_back(static_cast<int>(i));
                    if (auto effect = typeinfo_cast<EffectGameObject*>(object)) {
                        if (effect->m_targetGroupID > 0) {
                            triggerTargets.push_back({
                                static_cast<int>(i), effect->m_targetGroupID
                            });
                        }
                    }
                }
                if (object->m_groups && object->m_groupCount > 0) {
                    auto const groupCount = std::min<int>(object->m_groupCount, 10);
                    bool hasRegularGroup = false;
                    for (int groupIndex = 0; groupIndex < groupCount; ++groupIndex) {
                        auto const groupId = static_cast<int>((*object->m_groups)[groupIndex]);
                        if (groupId <= 0) continue;
                        hasRegularGroup = true;
                        ++groupMembershipCount;
                        uniqueGroupIds.insert(groupId);
                        groupAssignments.push_back({static_cast<int>(i), groupId});
                    }
                    if (hasRegularGroup) ++groupedObjectCount;
                }
            }
        }
        auto selectedObjects = getSelectedObjects();
        auto const selectedCount = m_selectedObject ? 1 : (selectedObjects ? selectedObjects->count() : 0);
        auto groupDiagnostics = oasis::diagnoseGroups(groupAssignments, objectCount);\n        auto triggerTargetInspector = oasis::analyzeTriggerTargets(triggerTargets, groupAssignments);\n        auto levelAnalysis = oasis::analyzeLevel(groupDiagnostics, triggerTargetInspector);\n        auto groupDiagnostics = oasis::diagnoseGroups(groupAssignments, objectCount);
        auto triggerTargetInspector = oasis::analyzeTriggerTargets(triggerTargets, groupAssignments);
        auto levelAnalysis = oasis::analyzeLevel(groupDiagnostics, triggerTargetInspector);
        auto popup = OasisPopup::create(
            objectCount, selectedCount, triggerCount,
            static_cast<int>(uniqueGroupIds.size()),
            groupedObjectCount, groupMembershipCount,
            oasis::analyzeGroups(groupAssignments),
            std::move(groupDiagnostics),
            oasis::analyzeTriggers(std::move(triggerObjectIndices)),
            std::move(triggerTargetInspector),
            std::move(levelAnalysis),
            this, editorLayer
        );
        if (!popup) {
            FLAlertLayer::create(
                "Project Oasis",
                "The control center could not be initialized. Check the Geode log for details.",
                "OK"
            )->show();
            return;
        }

        popup->show();
    }
};
