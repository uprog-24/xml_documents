#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pushButton_clicked()
{
    nameInputFile = QFileDialog::getOpenFileName(this, tr("Open file"), "", tr("(*.txt)"));

    QFile fileInput(nameInputFile);
    if (!fileInput.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Ошибка открытия файла " << nameInputFile;
        return ;
    }

    // DOM-модель из XML-файла
    QDomDocument doc;
    if (!doc.setContent(&fileInput)) {
        qDebug() << "Ошибка чтения файла " << nameInputFile;
        fileInput.close();
        return ;
    }
    fileInput.close();

    QDomElement root = doc.documentElement();

    QString xmlContent = parseNode(root, 0);
    ui->textEdit->setPlainText(xmlContent);

    QXmlStreamReader xmlReader;
    xmlReader.addData(ui->textEdit->toPlainText());
    QString currentNumber;
    ui->comboBoxDelete->clear();
    while (!xmlReader.atEnd()) {
        if (xmlReader.isStartElement()) {

            QStringRef elementName = xmlReader.name();
            if (elementName == "Item") {
                QXmlStreamAttributes attrs = xmlReader.attributes();
                currentNumber = attrs.value("PartNumber").toString();
                ui->comboBoxDelete->addItem(currentNumber);
            }
        }
        xmlReader.readNext();
    }
    if (xmlReader.hasError()) {
        qDebug() << xmlReader.errorString();
    }
}

void MainWindow::on_pushButtonAdd_clicked()
{
   QFile fileTemp(nameTempFile);
    if (!fileTemp.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Ошибка открытия файла " << nameTempFile;
    }

    QXmlStreamWriter tempWriter(&fileTemp);
    tempWriter.setAutoFormatting(true);
    partNumberInsert(ui->textEditAdd->toPlainText());
}

void MainWindow::on_pushButtonDelete_clicked()
{
    QFile fileTemp(nameTempFile);
    if (!fileTemp.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Ошибка открытия файла " << nameTempFile;
    }

    QXmlStreamWriter tempWriter(&fileTemp);
    tempWriter.setAutoFormatting(true);
    partNumberDel(ui->comboBoxDelete->currentText());
}

void MainWindow::on_pushButtonSave_clicked()
{
  QFile fileTemp(nameTempFile);
    if (!fileTemp.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Ошибка открытия файла " << nameTempFile;
        return;
    }

    QXmlStreamReader sourceXmlReader(&fileTemp);

    QFile fileInput(nameInputFile);
    if (!fileInput.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Ошибка открытия файла " << nameInputFile;
        fileTemp.close();
        return;
    }

    QXmlStreamWriter destinationXmlWriter(&fileInput);
    destinationXmlWriter.setAutoFormatting(true);

    while (!sourceXmlReader.atEnd() && !sourceXmlReader.hasError()) {
        sourceXmlReader.readNext();
        destinationXmlWriter.writeCurrentToken(sourceXmlReader);
    }

    fileTemp.close();
    fileInput.close();
}
