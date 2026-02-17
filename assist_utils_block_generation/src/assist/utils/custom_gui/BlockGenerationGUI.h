#pragma once

#include <memory>
#include <string>
#include <vector>
#include <set>
#include <iostream>
#include <sstream>

#include <assist/visual/imgui.h>
#include <TextEditor.h>

#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/factory/TreeFactory.h>
#include <assist/visual/NodeEditor.h>

namespace assist::visual::imgui {

class BlockGenerationGUI : public visual::BaseCustomGUI {
public:

    BlockGenerationGUI() {
        m_selectedGroupIndex = 0;
        m_blockName = "MyBlock";
        m_namespace = "assist::generated";

        m_includeEditor.SetText(
            "#include <assist/core/model/nodes/BlockNode.h>\n"
        );
    }

    void draw(visual::MainWindow*) override
    {
        bool valid = drawGroupSelection();
        if (!valid) return;

        if (m_autoGenerate)
            generateCodePreview();

        ImGui::Separator();
        drawIncludeEditor();

        ImGui::Separator();
        drawCodePreview();
    }

private:

    // =============================
    // DATA
    // =============================

    std::vector<visual::GroupNodeGui::SPtr> m_groups;
    int m_selectedGroupIndex = 0;

    std::string m_blockName;
    std::string m_namespace;

    TextEditor m_editor;          // preview code
    TextEditor m_includeEditor;   // includes raw text

    char m_blockNameBuffer[256] = "MyBlock";
    char m_namespaceBuffer[256] = "assist::generated";

    bool m_autoGenerate = true;

    // =============================
    // GROUP SELECTION (TA VERSION)
    // =============================

    bool drawGroupSelection()
    {
        using namespace assist::visual;

        m_groups.clear();

        std::vector<std::string> group_entries;
        group_entries.push_back("");

        for (auto it = NodeEditor::getContext()->getGroups().cbegin();
             it != NodeEditor::getContext()->getGroups().cend();
             ++it)
        {
            auto gui = (*it);
            if (!gui) continue;

            m_groups.push_back(gui);
            group_entries.push_back(gui->getName());
        }

        ImGui::PushItemWidth(250);

        if (visual::comboSelection(group_entries,
                                   reinterpret_cast<unsigned&>(m_selectedGroupIndex),
                                   "Select Group"))
        {
            if (m_selectedGroupIndex > 0 &&
                m_selectedGroupIndex - 1 < (int)m_groups.size())
            {
                auto selectedGroup = m_groups[m_selectedGroupIndex - 1];

                std::cout << "Selected group: "
                          << selectedGroup->getName()
                          << std::endl;
            }
        }

        ImGui::PopItemWidth();

        if (m_selectedGroupIndex == 0) return false;

        ImGui::PushItemWidth(300);

        ImGui::SameLine();
        if (ImGui::InputText("Block Name", m_blockNameBuffer, 256))
            m_blockName = m_blockNameBuffer;

        ImGui::SameLine();
        if (ImGui::InputText("Namespace", m_namespaceBuffer, 256))
            m_namespace = m_namespaceBuffer;

        ImGui::PopItemWidth();

//        if (!m_editor.IsTextChanged())
//            generateCodePreview();

        // Bouton visible uniquement si auto désactivé
        if (!m_autoGenerate) {
            ImGui::SameLine();
            if (ImGui::Button("Regenerate"))
            {
                m_autoGenerate = true;
                generateCodePreview();
            }
        } else {
            generateCodePreview();
        }

        return true;
    }

    // =============================
    // INCLUDE EDITOR
    // =============================

    void drawIncludeEditor()
    {
        if (ImGui::TreeNode("Includes"))
        {
            ImGui::Text("Paste your includes here:");

            ImVec2 size(400, 150);
            m_includeEditor.Render("IncludeEditor", size);

            ImGui::TreePop();
        }
    }

    // =============================
    // CODE PREVIEW
    // =============================

    void drawCodePreview()
    {
        ImGui::Text("Generated Code");

        ImVec2 size = ImGui::GetContentRegionAvail();
        m_editor.Render("CodeEditor", size);

        if (m_editor.IsTextChanged())
        {
            m_autoGenerate = false;
        }

        if (!m_autoGenerate)
        {
            ImGui::SameLine();
            if (ImGui::Button("Regenerate"))
            {
                m_autoGenerate = true;
                generateCodePreview();
            }
        }
    }


    // =============================
    // CODE GENERATION
    // =============================

    void generateCodePreview()
    {
        std::stringstream ss;

        ss << "#pragma once\n\n";
        ss << m_includeEditor.GetText() << "\n";
        ss << "namespace " << m_namespace << " {\n\n";
        ss << "class " << m_blockName << " : public core::BlockNode {\n";
        ss << "public:\n\n";
        ss << "    " << m_blockName << "()\n";
        ss << "    {\n";
        ss << "        // Auto-generated content\n";
        ss << "    }\n\n";
        ss << "};\n\n";
        ss << "} // namespace " << m_namespace << "\n";

        m_editor.SetText(ss.str());
    }


};

} // namespace assist::visual::imgui
