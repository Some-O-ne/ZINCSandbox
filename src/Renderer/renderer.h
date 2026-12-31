#ifndef HRendererUI
#define HRendererUI

#include <UIElements/base.h>


void Renderer_Render(struct UIElement* el);
void Renderer_RenderRoot(void);
int Renderer_SetRootElement(struct UIElement* element);
void Renderer_HandleLeftClick(struct UIElement *el, bool intercepted);
#endif/*HRendererUI*/
