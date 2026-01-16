#include "mainwindow.h"

#include <QApplication>
#include <QListView>

#include "CredentialsListModel.h"
#include "CredentialsDelegate.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    //MainWindow w;
    //w.show();
    QListView *view = new QListView;
    QAbstractItemModel *model = new CredentialsListModel(view);
    CredentialsDelegate *delegate = new CredentialsDelegate(view);

    //view->setItemDelegate(delegate);
    view->setModel(model);

    //view->setEditTriggers(QAbstractItemView::);
    view->show();
    return a.exec();
}
