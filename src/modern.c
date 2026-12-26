#include <gtk/gtk.h>

static gboolean footer(GtkWidget *page, cairo_t *cr, gpointer mask) {
  int h = gtk_widget_get_allocated_height(page);
  if (h < 420 || gtk_widget_get_allocated_width(page) < 240)
    return FALSE;
  cairo_save(cr);
  cairo_set_source_rgb(cr, 0.64, 0.70, 0.77);
  cairo_mask_surface(cr, mask, 12, h - 45);
  cairo_restore(cr);
  return FALSE;
}
static void brand(GtkWidget *image) {
  GtkWidget *book = gtk_widget_get_ancestor(image, GTK_TYPE_NOTEBOOK);
  GtkWidget *page = gtk_notebook_get_nth_page(GTK_NOTEBOOK(book), 0);
  if (!page || !gtk_widget_is_ancestor(image, page) ||
      g_object_get_data(G_OBJECT(page), "ws-brand"))
    return;
  GdkPixbuf *p = gdk_pixbuf_new_from_file(
      "/usr/lib/vmware/share/pixmaps/homepage_vmware.png", NULL);
  if (!p)
    return;
  if (gdk_pixbuf_get_width(p) == 84 && gdk_pixbuf_get_height(p) == 27) {
    cairo_surface_t *mask = gdk_cairo_surface_create_from_pixbuf(p, 1, NULL);
    g_object_set_data_full(G_OBJECT(page), "ws-brand", mask,
                           (GDestroyNotify)cairo_surface_destroy);
    g_signal_connect_after(page, "draw", G_CALLBACK(footer), mask);
  }
  g_object_unref(p);
}
static void line(cairo_t *c, double x, double y, double u, double v) {
  cairo_move_to(c, x, y);
  cairo_line_to(c, u, v);
}
static GdkPixbuf *device_icon(const char *name) {
  static const char *names[] = {"vmware-memory",
                                "cpu",
                                "drive-harddisk",
                                "media-optical",
                                "network-wired",
                                "bus-usb",
                                "audio-card",
                                "video-display",
                                "media-floppy",
                                "printer",
                                "serial-port",
                                "vtpm",
                                "scsi",
                                "user-desktop",
                                "input-mouse",
                                "input-keyboard",
                                "system-software-update",
                                "face-smile",
                                "utilities-system-monitor",
                                "application-x-vmware-vm",
                                "vm-powered-on",
                                "vm-suspended",
                                "vm-power-on",
                                "folder-open",
                                "vm-snapshot-create",
                                "vm-snapshot-autoprotect",
                                "gtk-dialog-authentication",
                                "vm-tools-install",
                                "vnc-users",
                                "gtk-execute",
                                "vmware-view-appliance",
                                "go-home",
                                NULL};
  if (!g_strcmp0(name, "computer"))
    name = "video-display";
  if (!g_strcmp0(name, "vmware-locked"))
    name = "vtpm";
  static GdkPixbuf *cache[G_N_ELEMENTS(names)];
  int k = 0;
  while (names[k] && g_strcmp0(name, names[k]))
    k++;
  if (!names[k])
    return NULL;
  if (cache[k])
    return cache[k];
  cairo_surface_t *s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 24, 24);
  cairo_t *c = cairo_create(s);
  cairo_set_source_rgb(c, .79, .84, .9);
  cairo_set_line_width(c, 2);
  cairo_set_line_cap(c, CAIRO_LINE_CAP_ROUND);
  cairo_set_line_join(c, CAIRO_LINE_JOIN_ROUND);
  switch (k) {
  case 0:
    cairo_rectangle(c, 2, 6, 20, 11);
    for (int x = 7; x <= 17; x += 5)
      line(c, x, 10, x, 13);
    for (int x = 4; x <= 20; x += 4)
      line(c, x, 17, x, 19);
    break;
  case 1:
    cairo_rectangle(c, 5, 5, 14, 14);
    cairo_rectangle(c, 9, 9, 6, 6);
    for (int x = 8; x <= 16; x += 4) {
      line(c, x, 2, x, 5);
      line(c, x, 19, x, 22);
      line(c, 2, x, 5, x);
      line(c, 19, x, 22, x);
    }
    break;
  case 2:
    line(c, 3, 14, 6, 5);
    cairo_line_to(c, 18, 5);
    cairo_line_to(c, 21, 14);
    cairo_line_to(c, 21, 19);
    cairo_line_to(c, 3, 19);
    cairo_close_path(c);
    line(c, 3, 14, 21, 14);
    line(c, 16, 16.5, 17, 16.5);
    break;
  case 3:
    cairo_arc(c, 12, 12, 9, 0, 2 * G_PI);
    cairo_new_sub_path(c);
    cairo_arc(c, 12, 12, 3, 0, 2 * G_PI);
    break;
  case 4:
    cairo_rectangle(c, 3, 4, 18, 12);
    line(c, 12, 16, 12, 20);
    line(c, 6, 20, 18, 20);
    line(c, 7, 12, 9, 12);
    break;
  case 5:
    line(c, 12, 19, 12, 3);
    line(c, 9, 6, 12, 3);
    cairo_line_to(c, 15, 6);
    line(c, 12, 16, 6, 11);
    cairo_line_to(c, 6, 9);
    line(c, 12, 14, 18, 10);
    cairo_line_to(c, 18, 8);
    cairo_new_sub_path(c);
    cairo_arc(c, 12, 20, 1.5, 0, 2 * G_PI);
    cairo_rectangle(c, 17, 7, 2, 2);
    break;
  case 6:
    line(c, 3, 9, 7, 9);
    cairo_line_to(c, 12, 5);
    cairo_line_to(c, 12, 19);
    cairo_line_to(c, 7, 15);
    cairo_line_to(c, 3, 15);
    cairo_close_path(c);
    for (int r = 5; r < 10; r += 4) {
      cairo_new_sub_path(c);
      cairo_arc(c, 12, 12, r, -.72, .72);
    }
    break;
  case 7:
    cairo_rectangle(c, 2, 4, 20, 13);
    line(c, 12, 17, 12, 21);
    line(c, 8, 21, 16, 21);
    break;
  case 8:
    cairo_rectangle(c, 4, 3, 16, 18);
    cairo_rectangle(c, 8, 3, 8, 6);
    cairo_rectangle(c, 8, 14, 8, 7);
    break;
  case 9:
    cairo_rectangle(c, 3, 9, 18, 8);
    cairo_rectangle(c, 6, 3, 12, 6);
    cairo_rectangle(c, 6, 14, 12, 7);
    break;
  case 11:
    cairo_rectangle(c, 5, 10, 14, 11);
    cairo_new_sub_path(c);
    cairo_arc(c, 12, 8, 4, G_PI, 2 * G_PI);
    line(c, 12, 14, 12, 17);
    break;
  case 13:
    cairo_rectangle(c, 3, 4, 18, 16);
    line(c, 3, 9, 21, 9);
    line(c, 9, 9, 9, 20);
    break;
  case 14:
    cairo_arc(c, 12, 9, 6, G_PI, 2 * G_PI);
    cairo_line_to(c, 18, 15);
    cairo_arc(c, 12, 15, 6, 0, G_PI);
    cairo_close_path(c);
    line(c, 12, 7, 12, 10);
    break;
  case 15:
    cairo_rectangle(c, 2, 5, 20, 14);
    for (int x = 6; x < 20; x += 4) {
      line(c, x, 9, x, 9);
      line(c, x, 12, x, 12);
    }
    line(c, 8, 16, 16, 16);
    break;
  case 16:
    line(c, 12, 3, 12, 15);
    line(c, 7, 10, 12, 15);
    cairo_line_to(c, 17, 10);
    line(c, 4, 16, 4, 20);
    cairo_line_to(c, 20, 20);
    cairo_line_to(c, 20, 16);
    break;
  case 17:
    line(c, 3, 4, 21, 4);
    cairo_line_to(c, 21, 17);
    cairo_line_to(c, 10, 17);
    cairo_line_to(c, 5, 21);
    cairo_line_to(c, 5, 17);
    cairo_line_to(c, 3, 17);
    cairo_close_path(c);
    line(c, 8, 9, 16, 9);
    line(c, 8, 13, 12, 13);
    break;
  case 18:
    line(c, 3, 13, 7, 13);
    cairo_line_to(c, 10, 5);
    cairo_line_to(c, 14, 19);
    cairo_line_to(c, 17, 11);
    cairo_line_to(c, 21, 11);
    break;
  case 19:
  case 20:
  case 21:
    cairo_set_source_rgb(c, .54, .75, .98);
    cairo_rectangle(c, 3, 4, 14, 11);
    cairo_stroke(c);
    cairo_set_source_rgb(c, .13, .19, .26);
    cairo_rectangle(c, 7, 9, 14, 11);
    cairo_fill_preserve(c);
    cairo_set_source_rgb(c, .54, .75, .98);
    cairo_stroke(c);
    if (k == 20) {
      cairo_set_source_rgb(c, .42, .88, .62);
      line(c, 12, 12, 16, 14.5);
      cairo_line_to(c, 12, 17);
      cairo_close_path(c);
      cairo_fill(c);
    }
    if (k == 21) {
      cairo_set_source_rgb(c, 1, .75, .38);
      line(c, 12, 13, 12, 16);
      line(c, 16, 13, 16, 16);
    }
    break;
  case 22:
    line(c, 12, 3, 12, 11);
    cairo_new_sub_path(c);
    cairo_arc(c, 12, 13, 8, -.94, 4.08);
    break;
  case 23:
    line(c, 3, 5, 10, 5);
    cairo_line_to(c, 12, 8);
    cairo_line_to(c, 21, 8);
    cairo_line_to(c, 21, 19);
    cairo_line_to(c, 3, 19);
    cairo_close_path(c);
    break;
  case 24:
  case 25:
    cairo_arc(c, 12, 12, 9, 0, 2 * G_PI);
    line(c, 12, 7, 12, 12);
    cairo_line_to(c, 16, 14);
    if (k == 25) {
      line(c, 3, 3, 3, 7);
      cairo_line_to(c, 7, 7);
    }
    break;
  case 26:
    cairo_arc(c, 8, 9, 5, 0, 2 * G_PI);
    line(c, 12, 12, 20, 20);
    line(c, 16, 16, 19, 13);
    break;
  case 27:
    line(c, 4, 20, 15, 9);
    cairo_new_sub_path(c);
    cairo_arc(c, 16, 8, 5, -.35, 4.38);
    cairo_line_to(c, 15, 9);
    cairo_close_path(c);
    break;
  case 28:
    cairo_arc(c, 10, 8, 4, 0, 2 * G_PI);
    cairo_new_sub_path(c);
    cairo_arc(c, 10, 21, 7, G_PI, 2 * G_PI);
    line(c, 18, 8, 22, 12);
    cairo_line_to(c, 18, 16);
    break;
  case 29:
    line(c, 3, 7, 6, 7);
    line(c, 12, 7, 21, 7);
    line(c, 3, 17, 12, 17);
    line(c, 18, 17, 21, 17);
    cairo_new_sub_path(c);
    cairo_arc(c, 9, 7, 3, 0, 2 * G_PI);
    cairo_new_sub_path(c);
    cairo_arc(c, 15, 17, 3, 0, 2 * G_PI);
    break;
  case 30:
    cairo_rectangle(c, 4, 3, 16, 18);
    for (int y = 8; y <= 16; y += 4)
      line(c, 8, y, 16, y);
    break;
  case 31:
    line(c, 4, 11, 12, 4);
    cairo_line_to(c, 20, 11);
    line(c, 6, 10, 6, 20);
    cairo_line_to(c, 18, 20);
    cairo_line_to(c, 18, 10);
    line(c, 12, 20, 12, 15);
    break;
  default:
    cairo_rectangle(c, 3, 6, 18, 12);
    for (int x = 7; x <= 17; x += 5)
      line(c, x, 11, x, 13);
    break;
  }
  cairo_stroke(c);
  cairo_destroy(c);
  cache[k] = gdk_pixbuf_get_from_surface(s, 0, 0, 24, 24);
  cairo_surface_destroy(s);
  return cache[k];
}
static void apply_device(GtkCellArea *area, GtkTreeModel *model,
                         GtkTreeIter *iter, gboolean expander,
                         gboolean expanded, GtkCellRenderer *cell) {
  gchar *name = NULL;
  g_object_get(cell, "icon-name", &name, NULL);
  GdkPixbuf *icon = device_icon(name);
  if (icon)
    g_object_set(cell, "pixbuf", icon, NULL);
  g_free(name);
}

typedef enum { WM_NONE, WM_PIN, WM_MINIMIZE, WM_RESTORE, WM_CLOSE } WindowIcon;

static WindowIcon window_icon(GtkImage *image) {
  if (gtk_image_get_storage_type(image) != GTK_IMAGE_STOCK)
    return WM_NONE;
  g_autofree char *stock = NULL;
  g_object_get(image, "stock", &stock, NULL);
  if (!g_strcmp0(stock, "vmui-wm-pin"))
    return WM_PIN;
  if (!g_strcmp0(stock, "vmui-wm-iconify"))
    return WM_MINIMIZE;
  if (!g_strcmp0(stock, "vmui-wm-restore"))
    return WM_RESTORE;
  if (!g_strcmp0(stock, "vmui-wm-close"))
    return WM_CLOSE;
  return WM_NONE;
}

static gboolean draw_window_icon(GtkWidget *w, cairo_t *cr, gpointer data) {
  WindowIcon icon = window_icon(GTK_IMAGE(w));
  GtkWidget *button = gtk_widget_get_ancestor(w, GTK_TYPE_BUTTON);
  if (icon == WM_NONE || !button)
    return FALSE;
  GtkStateFlags state = gtk_widget_get_state_flags(button);
  gboolean pinned = icon == WM_PIN && (state & GTK_STATE_FLAG_CHECKED);
  cairo_save(cr);
  cairo_translate(cr, (gtk_widget_get_allocated_width(w) - 24) / 2,
                  (gtk_widget_get_allocated_height(w) - 24) / 2);
  cairo_set_line_width(cr, 2);
  cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
  cairo_set_line_join(cr, CAIRO_LINE_JOIN_ROUND);
  if (pinned)
    cairo_set_source_rgb(cr, .52, .76, 1);
  else if (!gtk_widget_is_sensitive(w))
    cairo_set_source_rgb(cr, .46, .51, .57);
  else if (icon == WM_CLOSE && (state & GTK_STATE_FLAG_PRELIGHT))
    cairo_set_source_rgb(cr, 1, .49, .49);
  else if (state & GTK_STATE_FLAG_PRELIGHT)
    cairo_set_source_rgb(cr, .52, .76, 1);
  else
    cairo_set_source_rgb(cr, .79, .84, .9);

  switch (icon) {
  case WM_PIN:
    if (!pinned) {
      cairo_translate(cr, 12, 12);
      cairo_rotate(cr, G_PI_4);
      cairo_translate(cr, -12, -12);
    }
    line(cr, 7, 4, 17, 4);
    line(cr, 9, 4, 9, 10);
    cairo_line_to(cr, 5, 14);
    cairo_line_to(cr, 19, 14);
    cairo_line_to(cr, 15, 10);
    cairo_line_to(cr, 15, 4);
    line(cr, 12, 14, 12, 21);
    break;
  case WM_MINIMIZE:
    line(cr, 5, 16, 19, 16);
    break;
  case WM_RESTORE:
    cairo_rectangle(cr, 4, 8, 12, 12);
    line(cr, 8, 8, 8, 4);
    cairo_line_to(cr, 20, 4);
    cairo_line_to(cr, 20, 16);
    cairo_line_to(cr, 16, 16);
    break;
  case WM_CLOSE:
    line(cr, 6, 6, 18, 18);
    line(cr, 18, 6, 6, 18);
    break;
  case WM_NONE:
    break;
  }
  cairo_stroke(cr);
  cairo_restore(cr);
  return TRUE;
}

static gboolean glyph(GtkWidget *w, cairo_t *c, gpointer data) {
  if (gtk_image_get_storage_type(GTK_IMAGE(w)) != GTK_IMAGE_ICON_NAME)
    return FALSE;
  const char *name;
  gtk_image_get_icon_name(GTK_IMAGE(w), &name, NULL);
  static const char *names[] = {"vm-power-off",
                                "vm-suspend",
                                "vm-power-on",
                                "vm-restart",
                                "vm-snapshot-create",
                                "vm-snapshot-revert",
                                "vm-snapshots-manage",
                                "show-sidebar",
                                "show-thumbnail-bar",
                                "view-fullscreen",
                                "vmware-view-console",
                                "vm-settings",
                                "application-x-vmware-vm-legacy",
                                "vmware-view-appliance",
                                "view-list-icons-symbolic",
                                "view-list-details-symbolic",
                                NULL};
  int k = 0;
  while (names[k] && g_strcmp0(name, names[k]))
    k++;
  if (!names[k])
    return FALSE;
  cairo_save(c);
  cairo_translate(c, (gtk_widget_get_allocated_width(w) - 24) / 2,
                  (gtk_widget_get_allocated_height(w) - 24) / 2);
  cairo_set_line_width(c, 2);
  cairo_set_line_cap(c, CAIRO_LINE_CAP_ROUND);
  cairo_set_line_join(c, CAIRO_LINE_JOIN_ROUND);
  GtkWidget *b = gtk_widget_get_ancestor(w, GTK_TYPE_BUTTON);
  gboolean inactive =
      gtk_style_context_has_class(
          gtk_widget_get_style_context(gtk_widget_get_toplevel(w)),
          "ws-folder") &&
      gtk_widget_get_ancestor(w, GTK_TYPE_TOOLBAR) && (k < 7 || k == 10);
  if (inactive || !gtk_widget_is_sensitive(w))
    cairo_set_source_rgb(c, .46, .51, .57);
  else if (k == 2)
    cairo_set_source_rgb(c, .42, .83, .62);
  else if (b && (gtk_widget_get_state_flags(b) &
                 (GTK_STATE_FLAG_CHECKED | GTK_STATE_FLAG_PRELIGHT)))
    cairo_set_source_rgb(c, .52, .76, 1);

  else
    cairo_set_source_rgb(c, .79, .84, .9);
  switch (k) {
  case 0:
    cairo_rectangle(c, 5, 5, 14, 14);
    break;
  case 1:
    line(c, 8, 5, 8, 19);
    line(c, 16, 5, 16, 19);
    cairo_set_line_width(c, 3);
    break;
  case 2:
    line(c, 6, 4, 19, 12);
    cairo_line_to(c, 6, 20);
    cairo_close_path(c);
    break;
  case 3:
    cairo_arc(c, 12, 12, 8, 0, 3 * G_PI_2);
    cairo_curve_to(c, 15, 4, 17, 5, 19, 7);
    line(c, 14, 7, 19, 7);
    cairo_line_to(c, 19, 2);
    break;
  case 4:
    cairo_arc(c, 10, 10, 8, 1.34, 6.45);
    line(c, 10, 6, 10, 11);
    cairo_line_to(c, 13, 13);
    {
      line(c, 18, 14, 18, 22);
      line(c, 14, 18, 22, 18);
    }
    break;
  case 5: {
    cairo_arc(c, 12, 12, 8, -2.36, 2.85);
    line(c, 6, 2, 6, 7);
    cairo_line_to(c, 11, 7);
    line(c, 12, 9, 12, 13);
    cairo_line_to(c, 15, 15);
  } break;
  case 6:
    cairo_rectangle(c, 3, 3, 6, 6);
    cairo_rectangle(c, 15, 3, 6, 6);
    cairo_rectangle(c, 15, 15, 6, 6);
    line(c, 9, 6, 15, 6);
    line(c, 6, 9, 6, 18);
    cairo_line_to(c, 15, 18);
    break;
  case 7:
  case 8:
  case 10:
    cairo_rectangle(c, 2, 4, 20, 16);
    if (k == 7)
      line(c, 9, 4, 9, 20);
    if (k == 8) {
      line(c, 2, 14, 22, 14);
      line(c, 9, 14, 9, 20);
      line(c, 15, 14, 15, 20);
    }
    if (k == 10) {
      line(c, 6, 9, 9, 12);
      cairo_line_to(c, 6, 15);
      line(c, 13, 15, 17, 15);
    }
    break;
  case 11:
    line(c, 3, 7, 6, 7);
    line(c, 12, 7, 21, 7);
    line(c, 3, 17, 12, 17);
    line(c, 18, 17, 21, 17);
    cairo_new_sub_path(c);
    cairo_arc(c, 9, 7, 3, 0, 2 * G_PI);
    cairo_new_sub_path(c);
    cairo_arc(c, 15, 17, 3, 0, 2 * G_PI);
    break;
  case 12:
    line(c, 12, 16, 12, 3);
    line(c, 6, 9, 12, 3);
    cairo_line_to(c, 18, 9);
    line(c, 4, 16, 4, 20);
    cairo_line_to(c, 20, 20);
    cairo_line_to(c, 20, 16);
    break;
  case 14:
    for (int y = 4; y <= 14; y += 10)
      for (int x = 4; x <= 14; x += 10)
        cairo_rectangle(c, x, y, 6, 6);
    break;
  case 15:
    for (int y = 5; y <= 19; y += 7) {
      line(c, 3, y, 5, y);
      line(c, 9, y, 21, y);
    }
    break;
  case 13:
    cairo_rectangle(c, 3, 4, 18, 16);
    line(c, 3, 9, 21, 9);
    break;
  case 9:
    for (int i = 0; i < 4; i++) {
      line(c, 4, 9, 4, 4);
      cairo_line_to(c, 9, 4);
      cairo_translate(c, 24, 0);
      cairo_rotate(c, G_PI_2);
    }
    break;
  }
  cairo_stroke(c);
  cairo_restore(c);
  return TRUE;
}

static gboolean main_tabs(GtkWidget *w) {
  GtkWidget *book = gtk_widget_get_ancestor(w, GTK_TYPE_NOTEBOOK);
  return book && gtk_widget_get_parent(book) &&
         g_str_has_suffix(G_OBJECT_TYPE_NAME(gtk_widget_get_parent(book)),
                          "_ui_TabManager");
}

static gboolean summary_tip(GtkWidget *w, gint x, gint y, gboolean keyboard,
                            GtkTooltip *tip, gpointer data) {
  GtkTreeView *tv = GTK_TREE_VIEW(w);
  GtkTreeModel *model = NULL;
  GtkTreePath *path = NULL;
  GtkTreeIter iter;
  if (!gtk_tree_view_get_tooltip_context(tv, &x, &y, keyboard, &model, &path,
                                         &iter))
    return FALSE;
  GtkTreeViewColumn *col = gtk_tree_view_get_column(tv, 1);
  GList *cells = gtk_cell_layout_get_cells(GTK_CELL_LAYOUT(col));
  gchar *text = NULL;
  if (cells && GTK_IS_CELL_RENDERER_TEXT(cells->data)) {
    gtk_tree_view_column_cell_set_cell_data(col, model, &iter, FALSE, FALSE);
    g_object_get(cells->data, "text", &text, NULL);
  }
  gboolean ok = text && *text;
  if (ok) {
    gtk_tooltip_set_text(tip, text);
    gtk_tree_view_set_tooltip_row(tv, tip, path);
  }
  g_free(text);
  g_list_free(cells);
  gtk_tree_path_free(path);
  return ok;
}
static gboolean split_settings(gpointer data) {
  GtkWidget *w = data;
  if (!gtk_widget_get_parent(w) || gtk_widget_in_destruction(w))
    return FALSE;
  GtkWidget *scroll = gtk_widget_get_parent(w),
            *left = gtk_widget_get_parent(scroll);
  if (!left || !GTK_IS_BOX(left))
    return FALSE;
  GtkWidget *row = gtk_widget_get_parent(left);
  if (!GTK_IS_BOX(row) || !GTK_IS_NOTEBOOK(gtk_widget_get_parent(row)))
    return FALSE;
  GList *children = gtk_container_get_children(GTK_CONTAINER(row));
  GtkWidget *right = g_list_nth_data(children, 1);
  gboolean ok = g_list_length(children) == 2 && children->data == left &&
                GTK_IS_NOTEBOOK(right);
  g_list_free(children);
  if (!ok)
    return FALSE;
  GtkWidget *top = gtk_widget_get_toplevel(w);
  if (!GTK_IS_WINDOW(top))
    return FALSE;
  gtk_window_set_resizable(GTK_WINDOW(top), TRUE);
  GtkTreeView *tv = GTK_TREE_VIEW(w);
  GtkTreeViewColumn *first = gtk_tree_view_get_column(tv, 0),
                    *second = gtk_tree_view_get_column(tv, 1);
  GList *cells = gtk_cell_layout_get_cells(GTK_CELL_LAYOUT(second));
  if (cells && GTK_IS_CELL_RENDERER_TEXT(cells->data))
    g_object_set(cells->data, "ellipsize", PANGO_ELLIPSIZE_MIDDLE, "xpad", 8,
                 NULL);
  g_list_free(cells);
  gtk_tree_view_column_set_sizing(first, GTK_TREE_VIEW_COLUMN_FIXED);
  gtk_tree_view_column_set_fixed_width(first, 214);
  gtk_tree_view_column_set_min_width(first, 150);
  gtk_tree_view_column_set_resizable(first, TRUE);
  gtk_tree_view_column_set_sizing(second, GTK_TREE_VIEW_COLUMN_FIXED);
  gtk_tree_view_column_set_fixed_width(second, 100);
  gtk_tree_view_column_set_expand(second, TRUE);
  gtk_widget_set_has_tooltip(w, TRUE);
  g_signal_connect(w, "query-tooltip", G_CALLBACK(summary_tip), NULL);
  gtk_style_context_add_class(gtk_widget_get_style_context(w), "ws-settings");
  GtkWidget *pane = gtk_paned_new(GTK_ORIENTATION_HORIZONTAL);
  gtk_style_context_add_class(gtk_widget_get_style_context(pane), "ws-split");
  gtk_paned_set_wide_handle(GTK_PANED(pane), TRUE);
  g_object_ref(left);
  g_object_ref(right);
  gtk_container_remove(GTK_CONTAINER(row), left);
  gtk_container_remove(GTK_CONTAINER(row), right);
  gtk_box_pack_start(GTK_BOX(row), pane, TRUE, TRUE, 0);
  gtk_widget_set_size_request(scroll, 320, -1);
  gtk_widget_set_size_request(left, 320, -1);
  gtk_paned_pack1(GTK_PANED(pane), left, TRUE, FALSE);
  gtk_paned_pack2(GTK_PANED(pane), right, TRUE, FALSE);
  if (!g_object_get_data(G_OBJECT(top), "ws-wider")) {
    g_object_set_data(G_OBJECT(top), "ws-wider", GINT_TO_POINTER(1));
    int width, height;
    gtk_window_get_size(GTK_WINDOW(top), &width, &height);
    GdkMonitor *monitor = gdk_display_get_monitor_at_window(
        gtk_widget_get_display(top), gtk_widget_get_window(top));
    GdkRectangle area = {0};
    if (monitor)
      gdk_monitor_get_workarea(monitor, &area);
    if (area.width > width + 40)
      gtk_window_resize(GTK_WINDOW(top), MIN(width + 170, area.width - 40),
                        height);
  }
  gtk_paned_set_position(GTK_PANED(pane), 480);
  gtk_widget_show(pane);
  gtk_tree_view_set_headers_visible(tv, FALSE);
  gtk_tree_view_set_headers_visible(tv, TRUE);
  g_object_unref(left);
  g_object_unref(right);
  return FALSE;
}

static gboolean tab_icon(GtkWidget *w, cairo_t *c, gpointer data) {
  if (gtk_image_get_storage_type(GTK_IMAGE(w)) != GTK_IMAGE_ICON_NAME)
    return FALSE;
  const char *n = NULL;
  gtk_image_get_icon_name(GTK_IMAGE(w), &n, NULL);
  GdkPixbuf *p = device_icon(n);
  if (!p)
    return FALSE;
  gdk_cairo_set_source_pixbuf(c, p,
                              (gtk_widget_get_allocated_width(w) - 24) / 2,
                              (gtk_widget_get_allocated_height(w) - 24) / 2);
  cairo_paint(c);
  return TRUE;
}
static void bind_glyph(GtkWidget *w) {
  if (!g_object_get_data(G_OBJECT(w), "ws-glyph")) {
    g_object_set_data(G_OBJECT(w), "ws-glyph", GINT_TO_POINTER(1));
    g_signal_connect(w, "draw", G_CALLBACK(glyph), NULL);
  }
  gtk_image_set_pixel_size(GTK_IMAGE(w), 24);
}
static void style_power(GtkImage *image, GParamSpec *spec, gpointer data) {
  GtkWidget *b = gtk_widget_get_ancestor(GTK_WIDGET(image), GTK_TYPE_BUTTON);
  if (!b)
    return;
  const char *n = NULL;
  if (gtk_image_get_storage_type(image) == GTK_IMAGE_ICON_NAME)
    gtk_image_get_icon_name(image, &n, NULL);
  GtkStyleContext *ctx = gtk_widget_get_style_context(b);
  if (!g_strcmp0(n, "vm-power-on"))
    gtk_style_context_add_class(ctx, "ws-start");
  else
    gtk_style_context_remove_class(ctx, "ws-start");
}
static void align_actions(GtkWidget *w, gpointer data) {
  if (GTK_IS_CONTAINER(w))
    gtk_container_forall(GTK_CONTAINER(w), align_actions, NULL);
  if (!GTK_IS_IMAGE(w))
    return;
  GtkWidget *b = gtk_widget_get_ancestor(w, GTK_TYPE_BUTTON);
  if (!b || !GTK_IS_BOX(gtk_widget_get_parent(w)))
    return;
  gtk_style_context_add_class(gtk_widget_get_style_context(b), "ws-action");
  gtk_widget_set_margin_start(w, GTK_IS_TOGGLE_BUTTON(b) ? 17 : 19);
  gtk_widget_set_margin_end(w, GTK_IS_TOGGLE_BUTTON(b) ? 3 : 2);
  bind_glyph(w);
  style_power(GTK_IMAGE(w), NULL, NULL);
  g_signal_connect(w, "notify::icon-name", G_CALLBACK(style_power), NULL);
}
static gboolean vm_split(gpointer data) {
  GtkWidget *tree = data;
  if (!gtk_widget_get_parent(tree) || gtk_widget_in_destruction(tree))
    return FALSE;
  GtkWidget *ex = gtk_widget_get_ancestor(tree, GTK_TYPE_EXPANDER);
  if (!ex)
    return FALSE;
  GtkWidget *row = ex;
  while ((row = gtk_widget_get_parent(row))) {
    if (!GTK_IS_BOX(row) || gtk_orientable_get_orientation(GTK_ORIENTABLE(
                                row)) != GTK_ORIENTATION_HORIZONTAL)
      continue;
    GList *l = gtk_container_get_children(GTK_CONTAINER(row));
    GtkWidget *left = g_list_nth_data(l, 0), *sep = g_list_nth_data(l, 1),
              *right = g_list_nth_data(l, 2);
    gboolean match = g_list_length(l) == 3 && GTK_IS_SEPARATOR(sep) &&
                     gtk_widget_is_ancestor(tree, left);
    g_list_free(l);
    if (!match)
      continue;
    if (g_object_get_data(G_OBJECT(row), "ws-preview"))
      break;
    g_object_set_data(G_OBJECT(row), "ws-preview", GINT_TO_POINTER(1));
    GtkWidget *group = gtk_widget_get_parent(gtk_widget_get_parent(ex));
    if (GTK_IS_BOX(group)) {
      GList *sections = gtk_container_get_children(GTK_CONTAINER(group));
      if (sections)
        align_actions(sections->data, NULL);
      g_list_free(sections);
    }
    GtkWidget *pane = gtk_paned_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_widget_set_name(pane, "ws-preview");
    gtk_style_context_add_class(gtk_widget_get_style_context(pane), "ws-split");
    gtk_paned_set_wide_handle(GTK_PANED(pane), TRUE);
    gtk_widget_hide(sep);
    gtk_widget_set_no_show_all(sep, TRUE);
    g_object_ref(left);
    g_object_ref(right);
    gtk_container_remove(GTK_CONTAINER(row), left);
    gtk_container_remove(GTK_CONTAINER(row), right);
    gtk_box_pack_start(GTK_BOX(row), pane, TRUE, TRUE, 0);
    gtk_paned_pack1(GTK_PANED(pane), left, FALSE, FALSE);
    gtk_paned_pack2(GTK_PANED(pane), right, TRUE, TRUE);
    gtk_paned_set_position(GTK_PANED(pane), 504);
    gtk_widget_show(pane);
    g_object_unref(left);
    g_object_unref(right);
    break;
  }
  return FALSE;
}

static gboolean mapped(GSignalInvocationHint *hint, guint n, const GValue *args,
                       gpointer data) {
  GtkWidget *w = g_value_get_object(args);
  if (g_str_has_suffix(G_OBJECT_TYPE_NAME(w), "_ui_TabManager")) {
    GtkWidget *frame = gtk_widget_get_parent(w);
    if (frame && !g_strcmp0(G_OBJECT_TYPE_NAME(frame), "gtkmm__GtkAlignment"))
      g_object_set(frame, "left-padding", 0u, "right-padding", 0u,
                   "bottom-padding", 0u, NULL);
    gtk_style_context_add_class(gtk_widget_get_style_context(w), "ws-tabs");
  }
  if (g_str_has_suffix(G_OBJECT_TYPE_NAME(w), "_ui_FolderTab") ||
      g_str_has_suffix(G_OBJECT_TYPE_NAME(w), "_ui_VMTab") ||
      (GTK_IS_BOX(w) && gtk_widget_get_parent(w) &&
       g_str_has_suffix(G_OBJECT_TYPE_NAME(gtk_widget_get_parent(w)),
                        "_ui_TabManager"))) {
    GtkWidget *top = gtk_widget_get_toplevel(w);
    GtkStyleContext *ctx = gtk_widget_get_style_context(top);
    if (g_str_has_suffix(G_OBJECT_TYPE_NAME(w), "_ui_VMTab"))
      gtk_style_context_remove_class(ctx, "ws-folder");
    else
      gtk_style_context_add_class(ctx, "ws-folder");
    gtk_widget_queue_draw(top);
  }
  if (GTK_IS_IMAGE(w)) {
    GtkImage *image = GTK_IMAGE(w);
    GtkImageType type = gtk_image_get_storage_type(image);
    if (type == GTK_IMAGE_STOCK && gtk_widget_get_ancestor(w, GTK_TYPE_TOOLBAR) &&
        window_icon(image) != WM_NONE &&
        !g_object_get_data(G_OBJECT(w), "ws-window-icon")) {
      g_object_set_data(G_OBJECT(w), "ws-window-icon", GINT_TO_POINTER(1));
      GtkWidget *button = gtk_widget_get_ancestor(w, GTK_TYPE_BUTTON);
      if (button && window_icon(image) == WM_PIN)
        gtk_style_context_add_class(gtk_widget_get_style_context(button), "ws-pin");
      gtk_widget_set_size_request(w, 24, 24);
      g_signal_connect(w, "draw", G_CALLBACK(draw_window_icon), NULL);
    } else if (type == GTK_IMAGE_ICON_NAME) {
      const char *name;
      GtkIconSize size;
      gtk_image_get_icon_name(image, &name, &size);
      if ((!g_strcmp0(name, "computer") || !g_strcmp0(name, "go-home") ||
           !g_strcmp0(name, "application-x-vmware-vm") ||
           !g_strcmp0(name, "vm-powered-on") ||
           !g_strcmp0(name, "vm-suspended")) &&
          !g_object_get_data(G_OBJECT(w), "ws-tab")) {
        g_object_set_data(G_OBJECT(w), "ws-tab", GINT_TO_POINTER(1));
        g_signal_connect(w, "draw", G_CALLBACK(tab_icon), NULL);
      }
      if (size == GTK_ICON_SIZE_DIALOG && main_tabs(w)) {
        GtkWidget *button = gtk_widget_get_ancestor(w, GTK_TYPE_BUTTON);
        static const char *pairs[][2] = {
            {"vm-create", "document-new-symbolic"},
            {"vm-open", "folder-open-symbolic"},
            {"network-server-vmware", "network-server-symbolic"},
            {"help-contents-vmware", "help-about-symbolic"}};
        const char *icon = NULL;
        for (unsigned i = 0; i < G_N_ELEMENTS(pairs); i++)
          if (!g_strcmp0(name, pairs[i][0]))
            icon = pairs[i][1];
        if (button && icon) {
          if (gtk_icon_theme_has_icon(gtk_icon_theme_get_default(), icon)) {
            gtk_image_set_from_icon_name(image, icon, GTK_ICON_SIZE_DIALOG);
            gtk_image_set_pixel_size(image, 40);
          }
          GtkStyleContext *ctx = gtk_widget_get_style_context(button);
          if (!gtk_style_context_has_class(ctx, "ws-home")) {
            gtk_style_context_add_class(ctx, "ws-home");
            GtkCssProvider *css = gtk_css_provider_new();
            char *path =
                g_build_filename(g_get_user_data_dir(), "themes",
                                 "VMwareModern", "gtk-3.0", "home.css", NULL);
            if (gtk_css_provider_load_from_path(css, path, NULL))
              gtk_style_context_add_provider(ctx, GTK_STYLE_PROVIDER(css),
                                             GTK_STYLE_PROVIDER_PRIORITY_USER);
            g_free(path);
            g_object_unref(css);
          }
        }
      }
      if ((!g_strcmp0(name, "view-list-icons-symbolic") ||
           !g_strcmp0(name, "view-list-details-symbolic")) &&
          main_tabs(w)) {
        GtkWidget *b = gtk_widget_get_ancestor(w, GTK_TYPE_RADIO_BUTTON);
        if (b) {
          gtk_style_context_add_class(gtk_widget_get_style_context(b),
                                      "ws-mode");
          bind_glyph(w);
        }
      }
      if (size == GTK_ICON_SIZE_MENU) {
        if (gtk_widget_get_ancestor(w, GTK_TYPE_TOOLBAR) ||
            g_object_get_data(G_OBJECT(w), "ws-glyph")) {
          GtkWidget *b = gtk_widget_get_ancestor(w, GTK_TYPE_BUTTON);
          if (b && gtk_widget_get_ancestor(w, GTK_TYPE_TOOLBAR) &&
              (g_str_has_prefix(name, "vm-") ||
               !g_strcmp0(name, "vmware-view-console")))
            gtk_style_context_add_class(gtk_widget_get_style_context(b),
                                        "ws-vm-command");
          bind_glyph(w);
        } else if (gtk_widget_get_ancestor(w, GTK_TYPE_NOTEBOOK) ||
                   (gtk_widget_get_ancestor(w, GTK_TYPE_EVENT_BOX) &&
                    !gtk_widget_get_ancestor(w, GTK_TYPE_BUTTON)))
          gtk_image_set_pixel_size(image, 22);
      }
    } else if (type == GTK_IMAGE_PIXBUF && main_tabs(w)) {
      GdkPixbuf *p = gtk_image_get_pixbuf(image);
      if (p && gdk_pixbuf_get_has_alpha(p) &&
          !g_object_get_data(G_OBJECT(p), "ws-light") &&
          gdk_pixbuf_get_width(p) == 440 && gdk_pixbuf_get_height(p) == 30) {
        brand(w);
        GdkPixbuf *light = gdk_pixbuf_copy(p);
        guchar *pixels = gdk_pixbuf_get_pixels(light);
        for (int y = 0; y < 30; y++)
          for (int x = 0; x < 440; x++) {
            guchar *q = pixels + y * gdk_pixbuf_get_rowstride(light) +
                        x * gdk_pixbuf_get_n_channels(light);
            q[0] = x < 345 ? 236 : 113;
            q[1] = x < 345 ? 243 : 182;
            q[2] = 255;
          }
        g_object_set_data(G_OBJECT(light), "ws-light", GINT_TO_POINTER(1));
        gtk_image_set_from_pixbuf(image, light);
        g_object_unref(light);
      }
    }
  } else if (GTK_IS_TREE_VIEW(w) &&
             (gtk_tree_view_get_n_columns(GTK_TREE_VIEW(w)) == 2 ||
              (gtk_tree_view_get_n_columns(GTK_TREE_VIEW(w)) == 1 &&
               !g_strcmp0(gtk_tree_view_column_get_title(
                              gtk_tree_view_get_column(GTK_TREE_VIEW(w), 0)),
                          "Page")))) {
    GtkTreeViewColumn *col = gtk_tree_view_get_column(GTK_TREE_VIEW(w), 0);
    const char *title = gtk_tree_view_column_get_title(col);
    if ((!g_strcmp0(title, "Device") || !g_strcmp0(title, "Setting")) &&
        GTK_IS_SCROLLED_WINDOW(gtk_widget_get_parent(w)) &&
        !g_object_get_data(G_OBJECT(w), "ws-table")) {
      g_object_set_data(G_OBJECT(w), "ws-table", GINT_TO_POINTER(1));
      g_idle_add_full(G_PRIORITY_DEFAULT_IDLE, split_settings, g_object_ref(w),
                      g_object_unref);
    }
    gboolean prefs = !g_strcmp0(title, "Page");
    if (prefs) {
      GtkWidget *scroll = gtk_widget_get_parent(w);
      if (GTK_IS_SCROLLED_WINDOW(scroll)) {
        gtk_widget_set_size_request(scroll, 240, -1);
        gtk_widget_set_hexpand(scroll, FALSE);
        gtk_window_set_resizable(GTK_WINDOW(gtk_widget_get_toplevel(w)), TRUE);
        gtk_style_context_add_class(gtk_widget_get_style_context(w),
                                    "ws-prefs");
      }
    }
    if (!prefs && !g_strcmp0(gtk_tree_view_column_get_title(
                                 gtk_tree_view_get_column(GTK_TREE_VIEW(w), 1)),
                             "favorite")) {
      GtkWidget *paned = gtk_widget_get_ancestor(w, GTK_TYPE_PANED);
      if (paned)
        gtk_style_context_add_class(gtk_widget_get_style_context(paned),
                                    "ws-main");
    }
    GList *cells = gtk_cell_layout_get_cells(GTK_CELL_LAYOUT(col));
    if (cells && GTK_IS_CELL_RENDERER_PIXBUF(cells->data) &&
        !g_object_get_data(G_OBJECT(col), "ws-icons")) {
      g_object_set_data(G_OBJECT(col), "ws-icons", GINT_TO_POINTER(1));
      if (prefs || !g_strcmp0(title, "Setting") ||
          !g_strcmp0(title, "Device") ||
          !g_strcmp0(gtk_tree_view_column_get_title(
                         gtk_tree_view_get_column(GTK_TREE_VIEW(w), 1)),
                     "favorite")) {
        if (!g_strcmp0(title, "Device") &&
            gtk_widget_get_ancestor(w, GTK_TYPE_EXPANDER))
          g_idle_add_full(G_PRIORITY_DEFAULT_IDLE, vm_split, g_object_ref(w),
                          g_object_unref);
        GtkCellArea *area = gtk_cell_layout_get_area(GTK_CELL_LAYOUT(col));
        g_signal_connect_object(area, "apply-attributes",
                                G_CALLBACK(apply_device), cells->data,
                                G_CONNECT_AFTER);
      }
      gtk_style_context_add_class(gtk_widget_get_style_context(w),
                                  "ws-library");
      g_object_set(cells->data, "stock-size", GTK_ICON_SIZE_LARGE_TOOLBAR,
                   "xpad", prefs ? 8 : 3, NULL);
    }
    g_list_free(cells);
  }
  return TRUE;
}

G_MODULE_EXPORT void gtk_module_init(gint *argc, gchar ***argv) {
  if (g_strcmp0(g_get_prgname(), "vmware") ||
      g_strcmp0(g_getenv("GTK_THEME"), "VMwareModern"))
    return;
  g_type_class_ref(GTK_TYPE_WIDGET);
  g_signal_add_emission_hook(g_signal_lookup("map", GTK_TYPE_WIDGET), 0, mapped,
                             NULL, NULL);
}
