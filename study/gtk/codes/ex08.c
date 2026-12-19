#include <gtk/gtk.h>

static void closer_cb(GtkButton * button, GtkWindow * window) {
    gtk_window_destroy(window);
}

static void
app_activate (GApplication *app) {
    GtkWidget * win;
    GtkWidget * box;
    GtkWidget * tv;
    GtkTextBuffer * tb;
    gchar * text;
    GtkWidget * btn;

    text =
        "\'Twas brillig, and the slithy toves"
        "Did gyre and gimble in the wabe:"
        "All mimsy were the borogoves,"
        "And the mome raths outgrabe."
        "\"Beware the Jabberwock, my son!"
        "The jaws that bite, the claws that catch!"
        "Beware the Jubjub bird, and shun"
        "The frumious Bandersnatch!\""
        ;

    win = gtk_application_window_new(GTK_APPLICATION (app));
    gtk_window_set_title(GTK_WINDOW (win), "Jabberwocky");
    gtk_window_set_default_size(GTK_WINDOW (win), 800, 600);

    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_box_set_homogeneous(GTK_BOX (box), TRUE);
    gtk_window_set_child(GTK_WINDOW (win), box);

    tv = gtk_text_view_new();                             // Creating TextView
    tb = gtk_text_view_get_buffer (GTK_TEXT_VIEW (tv));   // Creating TextBuffer and assigning it to the TextView
    gtk_text_buffer_set_text(tb, text, -1);               // Setting the length to -1 apparently lets the string go wild and terminates it to NULL
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW (tv), GTK_WRAP_WORD_CHAR);
    
    btn = gtk_button_new_with_label("close");
    g_signal_connect(btn, "clicked", G_CALLBACK (closer_cb), win);

    gtk_box_append(GTK_BOX(box), tv);
    gtk_box_append(GTK_BOX(box), btn);
    
    gtk_window_set_child(GTK_WINDOW (win), box);

    gtk_window_present(GTK_WINDOW (win));
}

int
main (int argc, char **argv) {
  GtkApplication *app;
  int stat;

  app = gtk_application_new ("com.github.ToshioCP.tfv1", G_APPLICATION_DEFAULT_FLAGS);
  g_signal_connect (app, "activate", G_CALLBACK (app_activate), NULL);
  stat = g_application_run (G_APPLICATION (app), argc, argv);
  g_object_unref (app);
  return stat;
}