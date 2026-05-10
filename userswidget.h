#ifndef USERSWIDGET_H
#define USERSWIDGET_H

#include "dbcomms.h"
#include "util/switchcombobox.h"
#include "util/userform.h"
#include "util/userhardwareform.h"
#include "util/userstablemodel.h"

#include <QPushButton>
#include <QWidget>
#include <QAbstractTableModel>

/*
 * TODO:
 * - get the switch selector to work
 *   (maybe move it to a new class)  +
 * - dbcomms::UsersTableData:
 *   - come up with a way to use filters +
 *   - define needed functions for the filter +-
 *   - define types for functions to use +
 *   - define a way to clear filters +
 * - use a signal to notify that the data has changed +
 * - userstablemodel::data() + 
 * - think the interaction between table model
 *   and data class through +
 * - buttons for          -- added -- implemented
 *   - clearing table&fields  -- + -- +
 *   - searching              -- + -- +-
 *   - deleting user's router -- + -- +
 *   - deleting user          -- + -- +
 */

namespace Ui {
class UsersWidget;
}

class UsersWidget : public QWidget
{
    Q_OBJECT

public:
    explicit UsersWidget(DBComms* db,
                         SwitchesListModel* swlm,
                         QWidget *parent = nullptr);
    ~UsersWidget();

private:

    Ui::UsersWidget *ui;
    UserForm* userform;
    UserHardwareForm* uhform;
    SwitchComboBox *switchSelect;
    UsersTableModel *model;

private slots:
    void updateFilters();    
    void deleteUser();
    void deleteUserHw();
    void clear();
};

#endif
