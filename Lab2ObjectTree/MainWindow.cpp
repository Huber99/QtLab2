#include "MainWindow.h"
#include <QListWidget>
#include <QListWidgetItem>
#include <QVBoxLayout>
#include <QPushButton>

MainWindow::MainWindow(QWidget* parent)
    : QWidget(parent)
{
    setWindowTitle("Task Tracker — Дерево объектов Qt");
    resize(600, 550);
    setupUi();
    qDebug() << "[CREATE] MainWindow";
}

MainWindow::~MainWindow()
{
    qDebug() << "[DESTROY] MainWindow";
}

void MainWindow::setupUi()
{
    m_rootLayout = new QVBoxLayout(this);

    // 1. Заголовок
    m_title = new LogLabel("Музыкальная коллекция — дерево объектов QObject", this);
    m_rootLayout->addWidget(m_title.data());

    // 2. Поле ввода
    m_input = new LogLineEdit(this);
    m_input->setPlaceholderText("Исполнитель — Название трека");
    m_rootLayout->addWidget(m_input.data());

    // 3. Список треков
    QListWidget* trackList = new QListWidget(this);
    trackList->setObjectName("trackList");          // было "taskList"
    m_rootLayout->addWidget(trackList);

    // Тестовые данные
    trackList->addItem("Bohemian Rhapsody — Queen");
    trackList->addItem("Imagine — John Lennon");
    trackList->addItem("Smells Like Teen Spirit — Nirvana");

    // 4. Панель действий
    m_panel = new LogPanel("Панель действий", this);
    m_rootLayout->addWidget(m_panel.data());
    m_panelLayout = new QVBoxLayout(m_panel.data());

    LogButton* addButton = new LogButton("Добавить трек", m_panel.data());          // было "Добавить задачу"
    connect(addButton, &QPushButton::clicked, this, &MainWindow::addTrack);          // было addTask

    LogButton* deleteButton = new LogButton("Удалить выбранный трек", m_panel.data()); // было "Удалить выбранную"
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteSelectedTrack); // было deleteSelectedTask

    m_movable = new LogButton("Перемещаемый виджет (в панели)", m_panel.data());
    m_panelLayout->addWidget(m_movable.data());

    // 5. Кнопки демонстрации — без изменений
    m_moveButton = new LogButton("Переместить виджет: панель <-> окно", this);
    connect(m_moveButton.data(), &QPushButton::clicked, this, &MainWindow::moveMovableWidget);
    m_rootLayout->addWidget(m_moveButton.data());

    m_deleteButton = new LogButton("Удалить панель (deleteLater)", this);
    connect(m_deleteButton.data(), &QPushButton::clicked, this, &MainWindow::deletePanel);
    m_rootLayout->addWidget(m_deleteButton.data());

    LogButton* detachButton = new LogButton("Демо setParent(nullptr)", this);
    connect(detachButton, &QPushButton::clicked, this, &MainWindow::demoDetaching);
    m_rootLayout->addWidget(detachButton);

    // 6. Статус
    m_status = new LogLabel("Статус: окно создано", this);
    m_status->setWordWrap(true);
    m_rootLayout->addWidget(m_status.data());

    m_rootLayout->addStretch();

    setStatus("Готово. Все виджеты созданы с родителями. "
        "Удаление родителя автоматически удалит детей.");
}

void MainWindow::setStatus(const QString& text)
{
    if (!m_status.isNull()) {
        m_status->setText(text);
    }
}

void MainWindow::addTrack()
{
    if (m_input.isNull()) return;
    QString text = m_input->text().trimmed();
    if (text.isEmpty()) {
        setStatus("Введите исполнителя и название трека.");
        return;
    }
    QListWidget* list = findChild<QListWidget*>("trackList");
    if (list) {
        list->addItem(text);
        m_input->clear();
        setStatus("Трек добавлена: " + text);
    }
}

void MainWindow::deleteSelectedTrack()
{
    QListWidget* list = findChild<QListWidget*>("trackList");
    if (!list) return;
    QListWidgetItem* item = list->currentItem();
    if (!item) {
        setStatus("Выберите трек для удаления.");
        return;
    }
    delete item;
    setStatus("Трек удален.");
}

void MainWindow::moveMovableWidget()
{
    if (m_movable.isNull()) {
        setStatus("Перемещаемый виджет уже уничтожен.");
        return;
    }
    if (m_panel.isNull()) {
        setStatus("Панель уже удалена. Вернуть виджет в неё невозможно.");
        return;
    }

    if (m_movable->parentWidget() == m_panel.data()) {
        // Из панели → в главное окно
        if (!m_panelLayout.isNull()) {
            m_panelLayout->removeWidget(m_movable.data());
        }
        m_movable->setParent(this);
        if (!m_rootLayout.isNull()) {
            m_rootLayout->addWidget(m_movable.data());
        }
        m_movable->setText("Перемещаемый виджет (вне панели)");
        setStatus("setParent(this): главное окно стало новым владельцем. "
            "Панель больше не удалит этот виджет автоматически.");
    }
    else {
        // Из окна → в панель
        if (!m_rootLayout.isNull()) {
            m_rootLayout->removeWidget(m_movable.data());
        }
        m_movable->setParent(m_panel.data());
        if (!m_panelLayout.isNull()) {
            m_panelLayout->addWidget(m_movable.data());
        }
        m_movable->setText("Перемещаемый виджет (в панели)");
        setStatus("Виджет снова стал ребёнком панели. "
            "Теперь он будет удалён вместе с панелью.");
    }
    m_movable->show();
    qDebug() << "[SET_PARENT] Новый владелец виджета:"
        << m_movable->parentWidget()->objectName();
}

void MainWindow::deletePanel()
{
    if (m_panel.isNull()) {
        setStatus("Панель уже удалена.");
        return;
    }

    if (!m_movable.isNull() && m_movable->parentWidget() == m_panel.data()) {
        setStatus("Панель будет удалена. Перемещаемый виджет — её ребёнок, "
            "поэтому будет уничтожен автоматически.");
    }
    else {
        setStatus("Панель будет удалена. Перемещаемый виджет не её ребёнок, "
            "поэтому останется жив.");
    }

    if (!m_deleteButton.isNull()) m_deleteButton->setEnabled(false);
    if (!m_moveButton.isNull()) m_moveButton->setEnabled(false);

    m_panel->deleteLater();
    m_panel = nullptr;
}

void MainWindow::demoDetaching()
{
    qDebug() << "[DEMO] setParent(nullptr) — отвязка от родителя";

    // Создаём временный LogPanel и двух детей
    LogPanel* tempOwner = new LogPanel("TempOwner", this);
    LogLabel* child1 = new LogLabel("Ребёнок TempOwner", tempOwner);
    LogLabel* child2 = new LogLabel("Отвязанный ребёнок TempOwner", tempOwner);

    qDebug() << "[DEMO] Количество детей tempOwner до detach:"
        << tempOwner->children().size();

    // Отвязываем второго ребёнка от родителя
    child2->setParent(nullptr);

    qDebug() << "[DEMO] Количество детей tempOwner после detach:"
        << tempOwner->children().size();

    // Удаляем владельца — child1 удалится автоматически, child2 останется
    delete tempOwner;

    // child2 теперь без владельца — удаляем вручную
    delete child2;

    setStatus("Демо setParent(nullptr) выполнено. Смотрите лог в консоли.");
}