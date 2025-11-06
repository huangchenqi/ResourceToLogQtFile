#include <QGuiApplication>
#include <QCoreApplication>
#include <QQmlApplicationEngine>

/*log4qt头文件引用*/
#include "log4qt/logger.h"
#include "log4qt/basicconfigurator.h"
#include "log4qt/logmanager.h"
#include "log4qt/propertyconfigurator.h"
int main(int argc, char *argv[])
{

    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);

    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    const QUrl url(QStringLiteral("qrc:/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    engine.load(url);

    //根据制定的日志配置文件初始化日志
    //QString configPath = QCoreApplication::applicationDirPath() + "/log.conf";//app.applicationDirPath()+
    Log4Qt::PropertyConfigurator::configure("C:/Users/Lenovo/Desktop/QtTestDemo/QtTestLog4qt/log.conf");//
    Log4Qt::Logger *mylog = Log4Qt::Logger::logger("MyLog");

    mylog->debug("log debug");
    mylog->info("log info");
    mylog->warn("log warn");
    mylog->error("log error");
    mylog->fatal("log fatal");

    //测试日志滚动
    for(unsigned int i = 0; i<30000;i++){
        mylog->debug(QString::asprintf("log for qt test i=%u.",i));
    }
    //处理qt调试输出信息，将qDebug之类的信息重定向到日志
    Log4Qt::LogManager::setHandleQtMessages(true);
    qDebug("qDebug");
    qInfo("qInfo");
    qWarning("qWarning");
    qCritical("qCritical");
    qFatal("qFatal");

    //测试日志功能
//    Log4Qt::BasicConfigurator::configure();
//    Log4Qt::Logger *log = Log4Qt::Logger::rootLogger();
//    log->debug("deBug!");
//    log->info("information!");
//    log->warn("warn!");

    return app.exec();
}
