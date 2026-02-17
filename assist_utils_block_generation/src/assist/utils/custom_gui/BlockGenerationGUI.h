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

//struct {
//    std::string classname;
//    std::string classname;
//};

//struct CppSerialisationFactoryTag {

//    static std::string defaultHandler(void * /*data*/, const std::type_info & runtime_type) {
//        return std::string("//unknown type ") + core::helper::NameDecoder::decodeFullName(runtime_type);
//    }

//};

//// Factory pour le SAVE de n’importe quel type T
//class VisualFactory : public assist::core::TreeFactory<
//    struct VisualFactoryTag,    // Tag unique
//    BaseVisualModel*,           // RETURN
//    BaseVisualModel*            // ARGUMENT (parent)
//> {
//public:

//    class RegisterClass {
//    public:

//        RegisterClass() {}

//        template<class INTERNAL_OBJECT,class WIDGET>
//        static BaseVisualModel* create_gl(INTERNAL_OBJECT * d,BaseVisualModel * parent) {
//            auto w = new WIDGET(d,parent);
//            w->do_init();
//            return w;
//        }

//        template<class WIDGET>
//        RegisterClass add_gl() {
//            typedef typename WIDGET::INTERNAL_OBJECT INTERNAL_OBJECT;
//            VisualFactory::add<INTERNAL_OBJECT>(&create_gl<INTERNAL_OBJECT,WIDGET>);
//            return RegisterClass();
//        }

//        operator int() { return 0; }
//    };
//};


class BlockGenerationGUI : public visual::BaseCustomGUI {
public:

    BlockGenerationGUI() {
        m_selectedGroupIndex = 0;
        m_blockName = "MyBlock";
        m_namespace = "assist::generated";

        m_includeEditor.SetText(
            "#include <assist/core/model/nodes/BlockNode.h>\n"
        );

        m_selected_group = NULL;
    }

    void draw(visual::MainWindow*) override
    {
        drawGroupSelection();
        if (m_selected_group == NULL) return;

        ImGui::SameLine();drawGroupParams();

        ImGui::Separator();
        drawIncludeEditor();

        ImGui::Separator();
        drawCodePreview();
    }

private:

    // =============================
    // DATA
    // =============================

    visual::GroupNodeGui::SPtr m_selected_group;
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

    void drawGroupSelection()
    {
        using namespace assist::visual;

        std::vector<visual::GroupNodeGui::SPtr> m_groups;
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
                m_selected_group = m_groups[m_selectedGroupIndex - 1];
            } else {
                m_selected_group = NULL;
            }
        }

        ImGui::PopItemWidth();
    }


    void drawGroupParams() {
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

        if (m_autoGenerate)
            generateCodePreview();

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
        using namespace assist::core::helper;

        std::stringstream ss;

        // =============================
        // Includes
        // =============================
        ss << "#pragma once\n\n";
        ss << m_includeEditor.GetText() << "\n";

        // =============================
        // Namespace
        // =============================
        ss << "namespace " << m_namespace << " {\n\n";

        // =============================
        // Class header
        // =============================
        ss << "class " << m_blockName << " : public core::BlockNode {\n";

        // =============================
        // Members in public
        // =============================
        ss << "public:\n\n";

        const auto& childs = m_selected_group->getChilds();

        for (auto* child : childs)
        {
            if (!child) continue;

            std::string varName = child->getName();
            const std::type_info& typeInfo = child->getOwnerType();
            std::string fullClassName = NameDecoder::decodeFullClassName(typeInfo); // includes namespace

            ss << "    " << fullClassName << " & " << varName << ";\n";
        }

        ss << "\n";

        // =============================
        // Constructor header
        // =============================
        ss << "    " << m_blockName << "()\n";

        // =============================
        // Members initialization list
        // =============================
        ss << "        : ";

        bool first = true;
        for (auto* child : childs)
        {
            if (!child) continue;

            std::string varName = child->getName();

            if (!first)
                ss << ",\n          ";
            first = false;

            ss << varName << "(add_node(\"" << varName << "\"))";
        }

        ss << "\n    {\n";

        // =============================
        // Generate expose_input & expose_output
        // =============================
        ss << "        // =============================\n";
        ss << "        // Expose DATA (input/output)\n";
        ss << "        // =============================\n";

        for (auto* child : childs)
        {
            if (!child) continue;

            std::string varName = child->getName();

            ss << "        expose_input(&" << varName << ".d_data, \"" << varName << "\");\n";
            ss << "        expose_output(&" << varName << ".d_data, \"" << varName << "\");\n";
        }

        ss << "    }\n\n"; // end constructor

        // =============================
        // End class
        // =============================
        ss << "};\n\n";

        // =============================
        // End namespace
        // =============================
        ss << "} // namespace " << m_namespace << "\n";

        m_editor.SetText(ss.str());
    }




};

} // namespace assist::visual::imgui
