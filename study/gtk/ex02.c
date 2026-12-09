#include <gtk/gtk.h>

static void app_activate (GApplication *app, gpointer *user_data) {
    g_print ("GtkApplication is activated.\n");
}

int main (int argc, char **argv) {
    GtkApplication *app;
    int stat;

    app = gtk_application_new("com.github.ToshioCP.pr2", G_APPLICATION_DEFAULT_FLAGS); // Sets the instance of the application
    g_signal_connect(app, "activate", G_CALLBACK (app_activate), NULL); // Connects the aplication to the signal
    stat = g_application_run(G_APPLICATION(app), argc, argv);           // Runs the application by setting the stat variable as the return value of the run function
    g_object_unref(app);
    
    return stat;
}

