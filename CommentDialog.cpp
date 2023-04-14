#include "CommentDialog.h"
#include <QVBoxLayout>
#include <QLineEdit>
#include <QPushButton>

CommentDialog::CommentDialog(QWidget *parent) : QDialog(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    commentLineEdit = new QLineEdit(this);
    layout->addWidget(commentLineEdit);

    QPushButton *submitCommentButton = new QPushButton("Submit Comment", this);
    layout->addWidget(submitCommentButton);

    connect(submitCommentButton, &QPushButton::clicked, this, &CommentDialog::onSubmitCommentButtonClicked);
}

QString CommentDialog::getComment() const
{
    return commentLineEdit->text();
}

void CommentDialog::onSubmitCommentButtonClicked()
{
    accept();
}
