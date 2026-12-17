#include "keyboard_window.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QVBoxLayout>

using pve::KeyBoardWindow;

KeyBoardWindow::KeyBoardWindow(QWidget* parent) : QWidget(parent) {
	const int keyboard_width = 1160;
	resize(keyboard_width, 710);
    setWindowTitle("Грустная Клавиатура");
	
	QPixmap pixmap("img/grustnii-smail.png");
	image = new QLabel(this);
	image->setFixedSize(200, 200);
	image->setPixmap(pixmap);
	image->setScaledContents(true);
	
	QHBoxLayout* smail_layout = new QHBoxLayout();
	smail_layout->addWidget(image);

    display = new QLineEdit();
	display->setMinimumHeight(80);
	display->setFont(QFont("Roboto", 40));
    display->setReadOnly(true);
	display->setFocusPolicy(Qt::NoFocus);
	display->setText("Помоги мне заработать лучше...");

	keyboard = new KeyBoard(keyboard_width);

    QVBoxLayout* main_layout = new QVBoxLayout(this);
	main_layout->addLayout(smail_layout);
    main_layout->addWidget(display);
    main_layout->addWidget(keyboard);

	connect(keyboard, &KeyBoard::key_clicked, this, &KeyBoardWindow::process_key);
	connect(keyboard, &KeyBoard::backspace_clicked, this, &KeyBoardWindow::on_backspace_clicked);
	connect(keyboard, &KeyBoard::enter_clicked, this, &KeyBoardWindow::on_enter_clicked);
	connect(keyboard, &KeyBoard::space_clicked, this, &KeyBoardWindow::on_space_clicked);
}

void KeyBoardWindow::keyPressEvent(QKeyEvent* event) {
	const int key = event->nativeVirtualKey();
	process_key(key);
}

void KeyBoardWindow::process_key(const int key) {
	if (keyboard->is_key_allowed(key)) {
		cheer_up();
		display->setText(display->text() + keyboard->get_key_text(key));
		keyboard->animate_button(key);
	}
}

void KeyBoardWindow::on_backspace_clicked() {
	cheer_up();
	QString text = display->text();
	text.chop(1);
	display->setText(text);
	keyboard->animate_backspace();
}

void KeyBoardWindow::on_enter_clicked() {
	cheer_up();
	display->clear();
	keyboard->animate_enter();
}

void KeyBoardWindow::on_space_clicked() {
	cheer_up();
	display->setText(display->text() + " ");
	keyboard->animate_space();
}

void KeyBoardWindow::cheer_up() {
	if (display->text() == "Помоги мне заработать лучше...") {
		display->clear();
		image->setPixmap(QPixmap("img/veselii-smail.png"));
		setWindowTitle("Весёлая Клавиатура");
	}
}
