// SPDX-License-Identifier: GPL-2.0-only
#include <KCModule>
#include <KPluginFactory>
#include <QComboBox>
#include <QDir>
#include <QFile>
#include <QFormLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QLabel>
#include <QProcess>
#include <QPushButton>
#include <QRegularExpression>
#include <QTimer>
#include <QWidget>
#include <QStandardItemModel>
static QString readNode(const QString &path) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return {};
    return QString::fromUtf8(f.read(4096)).trimmed();
}
class S10 : public KCModule {
    Q_OBJECT
    QLabel *status, *stats;
    QComboBox *modes, *scale, *seconds;
    QProcess action;
    bool supported=false;
    QString connector;
    void run(QString cmd,QStringList args) {
        if (!supported || action.state()!=QProcess::NotRunning) return;
        action.start(cmd,args);
    }
    void request(QString arg) {
        run("/usr/bin/pkexec",{"/usr/lib/g973f/g973f-control",arg});
    }
    void telemetry() {
        QStringList lines;
        QDir i("/sys/bus/i2c/drivers/max77705-usbc");
        for (auto p:i.entryList({"*-0025"},QDir::Dirs)) {
            auto v=readNode(i.filePath(p+"/host_window"));
            if(!v.isEmpty()){
                const QStringList words=v.split(' ',Qt::SkipEmptyParts);
                QString state=words.contains("inhibited=1")?"таймер истёк":
                    words.contains("host=1")?"хост активен":
                    words.contains("dfp=1")?"роль согласована, хост не подтверждён":"ожидание адаптера";
                lines<<"OTG — "+state<<v;
            }
        }
        QDir cpu("/sys/devices/system/cpu/cpufreq");
        for(auto p:cpu.entryList({"policy*"},QDir::Dirs)){
            QString h=cpu.filePath(p+"/");
            lines<<p+"  "+readNode(h+"scaling_governor")+"  "+readNode(h+"scaling_cur_freq")+" кГц";
        }
        QDir dv("/sys/class/devfreq");
        for(auto p:dv.entryList(QDir::Dirs|QDir::NoDotAndDotDot)){
            if(!p.contains("18500000")&&!p.contains("1a100000")) continue;
            QString h=dv.filePath(p+"/");
            lines<<p+"  "+readNode(h+"governor")+"  "+readNode(h+"cur_freq")+" Гц\nOPP  "+readNode(h+"available_frequencies");
        }
        QDir ps("/sys/class/power_supply");
        for(auto p:ps.entryList(QDir::Dirs|QDir::NoDotAndDotDot)){
            QString h=ps.filePath(p+"/"), type=readNode(h+"usb_type");
            if(type.isEmpty()) continue;
            lines<<p+"  "+type+"  "+readNode(h+"voltage_now")+" мкВ  "+readNode(h+"current_max")+" мкА (предложение источника)";
        }
        for(auto p:ps.entryList(QDir::Dirs|QDir::NoDotAndDotDot)){
            const QString dir=ps.filePath(p+"/");
            const auto v=readNode(dir+"voltage_now"), current=readNode(dir+"current_now");
            const auto limit=readNode(dir+"input_current_limit"), temp=readNode(dir+"temp");
            if(!current.isEmpty()||!limit.isEmpty()) {
                const bool batt=readNode(dir+"type")=="Battery";
                auto val=[](const QString &s,double scale) {
                    bool ok=false;double x=s.toDouble(&ok);
                    return ok?QString::number(x/scale,'f',2):QString("—");
                };
                lines<<QString("%1 · %2   %3 В   %4 А   лимит входа %5 А   %6 °C")
                    .arg(p,batt?"батарея":"питание",val(v,1e6),val(current,1e6),val(limit,1e6),val(temp,10));
            }
        }
        QDir tc("/sys/class/typec");
        for (auto p:tc.entryList({"port*"},QDir::Dirs)) {
            if(!QRegularExpression("^port[0-9]+$").match(p).hasMatch()) continue;
            const auto h=tc.filePath(p+"/");
            lines<<p+"   "+readNode(h+"data_role")+"   "+readNode(h+"power_role")+"   "+readNode(h+"power_operation_mode");
        }
        stats->setText(lines.join("\n"));
    }
    void outputs() {
        modes->clear(); connector.clear();
        QProcess p;p.start("/usr/bin/kscreen-doctor",{"-j"});
        if(!p.waitForFinished(3500)||p.exitCode()!=0){p.kill();return;}
        auto list=QJsonDocument::fromJson(p.readAllStandardOutput()).object()["outputs"].toArray();
        for(auto data:list) {
            auto o=data.toObject();
            QString name=o["name"].toString();
            if(!o["connected"].toBool()||!o["enabled"].toBool()||
               !QRegularExpression("^DSI-[0-9]+$").match(name).hasMatch()) continue;
            if(!connector.isEmpty()){connector.clear();modes->clear();return;}
            connector=name;
            for(auto item:o["modes"].toArray()){
                auto m=item.toObject(); auto size=m["size"].toObject();QString id=m["id"].toString();
                if(!QRegularExpression("^[0-9A-Za-z_-]+$").match(id).hasMatch()) continue;
                modes->addItem(QString("%1 × %2   %3 Гц").arg(size["width"].toInt()).arg(size["height"].toInt()).arg(m["refreshRate"].toDouble(),0,'f',2),id);
                if(id==o["currentModeId"].toString())modes->setCurrentIndex(modes->count()-1);
            }
        }
    }
public:
    explicit S10(QObject *parent,const KPluginMetaData &data):KCModule(qobject_cast<QWidget *>(parent),data) {
        auto form=new QFormLayout(widget());
        form->setRowWrapPolicy(QFormLayout::WrapLongRows);
        status=new QLabel;stats=new QLabel;
        status->setTextFormat(Qt::PlainText);stats->setTextFormat(Qt::PlainText);
        status->setWordWrap(true);stats->setWordWrap(true);
        QFile dt("/sys/firmware/devicetree/base/compatible");
        supported=dt.open(QIODevice::ReadOnly)&&dt.readAll().split('\0').contains("samsung,beyond1lte");
        form->addRow(status);
        if(!supported){status->setText("Требуется SM-G973F с описанием beyond1lte");return;}
        auto button=[&](QString text,auto fn){auto b=new QPushButton(text);connect(b,&QPushButton::clicked,this,fn);return b;};
        seconds=new QComboBox;
        for(int n=1;n<=30;++n)seconds->addItem(QString::number(n)+" мин",QString::number(60*n));
        seconds->setCurrentIndex(14);
        form->addRow("OTG без устройств",seconds);
        form->addRow(button("Включить таймер OTG",[this]{request(seconds->currentData().toString());}),
                     button("Вернуть авторежим",[this]{request("0");}));
        auto note=new QLabel("Нужна согласованная роль хоста. Пока подключено USB-устройство, таймер простоя сбрасывается. Зарядкой управляет MAX77705.");
        note->setWordWrap(true);form->addRow(note);
        form->addRow(button("CPU по нагрузке",[this]{request("schedutil");}),
                     button("Экономия CPU",[this]{request("powersave");}));
        form->addRow(button("GPU по таблице S10",[this]{request("s10_steps");}),
                     button("GPU по умолчанию",[this]{request("simple_ondemand");}));
        modes=new QComboBox;scale=new QComboBox;outputs();
        for(double v:{1.,1.25,1.5,1.75,2.,2.5,3.})
            scale->addItem(QString("%1%  ≈ %2 × %3").arg(qRound(v*100)).arg(qRound(1440/v)).arg(qRound(3040/v)),QString::number(v));
        form->addRow("Режимы дисплея DSI",modes);
        form->addRow(button("Применить режим из списка",[this]{
            const QString id=modes->currentData().toString(),orig=connector;
            outputs();
            if(!id.isEmpty()&&!connector.isEmpty()&&orig==connector&&modes->findData(id)>=0)
                run("/usr/bin/kscreen-doctor",{"output."+connector+".mode."+id});
            else status->setText("Список режимов изменился. Обновите выбор.");
        }));
        form->addRow(button("Настроить разрешение и частоту в KDE",[]{QProcess::startDetached("/usr/bin/kcmshell6",{"kcm_kscreen"});}));
        form->addRow("Масштаб рабочего стола",scale);
        form->addRow(button("Изменить логическое разрешение",[this]{
            if(!connector.isEmpty())run("/usr/bin/kscreen-doctor",{"output."+connector+".scale."+scale->currentData().toString()});
            else status->setText("Нет единственного активного DSI");
        }));
        form->addRow(button("Обновить режимы",[this]{outputs();telemetry();}));
        form->addRow(stats);
        connect(&action,&QProcess::errorOccurred,this,[this]{status->setText(action.errorString());});
        connect(&action,&QProcess::finished,this,[this](int rc,QProcess::ExitStatus exit){
            QString t=QString::fromUtf8(action.readAllStandardOutput()+action.readAllStandardError()).trimmed();
            status->setText((rc||exit!=QProcess::NormalExit?"Ошибка  ":"Команда завершена  ")+t.left(512));
            outputs();telemetry();
        });
        telemetry();
        auto timer=new QTimer(this);connect(timer,&QTimer::timeout,this,&S10::telemetry);timer->start(3000);
    }
};
K_PLUGIN_CLASS_WITH_JSON(S10,"g973f.json")
#include "kcm.moc"
