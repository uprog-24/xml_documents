#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QDomDocument>
#include <QDomElement>
#include <QFile>
#include <QDebug>
#include <QXmlStreamReader>
#include <QTreeWidgetItem>
#include <QStack>
#include <QTextEdit>
#include <QFileDialog>
#include <QMessageBox>
#include <QXmlStreamWriter>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    QString parseNode(const QDomNode &node, int indentLevel)
    {
        QString result;
        QString indent(indentLevel, ' ');

        if (node.isElement()) {
            QDomElement element = node.toElement();
            if (element.tagName() != "PurchaseOrder") {
                result += "\n" + indent + "<" + element.tagName();
            } else {
                result += indent + "<" + element.tagName();
            }

            QDomNamedNodeMap attributes = element.attributes();
                for (int i = 0; i < attributes.count(); ++i) {
                    QDomNode attribute = attributes.item(i);
                    result += " " + attribute.nodeName() + "=\"" + attribute.nodeValue() + "\"";
                }
              result += ">";

            QDomNodeList children = element.childNodes();
            for (int i = 0; i < children.count() - 1; ++i) {
                QDomNode child = children.item(i);
                result +=  parseNode(child, indentLevel + 1);
            }
            if (children.count() >= 1) {
                QDomNode child = children.item(children.count() - 1);
                result += parseNode(child, indentLevel + 1);
            }
            result += "\n" + indent + "</" + element.tagName() + ">";
        } else if (node.isText()) {
            QDomText text = node.toText();
            result += "\n" + indent + text.data();
        }
        return result;
    }

    void removeItemWithPartNumber(const QString& partNumber, QXmlStreamReader& reader, QXmlStreamWriter& writer)
    {
        while (!reader.atEnd() && !reader.hasError()) {
            reader.readNext();

            if (reader.isStartElement() && reader.name() == "Item") {
                QString currentPartNumber = reader.attributes().value("PartNumber").toString();

                if (currentPartNumber == partNumber) {
                    while (!(reader.isEndElement() && reader.name() == "Item")) {
                        reader.readNext();
                    }
                } else {
                    writer.writeCurrentToken(reader);
                }
            } else {
                writer.writeCurrentToken(reader);
            }
        }
    }

    void partNumberDel(const QString& selectedPartNumber)
    {
        QFile fileInput(nameInputFile);
        if (!fileInput.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qDebug() << "Ошибка открытия файла " << nameInputFile;
            return;
        }

        QXmlStreamReader xmlReader(&fileInput);

        QFile fileTemp(nameTempFile);
        if (!fileTemp.open(QIODevice::WriteOnly | QIODevice::Text)) {
            qDebug() << "Ошибка открытия файла " << nameTempFile;
            fileInput.close();
            return;
        }

        QXmlStreamWriter tempWriter(&fileTemp);
        tempWriter.setAutoFormatting(true);
        removeItemWithPartNumber(selectedPartNumber, xmlReader, tempWriter);

        fileInput.close();
        fileTemp.close();
    }

    void insertItemWithPartNumber(const QString& partNumber, QXmlStreamReader& reader, QXmlStreamWriter& writer)
    {
        QFile itemLibraryFile(nameLibraryFile);
            if (!itemLibraryFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
                qWarning() << "Ошибка открытия файла" << nameLibraryFile;
                return;
            }

        QXmlStreamReader itemLibraryReader(&itemLibraryFile);

        while (!reader.atEnd() && !reader.hasError()) {
            reader.readNext();
            writer.writeCurrentToken(reader);
           if (reader.isStartElement() && reader.name() == "Items") {
               reader.readNext();
                bool itemFound = false;
                  while (!itemFound && !itemLibraryReader.atEnd() && !itemLibraryReader.hasError()) {
                      if (itemLibraryReader.isStartElement() && itemLibraryReader.name() == "Item") {
                          QString currentPartNumber = itemLibraryReader.attributes().value("PartNumber").toString();
                          if (currentPartNumber == partNumber) {
                              itemFound = true;
                              while (!itemLibraryReader.atEnd() && !itemLibraryReader.hasError()) {
                                  writer.writeCurrentToken(itemLibraryReader);
                                  if (itemLibraryReader.isEndElement() && itemLibraryReader.name() == "Item") {
                                      break;
                                  }
                                  itemLibraryReader.readNext();
                              }
                              writer.writeCurrentToken(reader);
                          }
                      }
                      itemLibraryReader.readNext();
                  }

                  if (itemFound == false) {
                      QMessageBox box;
                      box.setText("Not Existed PartNumber");
                      box.exec();
                  }
            }
        }
    }

    void partNumberInsert(const QString& insertPartNumber)
    {
        QFile fileInput(nameInputFile);
        if (!fileInput.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qDebug() << "Ошибка открытия файла " << nameInputFile;
            return;
        }

        QXmlStreamReader xmlReader(&fileInput);

        QFile fileTemp(nameTempFile);
        if (!fileTemp.open(QIODevice::WriteOnly | QIODevice::Text)) {
            qDebug() << "Ошибка открытия файла " << fileTemp;
            fileInput.close();
            return;
        }

        QXmlStreamWriter tempWriter(&fileTemp);
        tempWriter.setAutoFormatting(true);

        insertItemWithPartNumber(insertPartNumber, xmlReader, tempWriter);

        fileInput.close();
        fileTemp.close();
    }

private slots:
    void on_pushButton_clicked();

    void on_pushButtonAdd_clicked();

    void on_pushButtonDelete_clicked();

    void on_pushButtonSave_clicked();

private:
    Ui::MainWindow *ui;
    int count = 0;
    QString nameInputFile;
    QString nameLibraryFile = "C:/Users/tatry/Downloads/ItemLibrary.xml.txt";
    QString nameTempFile = "C:/Users/tatry/Desktop/Output (2).txt";
    QFile *fileLibrary;
};
#endif // MAINWINDOW_H
