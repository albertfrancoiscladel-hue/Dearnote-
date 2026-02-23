#include "editwindow.h"

editwindow::editwindow(QWidget *parent,QString file,QString category) :QWidget(parent){
    QJsonDocument doc=cryptreader(category+"\\"+file+".dn");
    QJsonObject obj=doc.object();
    QWidget *stat=new QWidget(this);
    QWidget *action=new QWidget(this);
    categoryname=new QLineEdit(stat);
    title=new QLineEdit(stat);
    date=new QLineEdit(stat);
    lastdate=new QLineEdit(stat);
    textzone=new QTextEdit(this);
    save=new QPushButton("save",action);
    back=new QPushButton("Go back to the menu",action);
    categoryname->setText(category);
    title->setText(file);
    lastdate->setText("Last modification: "+obj["modified"].toString());
    date->setText("Date: "+QDate::currentDate().toString());
    textzone->setHtml(obj["content"].toString());
    textzone->setUndoRedoEnabled(true);
    textzone->setAcceptRichText(true);
    QVBoxLayout *statlayout=new QVBoxLayout;
    QHBoxLayout *actionlayout=new QHBoxLayout;
    statlayout->addWidget(categoryname);
    statlayout->addWidget(title);
    statlayout->addWidget(lastdate);
    statlayout->addWidget(date);
    stat->setLayout(statlayout);
    actionlayout->addWidget(back);
    actionlayout->addWidget(save);
    action->setLayout(actionlayout);
    QVBoxLayout *finallayout= new QVBoxLayout;
    finallayout->addWidget(action);
    finallayout->addWidget(stat);
    finallayout->addWidget(textzone);
    this->setLayout(finallayout);
    connect(textzone,&QTextEdit::textChanged,this,[this](){
        alreadysaved=false;
        save->setEnabled(true);
    });
}

void editwindow::savefile(){
    QJsonObject obj;
    obj["name"]=title->text().trimmed();
    obj["content"]=textzone->toHtml();
    obj["modified"]=date->text();
    QJsonDocument doc(obj);
    cryptwriter("note",doc,categoryname->text()+"\\"+title->text()+".dn");
    alreadysaved=true;
    save->setEnabled(false);
}
