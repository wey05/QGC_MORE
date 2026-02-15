#include "SimpleTest.h"
#include <QtCharts/QLineSeries>
#include<qdebug.h>

SimpleTest::SimpleTest()
{
    connect(this,&SimpleTest::valueChanged,this,&SimpleTest::_test);
}

SimpleTest::~SimpleTest()
{
}

void SimpleTest::setTest1(QString test)
{
_test1=test;
qDebug()<<test;
emit valueChanged();
}

void SimpleTest::setTest2(QString test)
{
_test2=test;
qDebug()<<test;
emit valueChanged2();
}
void SimpleTest::_test()
{
    qDebug()<<"in C++ slot";
    emit _testChanged();
}

