/* header file for simplot users */

#ifndef _SIMPLOT_H_
#define _SIMPLOT_H_

#ifdef linux
#include <X11/Xlib.h>
#include <xview/xview.h>
#include <xview/canvas.h>
#include <xview/panel.h>
#include <xview/xv_xrect.h>
void P_event(Xv_Window window, Event *event);
#endif

#include <simpltsy.h>
#endif

// $Id$
