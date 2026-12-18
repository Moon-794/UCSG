#ifndef U_UI_OBJECT
#define U_UI_OBJECT

#include <string>
#include <list>

#include "Engine/UI/rect.hpp"

namespace UI
{
    struct UIElement
    {
        virtual void Update();
        Rect rect;
    };

    class Image : public UIElement
    {
        unsigned int textureID;

        void Update() override
        {
            //do nothing
        }
    };
}


// 1. Get freetype to generate a high quality font atlas
// 2. For each character, store it's position and size, and uv coordinates in the atlas
// 3. Each UITextElement has a mesh, that is procedurally generated using glyph data and UV coordinates
// 4. Should each UIElement have a mesh in it's object? Yes, probably.
// 5. How should primitives be handled?

// Also where the hell do primitives get stored
// Generate a mesh for a quad, somewhere
// Store the quad... somewhere
// Renderer will eventually have a DrawGUI(Canvas canvas) where canvas contains a list of all UI Elements

// Broad categories: Quad for images, buttons etc ------ UITextElement custom

//What does canvas object need?
// List of all UI elements (smart pointers to allow for polymorphism)
// I think thats it?

// UIElement
// Rect, containing: position size
// Anchors, how it should move when the screen moves
// Parent
// Children
// isEnabled, don't draw if not

// UI_Image : UIElement
// Sprite to draw

#endif