#include <gtk/gtk.h>

static void meet_cb(GtkButton * button) {
    g_print("Clicked!");
}

static void app_activate (GApplication *app) {
    GtkWidget * win;
    GtkWidget * btn;
    GtkWidget * label;

    win = gtk_application_window_new(GTK_APPLICATION (app));
    gtk_window_set_title(GTK_WINDOW (win), "Button Widget");
    gtk_window_set_default_size(GTK_WINDOW (win), 400, 300);

    // label = gtk_label_new ("Click me.");
    // btn = gtk_button_new_with_label(label);        // It worked at first but I guess you don't need to create the label first
    // gtk_button_set_child(GTK_BUTTON (btn), label); // I guess the function above already creates a label and sets it as a child for the button

    btn = gtk_button_new_with_label("Click me!");
    gtk_window_set_child(GTK_WINDOW (win), btn);
    g_signal_connect(btn, "clicked", G_CALLBACK(meet_cb), NULL);

    gtk_window_present(GTK_WINDOW (win));
}

int main (int argc, char **argv) {
    GtkApplication *app;
    int stat;

    app = gtk_application_new("com.myApplication.henlo", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK (app_activate), NULL);
    stat = g_application_run(G_APPLICATION (app), argc, argv);
    g_object_unref(app);
    return stat;
}