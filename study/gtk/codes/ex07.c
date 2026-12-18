#include <gtk/gtk.h>

static void meet_cb(GtkButton * button) {
    const char * s;
    s = gtk_button_get_label(button);

    if (g_strcmp0(s, "Hello!") == 0) {
        gtk_button_set_label(button, "Bye!");
    } else {
        gtk_button_set_label(button, "Hello!");
    }
}

static void close_cb(GtkButton * button, GtkWindow * window) {
    gtk_window_destroy(window);
}

static void app_activate (GApplication *app) {
    GtkWidget * win;
    GtkWidget * box;
    GtkWidget * btn1;
    GtkWidget * btn2;

    win = gtk_application_window_new(GTK_APPLICATION (app));
    gtk_window_set_title(GTK_WINDOW (win), "The button closes the window");
    gtk_window_set_default_size(GTK_WINDOW (win), 400, 300);

    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_box_set_homogeneous(GTK_BOX (box), TRUE);
    gtk_window_set_child(GTK_WINDOW (win), box);

    btn1 = gtk_button_new_with_label("Hello!");
    g_signal_connect(btn1, "clicked", G_CALLBACK(meet_cb), NULL);

    btn2 = gtk_button_new_with_label("Closer");
    g_signal_connect(btn2, "clicked", G_CALLBACK(close_cb), win);

    gtk_box_append(GTK_BOX (box), btn1);
    gtk_box_append(GTK_BOX (box), btn2);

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