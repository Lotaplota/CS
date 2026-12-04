# GTK4, C, and Cambalache Development Roadmap

A structured, step-by-step learning path for building modern Linux desktop applications using **C**, **GTK4**, **Meson**, and **Cambalache**.

---

## Phase 1: Prerequisites & Development Environment

Before writing UI code, ensure you have a solid grasp of C fundamentals and a clean build environment.

### 1.1 C Language Refresher
- [ ] **Pointers & Memory Management:** Stack vs. heap, `malloc`/`free`, pointer casting, and function pointers (used heavily for GTK callbacks).
- [ ] **Structs & Typedefs:** Understanding how C simulates object-oriented structures.
- [ ] **Header Files & Compilation:** Understanding `.h` vs `.c` files, include guards, and compiler flags.

### 1.2 Toolchain & Environment Setup
- [ ] **Install Core Tools (Linux):** Install `gcc` (or `clang`), `pkg-config`, `meson`, `ninja-build`, and the GTK4 development headers (`libgtk-4-dev` on Debian/Ubuntu, `gtk4-devel` on Fedora, `gtk4` on Arch).
- [ ] **Install Cambalache:** Install via Flatpak (`flatpak install flathub ar.xjuan.Cambalache`) for the most up-to-date release and dependencies.
- [ ] **Verify Setup:** Run `pkg-config --cflags --libs gtk4` in your terminal to confirm GTK4 headers and libraries are discoverable.

---

## Phase 2: Pure C & GTK4 Fundamentals (No Visual Builder Yet)

Do not start with Cambalache immediately. Building your first interfaces in pure C teaches you how GTK widgets, layouts, and events actually work.

### 2.1 Application Lifecycle
- [ ] **GtkApplication:** Learn how `gtk_application_new()`, `g_application_run()`, and the `"activate"` signal work.
- [ ] **GtkApplicationWindow:** Create a top-level window attached to your application instance.

### 2.2 Layout Containers & Basic Widgets
- [ ] **Single-Child vs. Multi-Child Containers:** Understand how GTK4 removed `gtk_container_add()` in favor of widget-specific setters like `gtk_window_set_child()` and `gtk_box_append()`.
- [ ] **Core Layouts:** Practice arranging widgets using `GtkBox` (horizontal/vertical), `GtkGrid`, and `GtkHeaderBar`.
- [ ] **Common Widgets:** Work with `GtkButton`, `GtkLabel`, `GtkEntry`, `GtkSwitch`, and `GtkScrolledWindow`.

### 2.3 Signals, Callbacks & Memory
- [ ] **Connecting Signals:** Use `g_signal_connect()` and `g_signal_connect_swapped()` to respond to user actions (e.g., `"clicked"`).
- [ ] **Passing User Data:** Pass custom structs safely to callback functions without leaking memory.
- [ ] **GObject Reference Counting:** Understand `g_object_ref()`, `g_object_unref()`, and floating references (`g_object_ref_sink()`).

**Milestone Project 1:** Build a simple **Counter or Temperature Converter** app in a single `main.c` file using `GtkBox`, `GtkEntry`, `GtkButton`, and `GtkLabel`.

---

## Phase 3: Build Systems & Resource Bundling

Transition away from manual `gcc` commands to the standard GNOME/GTK build pipeline.

### 3.1 Meson & Ninja
- [ ] **Create `meson.build`:** Define your project, find the `gtk4` dependency via `dependency('gtk4')`, and build your executable.
- [ ] **Compile Workflow:** Practice `meson setup builddir` and `meson compile -C builddir`.

### 3.2 GResource System
- [ ] **Understand `.gresource.xml`:** Learn how GNOME apps bundle UI files, CSS stylesheets, and icons directly into the compiled binary.
- [ ] **Meson Integration:** Use `gnome.compile_resources()` in `meson.build` so resources recompile automatically whenever assets change.

### 3.3 Hand-Written `GtkBuilder` XML
- [ ] **Write a `.ui` File Manually:** Create a basic XML file defining a `GtkApplicationWindow`, a `GtkBox`, and a `GtkButton` with an `id` attribute.
- [ ] **Load UI in C:** Use `gtk_builder_new_from_resource()` and `gtk_builder_get_object()` to retrieve widget pointers in your C code.

**Milestone Project 2:** Refactor Milestone Project 1 to use **Meson**, bundle your hand-written `.ui` file via **GResource**, and load the interface in C.

---

## Phase 4: Visual UI Design with Cambalache

Now that you understand `GtkBuilder` XML, use Cambalache to speed up UI creation.

### 4.1 Cambalache Workspace & File Structure
- [ ] **Project (`.cmb`) vs. Export (`.ui`):** Understand that Cambalache saves its internal workspace in a `.cmb` file (SQLite-backed) and **exports** standard `.ui` files for your app. Keep both in your repository.
- [ ] **Widget Tree & Properties:** Practice adding containers, adjusting layout properties (`hexpand`, `vexpand`, margins, alignment), and setting widget IDs.

### 4.2 Connecting Cambalache UI to C
- [ ] **Application Rule:** Never put `GtkApplication` inside your Cambalache `.ui` file. Instantiate `GtkApplication` in `main.c`, and load `GtkApplicationWindow` from the `.ui` file inside the `"activate"` callback.
- [ ] **Signal Binding:** Either connect signals in C via `gtk_builder_get_object()` + `g_signal_connect()`, or define handler names in Cambalache and bind them using `GtkBuilderCScope`.

### 4.3 Styling with CSS
- [ ] **Custom CSS Classes:** Add CSS class names to widgets inside Cambalache.
- [ ] **GtkCssProvider:** Load a `style.css` file from your GResource bundle in C to customize colors, padding, and borders.

**Milestone Project 3:** Build a **To-Do List or Markdown Note Editor** with a `GtkHeaderBar`, sidebar, and custom CSS styling designed in Cambalache.

---

## Phase 5: Intermediate & Production Patterns

Level up from single-file scripts to modular, idiomatic GTK4/C architecture.

### 5.1 Composite Widget Templates (Best Practice)
- [ ] **Subclassing GObject/GtkWidget:** Learn the `G_DECLARE_FINAL_TYPE` and `G_DEFINE_TYPE` boilerplate macros in C.
- [ ] **Template Binding:** Mark a widget as a **Template** in Cambalache, export the `.ui` file, and bind XML child IDs directly to C struct members using `gtk_widget_class_set_template_from_resource()` and `gtk_widget_class_bind_template_child()`.
- [ ] **Template Callbacks:** Bind UI signals directly to C functions via `gtk_widget_class_bind_template_callback()`.

### 5.2 Actions & Menus (`GAction`)
- [ ] **GSimpleAction:** Replace ad-hoc button callbacks with application-level and window-level `GAction` entries (`app.quit`, `win.open`, etc.).
- [ ] **Keyboard Shortcuts:** Bind accelerators (e.g., `<Control>q`, `<Control>s`) to actions using `gtk_application_set_accels_for_action()`.
- [ ] **Menus:** Design `GMenu` structures in Cambalache and attach them to a `GtkMenuButton`.

### 5.3 Modern Data Views & Async Tasks
- [ ] **Modern List Views:** Learn `GListStore` and `GtkListView` (which replace the deprecated `GtkTreeView` in GTK4) for scalable lists.
- [ ] **Asynchronous I/O:** Use `GTask` or `GFile` async functions (`g_file_load_contents_async`) so file operations or network calls never freeze the UI thread.

**Milestone Project 4:** Build a complete **Multi-Tab Text Editor or Local File Browser** using custom composite widget templates, `GAction` keyboard shortcuts, and async file loading.

---

## Phase 6: Packaging & Distribution

- [ ] **GSettings Schema:** Store user preferences (window size, theme preference, recent files) using `GSettings` and `.gschema.xml`.
- [ ] **Desktop Integration:** Create a `.desktop` launcher file and application icon installed via Meson.
- [ ] **Flatpak Manifest:** Write a Flatpak JSON/YAML manifest to package your C + GTK4 application cleanly for any Linux distribution.

---

## Quick Reference: Common Pitfalls to Avoid

1. **Do not follow GTK3 tutorials:** Functions like `gtk_widget_show_all()`, `gtk_container_add()`, and `GtkTreeView` are either removed or deprecated in GTK4.
2. **Do not edit exported `.ui` files by hand after using Cambalache:** Cambalache overwrites exported `.ui` files whenever you re-export from `.cmb`. Always make UI edits inside Cambalache.
3. **Keep UI logic separate from business logic:** Use C structs/GObjects to manage application state rather than storing data inside widget labels or entries.
