// This file is part of Desktop App Toolkit,
// a set of libraries for developing nice desktop applications.
//
// For license and copyright information please follow this link:
// https://github.com/desktop-app/legal/blob/master/LEGAL
//
#pragma once

#include "styles/style_basic.h"

#include <QtGui/QPainter>
#include <memory>

class QWidget;

namespace Ui {

void DrawTextLeft(
	QPainter &p,
	int x,
	int y,
	int outerWidth,
	const QString &text,
	int textWidth = -1);
void DrawTextRight(
	QPainter &p,
	int x,
	int y,
	int outerWidth,
	const QString &text,
	int textWidth = -1);
void DrawPixmapLeft(
	QPainter &p,
	int x,
	int y,
	int outerWidth,
	const QPixmap &pixmap);
void DrawPixmapLeft(
	QPainter &p,
	QPoint position,
	int outerWidth,
	const QPixmap &pixmap);
void DrawPixmapLeft(
	QPainter &p,
	QRect target,
	int outerWidth,
	const QPixmap &pixmap,
	QRect source);
void DrawPixmapRight(
	QPainter &p,
	int x,
	int y,
	int outerWidth,
	const QPixmap &pixmap);

} // namespace Ui

namespace Ui {

// Scope for offscreen renders whose painter has no QWidget paint device.
class BackgroundRenderScope {
public:
	virtual ~BackgroundRenderScope() = default;
};
inline std::unique_ptr<BackgroundRenderScope> (*BackgroundRenderOverride)(
	QWidget*, QTransform) = nullptr;

using BackgroundBrushResolver = QBrush (*)(
	const QPainter &p,
	const QBrush &brush,
	const style::color *source);
inline thread_local BackgroundBrushResolver BackgroundBrushOverride = nullptr;
inline bool (*BackgroundUsesDeviceCoordinates)(QWidget*) = nullptr;

inline QBrush ResolveBackgroundBrush(
		const QPainter &p,
		const QBrush &brush,
		const style::color *source = nullptr) {
	return BackgroundBrushOverride
		? BackgroundBrushOverride(p, brush, source)
		: brush;
}

inline void FillBackground(
		QPainter &p,
		QRect rect,
		const style::color &color) {
	p.fillRect(rect, ResolveBackgroundBrush(p, color, &color));
}

} // namespace Ui

class Painter : public QPainter {
public:
	explicit Painter(QPaintDevice *device) : QPainter(device) {
	}

	using QPainter::fillRect;
	using QPainter::setBrush;

	void fillRect(const QRect &rect, const style::color &color) {
		QPainter::fillRect(rect, Ui::ResolveBackgroundBrush(*this, color, &color));
	}
	void fillRect(const QRectF &rect, const style::color &color) {
		QPainter::fillRect(rect, Ui::ResolveBackgroundBrush(*this, color, &color));
	}
	void fillRect(int x, int y, int w, int h, const style::color &color) {
		fillRect(QRect(x, y, w, h), color);
	}
	void fillRect(const QRect &rect, const QBrush &brush) {
		QPainter::fillRect(rect, Ui::ResolveBackgroundBrush(*this, brush));
	}
	void fillRect(const QRectF &rect, const QBrush &brush) {
		QPainter::fillRect(rect, Ui::ResolveBackgroundBrush(*this, brush));
	}
	void fillRect(int x, int y, int w, int h, const QBrush &brush) {
		fillRect(QRect(x, y, w, h), brush);
	}
	void setBrush(const style::color &color) {
		QPainter::setBrush(Ui::ResolveBackgroundBrush(*this, color, &color));
	}

};

class PainterHighQualityEnabler {
public:
	PainterHighQualityEnabler(QPainter &p) : _painter(p) {
		static constexpr QPainter::RenderHint Hints[] = {
			QPainter::Antialiasing,
			QPainter::SmoothPixmapTransform,
			QPainter::TextAntialiasing
		};

		const auto hints = _painter.renderHints();
		for (const auto hint : Hints) {
			if (!(hints & hint)) {
				_hints |= hint;
			}
		}
		if (_hints) {
			_painter.setRenderHints(_hints);
		}
	}

	PainterHighQualityEnabler(
		const PainterHighQualityEnabler &other) = delete;
	PainterHighQualityEnabler &operator=(
		const PainterHighQualityEnabler &other) = delete;

	~PainterHighQualityEnabler() {
		if (_hints && _painter.isActive()) {
			_painter.setRenderHints(_hints, false);
		}
	}

private:
	QPainter &_painter;
	QPainter::RenderHints _hints;

};

class ScopedPainterOpacity {
public:
	ScopedPainterOpacity(QPainter &p, float64 nowOpacity)
	: _painter(p)
	, _wasOpacity(p.opacity()) {
		if (_wasOpacity != nowOpacity) {
			_painter.setOpacity(nowOpacity);
		}
	}

	ScopedPainterOpacity(
		const ScopedPainterOpacity &other) = delete;
	ScopedPainterOpacity &operator=(
		const ScopedPainterOpacity &other) = delete;

	~ScopedPainterOpacity() {
		if (_painter.isActive()) {
			_painter.setOpacity(_wasOpacity);
		}
	}

private:
	QPainter &_painter;
	const float64 _wasOpacity;

};
