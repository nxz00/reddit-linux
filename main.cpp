#include <QtWidgets>
#include <QWebEngineView>
#include <QWebEngineProfile>
#include <QWebEngineNewWindowRequest>

static bool internal(const QUrl &u) {
    return u.isValid() && u.scheme()=="https" && u.port(443)==443 &&
           u.userInfo().isEmpty() && (u.host()=="reddit.com" || u.host().endsWith(".reddit.com"));
}

static void external(const QUrl &u) {
    if (u.isValid() && (u.scheme()=="https" || u.scheme()=="http") && !u.host().isEmpty())
        QDesktopServices::openUrl(u);
}

class Page final : public QWebEnginePage {
public:
    using QWebEnginePage::QWebEnginePage;
    bool acceptNavigationRequest(const QUrl &u, NavigationType type, bool main) override {
        if (!main || internal(u)) return true;
        if (type==NavigationTypeLinkClicked) external(u);
        return false;
    }
};

static QString storage() {
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
}

static bool saveText(const QString &dir, const QString &text) {
    if (text.trimmed().isEmpty() || !QDir().mkpath(dir)) return false;
    QSaveFile file(dir+"/"+QUuid::createUuid().toString(QUuid::WithoutBraces)+".txt");
    QByteArray data=text.toUtf8();
    return file.open(QIODevice::WriteOnly) &&
           file.setPermissions(QFile::ReadOwner|QFile::WriteOwner) &&
           file.write(data)==data.size() && file.commit();
}

static bool library(QWidget *parent, const QString &dir, bool test=false) {
    QDialog dialog(parent);
    const bool de=QLocale().language()==QLocale::German;
    dialog.setWindowTitle("Reddit · Offline");
    dialog.resize(940,600);
    auto layout=new QVBoxLayout(&dialog);
    layout->setContentsMargins(20,18,20,16);
    layout->setSpacing(12);
    auto heading=new QLabel(de?"Offline lesen":"Read offline");
    auto font=heading->font();
    font.setPointSize(18);
    font.setBold(true);
    heading->setFont(font);
    layout->addWidget(heading);
    auto search=new QLineEdit;
    search->setClearButtonEnabled(true);
    search->setPlaceholderText(de?"Titel durchsuchen (Strg+F)":"Search titles (Ctrl+F)");
    layout->addWidget(search);
    auto split=new QSplitter;
    auto list=new QListWidget;
    list->setWordWrap(true);
    list->setSpacing(4);
    list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto reader=new QPlainTextEdit;
    reader->setReadOnly(true);
    reader->document()->setDocumentMargin(16);
    split->addWidget(list);
    split->addWidget(reader);
    split->setSizes({290,610});
    split->setChildrenCollapsible(false);
    layout->addWidget(split,1);
    auto row=new QHBoxLayout;
    layout->addLayout(row);
    auto count=new QLabel;
    row->addWidget(count);
    row->addStretch();
    auto remove=new QPushButton(de?"Löschen":"Delete");
    auto close=new QPushButton(de?"Schließen":"Close");
    remove->setAutoDefault(false);
    close->setAutoDefault(false);
    row->addWidget(remove);
    row->addWidget(close);
    QObject::connect(close,&QPushButton::clicked,&dialog,&QDialog::accept);
    QObject::connect(new QShortcut(QKeySequence::Find,&dialog),&QShortcut::activated,search,[=]{
        search->setFocus();
        search->selectAll();
    });
    QObject::connect(list,&QListWidget::currentItemChanged,&dialog,[=](QListWidgetItem *item){
        reader->clear();
        remove->setEnabled(item!=nullptr);
        if (!item) return;
        QFile file(item->data(Qt::UserRole).toString());
        if (file.open(QIODevice::ReadOnly)) reader->setPlainText(QString::fromUtf8(file.readAll()));
        else reader->setPlainText(file.errorString());
    });
    for (const auto &info : QDir(dir).entryInfoList({"*.txt"},QDir::Files|QDir::NoSymLinks,QDir::Time)) {
        QFile f(info.absoluteFilePath());
        if (!f.open(QIODevice::ReadOnly)) continue;
        auto title=QString::fromUtf8(f.readLine(512)).simplified();
        auto item=new QListWidgetItem(title,list);
        item->setToolTip(Qt::convertFromPlainText(title));
        item->setData(Qt::UserRole,info.absoluteFilePath());
    }
    auto filter=[=]{
        int first=-1, matches=0;
        for (int i=0;i<list->count();++i) {
            auto item=list->item(i);
            bool show=item->text().contains(search->text().trimmed(),Qt::CaseInsensitive);
            item->setHidden(!show);
            if (show) {
                if (first<0) first=i;
                ++matches;
            }
        }
        count->setText(QString("%1 / %2").arg(matches).arg(list->count()));
        list->setCurrentRow(first);
        remove->setEnabled(matches>0);
        if (!matches) {
            reader->clear();
            reader->setPlaceholderText(list->count() ?
                (de?"Keine Treffer":"No matches") :
                (de?"Markiere online Text auf Reddit und speichere ihn mit Strg+S.":
                    "Select text on Reddit and press Ctrl+S to read it offline."));
        }
    };
    QObject::connect(search,&QLineEdit::textChanged,&dialog,filter);
    QObject::connect(remove,&QPushButton::clicked,&dialog,[&]{
        auto item=list->currentItem();
        if (item && QMessageBox::question(&dialog,"Reddit",de?"Gespeicherten Text löschen?":"Delete saved text?",
                                          QMessageBox::Yes|QMessageBox::No,QMessageBox::No)==QMessageBox::Yes) {
            if (QFile::remove(item->data(Qt::UserRole).toString())) {
                delete item;
                filter();
            } else QMessageBox::warning(&dialog,"Reddit",de?"Löschen fehlgeschlagen.":"Could not delete file.");
        }
    });
    filter();
    if (test) {
        search->setText("missing");
        if (remove->isEnabled() || !reader->toPlainText().isEmpty()) return false;
        search->setText("über");
        return remove->isEnabled() && reader->toPlainText()=="Über Linux\n\nOffline";
    }
    dialog.exec();
    return true;
}

int main(int argc,char **argv) {
    if (argc==2 && QByteArray(argv[1])=="--test") {
        QTemporaryDir d;
        if (!internal(QUrl("https://www.reddit.com/r/linux/")) ||
            internal(QUrl("https://reddit.com.evil.example")) ||
            internal(QUrl("https://reddit.com@evil.example")) ||
            internal(QUrl("file:///etc/passwd")) || internal(QUrl("http://reddit.com")) ||
            !d.isValid() || saveText(d.path()," ") || !saveText(d.path(),"Grüße")) return 1;
        QFile file(QDir(d.path()).entryInfoList(QDir::Files).value(0).absoluteFilePath());
        return !(file.open(QIODevice::ReadOnly) && file.readAll()==QString("Grüße").toUtf8());
    }
    QApplication app(argc,argv);
    app.setApplicationName("reddit-linux");
    app.setDesktopFileName("reddit-linux");
    const QString dir=storage()+"/offline";
    const QString icon=storage()+"/reddit.png";
    if (QFile::exists(icon)) app.setWindowIcon(QIcon(icon));
    if (app.arguments().contains("--offline-test")) {
        QTemporaryDir tmp;
        return !(tmp.isValid() && saveText(tmp.path(),"Über Linux\n\nOffline") &&
                 saveText(tmp.path(),"Other") && library(nullptr,tmp.path(),true));
    }
    if (app.arguments().contains("--offline")) {
        library(nullptr,dir);
        return 0;
    }
    QWebEngineProfile profile("Reddit");
    QMainWindow window;
    window.setWindowTitle("Reddit");
    window.resize(1220,820);
    auto view=new QWebEngineView(&window);
    auto page=new Page(&profile,view);
    view->setPage(page);
    window.setCentralWidget(view);
    QObject::connect(view,&QWebEngineView::iconChanged,&window,[&](const QIcon &i){
        if (!internal(view->url()) || i.isNull()) return;
        window.setWindowIcon(i);
        QDir().mkpath(storage());
        i.pixmap(64,64).save(icon);
    });
    QObject::connect(page,&QWebEnginePage::newWindowRequested,&window,[&](QWebEngineNewWindowRequest &r){
        if (!r.isUserInitiated()) return;
        if (internal(r.requestedUrl())) view->load(r.requestedUrl());
        else external(r.requestedUrl());
    });
    auto menu=new QMenu(&window);
    auto action=[&](QString name,QString keys,auto fn){
        auto a=menu->addAction(name);
        a->setShortcut(QKeySequence(keys));
        window.addAction(a);
        QObject::connect(a,&QAction::triggered,&window,fn);
    };
    action("Back","Alt+Left",[=]{view->back();});
    action("Forward","Alt+Right",[=]{view->forward();});
    action("Home","Alt+Home",[=]{view->load(QUrl("https://www.reddit.com/"));});
    action("Reload","Ctrl+R",[=]{view->reload();});
    action("Save selection offline","Ctrl+S",[&]{
        if (!internal(view->url()) || view->selectedText().trimmed().isEmpty()) {
            QMessageBox::information(&window,"Reddit","Select text on Reddit first."); return;
        }
        QString text=view->title()+"\n"+view->url().toString(QUrl::RemoveQuery|QUrl::RemoveFragment)+"\n\n"+view->selectedText();
        if (saveText(dir,text)) window.statusBar()->showMessage("Saved offline · Ctrl+O",3000);
        else QMessageBox::warning(&window,"Reddit","Could not save text.");
    });
    action("Offline library","Ctrl+O",[&]{library(&window,dir);});
    action("Zoom in","Ctrl++",[=]{view->setZoomFactor(qMin(3.0,view->zoomFactor()+0.1));});
    action("Zoom out","Ctrl+-",[=]{view->setZoomFactor(qMax(0.5,view->zoomFactor()-0.1));});
    action("Reset zoom","Ctrl+0",[=]{view->setZoomFactor(1.0);});
    action("Menu","F1",[&]{menu->popup(window.mapToGlobal(QPoint(10,10)));});
    QObject::connect(window.statusBar(),&QStatusBar::messageChanged,&window,[&](QString message){
        window.statusBar()->setVisible(!message.isEmpty());
    });
    window.statusBar()->hide();
    QObject::connect(view,&QWebEngineView::loadFinished,&window,[&](bool ok){
        if (app.arguments().contains("--smoke-test")) {
            QTimer::singleShot(5000, page, [&,ok]{
            qInfo() << view->title() << view->url().host();
            page->toPlainText([&app,ok](const QString &body){
                qInfo() << "Loaded:" << ok << "characters:" << body.size();
                app.exit(ok && body.size()>250 ? 0 : 1);
            });
            });
        }
        if (!ok) window.statusBar()->showMessage("Load failed · Ctrl+O offline library · Ctrl+R retry");
        else window.statusBar()->clearMessage();
    });
    if (app.arguments().contains("--smoke-test")) QTimer::singleShot(30000,&app,[&]{app.exit(2);});
    window.show();
    view->load(QUrl("https://www.reddit.com/"));
    return app.exec();
}
