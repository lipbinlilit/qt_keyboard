#pragma once

#include <cstddef>

#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QWidget>

#include "keyboard.hpp"

namespace pve {
	class KeyBoardWindow : public QWidget {
		Q_OBJECT
		private:
			QLabel* image;
			QLineEdit* display;
			KeyBoard* keyboard;

		public:
			KeyBoardWindow(QWidget* parent = nullptr);
			
		protected:
			void keyPressEvent(QKeyEvent* event) override;

		private slots:
			void process_key(const int key);
			void on_backspace_clicked();
			void on_enter_clicked();
			void on_space_clicked();

		private:
			void cheer_up();
	};
}
