#ifndef HRBaseUI
#define HRBaseUI

#include <SDL2/SDL.h>
#include <stdbool.h>
#include <array.h>
#include <Screens/Editor/textbuffer.h>

enum UIElementType {
    Container,
    Label,
    Button,
    Box,
    VAligner,
    CodeLabel /*basically the core of the editor*/
};

union element_data {
  struct {
    char *text;
  } label;
  struct {
    char *text;
    bool (*OnClick)(unsigned char x,unsigned char y);
  } button;
  struct{
    struct UIElement *array(children);
  } container;
  struct {
    struct UIElement* content;
    unsigned char width;
    unsigned char height;
    char* title;
  } box;
  struct {
    struct UIElement *array(children);
  } valigner;
  struct {
    struct TextBuffer *buf;
    unsigned int startIndex;
    unsigned int startY;  
    unsigned char startX;
    
  } codelabel;
};

struct UIElement {
    union element_data data;
    struct UIElement* parent; 
    enum UIElementType type;
    unsigned char fg;
    unsigned char bg;
    unsigned char x;
    unsigned char y;

};

#define children_array(size,...) make_static_array(size*2,size,struct UIElement*,__VA_ARGS__)

#endif/*HRBaseUI*/
