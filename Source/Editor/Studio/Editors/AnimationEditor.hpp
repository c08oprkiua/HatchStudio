#pragma once

#include <Studio/Editors/ResourceEditor.hpp>
#include <UI/Controls/SplitContainer.hpp>

struct AnimationEditor : Studio::ResourceEditor {

    SplitContainer *SplitA;
    SplitContainer *SplitB;


    virtual void New();
    virtual bool Open();
    virtual bool Save();
    virtual int GetEditorType();

    AnimationEditor();
    ~AnimationEditor();

};
