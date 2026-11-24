
#include <QApplication>
#include <QDir>
#include <QStandardPaths>
#include <QMessageBox>

#include "mainwindow.h"
#include "credentialstore.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QApplication::setApplicationName("Counterpoint");
    QApplication::setOrganizationName("Counterpoint");

    const QString appDataPath =
        QStandardPaths::writableLocation(
            QStandardPaths::AppDataLocation
            );

    if (!QDir().mkpath(appDataPath)) {
        QMessageBox::critical(
            nullptr,
            "Startup Error",
            "Could not create the application data directory."
            );
        return 1;
    }

    const QString credentialsPath =
        QDir(appDataPath).filePath("credentials.txt");

    CredentialStore credentialStore(credentialsPath);

    MainWindow window(credentialStore);
    window.show();

    return app.exec();
}
