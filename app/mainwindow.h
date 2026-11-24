
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <memory>

#include "userrole.h"

class QTabWidget;
class QStackedWidget;
class QWidget;

class GenerateTab;
class ReadTab;
class PosTab;
class LoginDialog;
class CredentialStore;

class ProductFileHandler;
class ProductManager;
class ProductManagerCatalog;
class OrderManager;
class BillingManager;
class OrderFileHandler;
class BillFileHandler;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(CredentialStore &credentialStore,
                        QWidget *parent = nullptr);

    ~MainWindow() override;

private:
    void showWorkspace(UserRole role);

    // Main application pages
    QStackedWidget *mainStack = nullptr;
    LoginDialog *loginPage = nullptr;
    QWidget *workspacePage = nullptr;

    // Existing POS tabs
    QTabWidget *tabs = nullptr;
    GenerateTab *generateTab = nullptr;
    ReadTab *readTab = nullptr;
    PosTab *posTab = nullptr;

    // Logged-in user's role
    UserRole authenticatedRole = UserRole::Cashier;

    // Existing business logic objects
    std::unique_ptr<ProductFileHandler> productFileHandler_;
    std::unique_ptr<ProductManager> productManager_;
    std::unique_ptr<ProductManagerCatalog> productCatalog_;
    std::unique_ptr<OrderManager> orderManager_;
    std::unique_ptr<OrderFileHandler> orderFileHandler_;
    std::unique_ptr<BillFileHandler> billFileHandler_;
    std::unique_ptr<BillingManager> billingManager_;
};

#endif // MAINWINDOW_H
