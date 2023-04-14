#ifndef COMMENTDIALOG_H
#define COMMENTDIALOG_H

#include <QDialog>

class QLineEdit;

class CommentDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CommentDialog(QWidget *parent = nullptr);
    QString getComment() const;

private slots:
    void onSubmitCommentButtonClicked();

private:
    QLineEdit *commentLineEdit;
};

#endif // COMMENTDIALOG_H
