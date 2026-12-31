#ifndef HButton
#define HButton

#include <UIElements/base.h>

#define ButtonText(name) "[ " name " ]"

#define MakeButton(text,fg,bg,x,y) (UIElement){{.button={.text=ButtonText(text)}},NULL,NULL,Button,fg,bg,x,y}


#endif/*HButton*/