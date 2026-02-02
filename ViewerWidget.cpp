#include   "ViewerWidget.h"

ViewerWidget::ViewerWidget(QSize imgSize, QWidget* parent)
	: QWidget(parent)
{
	setAttribute(Qt::WA_StaticContents);
	setMouseTracking(true);
	if (imgSize != QSize(0, 0)) {
		img = new QImage(imgSize, QImage::Format_ARGB32);
		img->fill(Qt::white);
		resizeWidget(img->size());
		setPainter();
	}
}
ViewerWidget::~ViewerWidget()
{
	delete painter;
	delete img;
}
void ViewerWidget::resizeWidget(QSize size)
{
	this->resize(size);
	this->setMinimumSize(size);
	this->setMaximumSize(size);
}

//Image functions
bool ViewerWidget::setImage(const QImage& inputImg)
{
	if (img != nullptr) {
		delete img;
	}
	img = new QImage(inputImg);
	if (!img) {
		return false;
	}
	resizeWidget(img->size());
	setPainter();
	update();

	return true;
}
bool ViewerWidget::isEmpty()
{
	if (img->size() == QSize(0, 0)) {
		return true;
	}
	return false;
}

bool ViewerWidget::changeSize(int width, int height)
{
	QSize newSize(width, height);

	if (newSize != QSize(0, 0)) {
		if (img != nullptr) {
			delete img;
		}

		img = new QImage(newSize, QImage::Format_ARGB32);
		if (!img) {
			return false;
		}
		img->fill(Qt::white);
		resizeWidget(img->size());
		setPainter();
		update();
	}

	return true;
}

//Draw functions
void ViewerWidget::freeDraw(QPoint end, QPen pen)
{
	painter->setPen(pen);
	//painter->drawLine(freeDrawBegin, end);

	update();
}

void ViewerWidget::clear()
{
	img->fill(Qt::white);
	update();
}

void ViewerWidget::drawHelloWorld()
{
	//Save default QPainter setting
	painter->save();

	//H
	painter->setPen(QPen(Qt::blue));
	painter->drawLine(20, 20, 20, 120);
	painter->drawLine(20, 70, 50, 70);
	painter->drawLine(50, 20, 50, 120);
	//e
	painter->drawLine(80, 95, 110, 95);
	QRect rectangle(60, 70, 50, 50);
	painter->drawArc(rectangle, 0, 300 * 16);
	//l
	painter->drawLine(120, 20, 120, 120);
	//l
	painter->drawLine(130, 20, 130, 120);
	//o
	painter->drawEllipse(QPointF(170, 95), 25, 25);

	//W
	const QPointF points[5] = {
		QPointF(20,140),
		QPointF(30,240),
		QPointF(40,190),
		QPointF(50,240),
		QPointF(60,140)
	};
	painter->drawPolyline(points, 5);
	//o
	painter->setBrush(QBrush(Qt::blue));
	painter->drawEllipse(QPointF(85, 215), 25, 25);
	//r
	painter->setFont(QFont("Arial", 50));
	painter->drawText(QPoint(120, 235), "r");
	//l
	painter->fillRect(150, 140, 10, 100, QBrush(QColor(0, 255, 100)));
	//d
	painter->setFont(QFont("Arial", 50));
	painter->drawText(QPoint(170, 235), "d");

	//Restore default QPainter setting
	painter->restore();
	update();
}

void ViewerWidget::drawCenteredAxes()
{
	if (!img) return;
	img->fill(Qt::white);
	if (!painter) setPainter();

	const int L = 10, R = 10, Top = 10, B = 10;

	const int Wpx = img->width();
	const int Hpx = img->height();

	const int plotW = Wpx - L - R;
	const int plotH = Hpx - Top - B;

	const int y0 = Top + plotH / 2;  

	painter->setPen(QPen(Qt::black, 1));
	painter->drawLine(L, Top, L, Top + plotH);   
	painter->drawLine(L, y0, L + plotW, y0);        

	update();
}

void ViewerWidget::drawWienerPaths(int M, int N, double T, unsigned seed)
{
	if (!img) return;
	if (M <= 0 || N <= 0 || T <= 0.0) return;

	img->fill(Qt::white);
	if (!painter) setPainter();

	const double dt = T / double(N);
	const double sqrt_dt = std::sqrt(dt);

	std::mt19937 rng(seed ? seed : std::random_device{}());
	std::normal_distribution<double> norm(0.0, 1.0);

	std::vector<double> t(N + 1);
	for (int n = 0; n <= N; ++n) t[n] = n * dt;

	std::vector<std::vector<double>> W(M, std::vector<double>(N + 1, 0.0));

	double wmin = 0.0, wmax = 0.0;
	for (int m = 0; m < M; ++m) {
		for (int n = 0; n < N; ++n) {
			double dW = sqrt_dt * norm(rng);
			W[m][n + 1] = W[m][n] + dW;
			wmin = std::min(wmin, W[m][n + 1]);
			wmax = std::max(wmax, W[m][n + 1]);
		}
	}
	if (!(wmax > wmin)) { wmin -= 1.0; wmax += 1.0; }

	const int L = 10, R = 10, Top = 10, B = 10; 

	const int Wpx = img->width();
	const int Hpx = img->height();

	const int plotW = Wpx - L - R;
	const int plotH = Hpx - Top - B;

	const double t0 = t.front();
	const double t1 = t.back();
	const double sx = plotW / (t1 - t0);

	double maxAbs = std::max(std::abs(wmin), std::abs(wmax));
	if (maxAbs < 1e-12) maxAbs = 1.0;

	const double sy = (0.95 * plotH / 2.0) / maxAbs;

	const int y0 = Top + plotH / 2;

	auto mapX = [&](double tt) -> int {
		return L + int((tt - t0) * sx);
		};
	auto mapY = [&](double ww) -> int {
		return int(y0 - ww * sy);  
		};

	painter->setPen(QPen(Qt::black, 1));
	painter->drawLine(L, Top, L, Top + plotH);           
	painter->drawLine(L, y0, L + plotW, y0);     

	QFont axisFont = painter->font();
	axisFont.setPointSize(10);
	axisFont.setBold(true);
	painter->setFont(axisFont);

	painter->drawText(
		L + plotW - 15,      
		y0 - 5,               
		"t"
	);

	painter->drawText(
		L + 5,                
		Top + 15,            
		"W(t)"
	);

	axisFont.setBold(false);
	axisFont.setPointSize(9);
	painter->setFont(axisFont);

	painter->drawText(
		L - 10,               
		y0 + 12,               
		"0"
	);

	QRandomGenerator* gen = QRandomGenerator::global();

	for (int m = 0; m < M; ++m) {
		QColor c(gen->bounded(256), gen->bounded(256), gen->bounded(256), 120);
		painter->setPen(QPen(c, 1));

		QPainterPath path;
		path.moveTo(mapX(t[0]), mapY(W[m][0]));
		for (int n = 1; n <= N; ++n) {
			path.lineTo(mapX(t[n]), mapY(W[m][n]));
		}
		painter->drawPath(path);
	}

	update();

}

void ViewerWidget::drawRotatingLineItoPaths(int M, int N, double T, double omega, unsigned seed)
{
	if (!img) return;
	if (M <= 0 || N <= 0 || T <= 0.0) return;

	img->fill(Qt::white);
	if (!painter) setPainter();

	const double dt = T / double(N);
	const double sqrt_dt = std::sqrt(dt);

	std::vector<double> t(N + 1);
	for (int n = 0; n <= N; ++n) t[n] = n * dt;

	// Ito process for rotating line:
	// dZ = omega*U dt + dB1
	// dU = -omega*Z dt + dB2
	std::vector<std::vector<double>> Z(M, std::vector<double>(N + 1, 0.0));
	std::vector<std::vector<double>> U(M, std::vector<double>(N + 1, 0.0));

	std::mt19937 rng(seed ? seed : std::random_device{}());
	std::normal_distribution<double> norm(0.0, 1.0);

	double zmin = 0.0, zmax = 0.0;
	for (int m = 0; m < M; ++m) {
		for (int n = 0; n < N; ++n) {
			const double dB1 = sqrt_dt * norm(rng);
			const double dB2 = sqrt_dt * norm(rng);

			const double z = Z[m][n];
			const double u = U[m][n];

			const double z_next = z + omega * u * dt + dB1;
			const double u_next = u - omega * z * dt + dB2;

			Z[m][n + 1] = z_next;
			U[m][n + 1] = u_next;

			zmin = std::min(zmin, z_next);
			zmax = std::max(zmax, z_next);
		}
	}

	const int L = 10, R = 10, Top = 10, B = 10;

	const int Wpx = img->width();
	const int Hpx = img->height();

	const int plotW = Wpx - L - R;
	const int plotH = Hpx - Top - B;

	const double t0 = t.front();
	const double t1 = t.back();
	const double sx = plotW / (t1 - t0);

	double maxAbs = std::max(std::abs(zmin), std::abs(zmax));
	if (maxAbs < 1e-12) maxAbs = 1.0;

	const double sy = (0.95 * plotH / 2.0) / maxAbs;
	const int y0 = Top + plotH / 2;

	auto mapX = [&](double tt) -> int {
		return L + int((tt - t0) * sx);
		};
	auto mapY = [&](double zz) -> int {
		return int(y0 - zz * sy);
		};

	painter->setPen(QPen(Qt::black, 1));
	painter->drawLine(L, Top, L, Top + plotH);        
	painter->drawLine(L, y0, L + plotW, y0);     

	QFont axisFont = painter->font();
	axisFont.setPointSize(10);
	axisFont.setBold(true);
	painter->setFont(axisFont);

	painter->drawText(
		L + plotW - 15,   
		y0 - 6,           
		"t"
	);

	painter->drawText(
		L + 5,            
		Top + 15,        
		"Z(t)"
	);

	axisFont.setBold(false);
	axisFont.setPointSize(9);
	painter->setFont(axisFont);

	painter->drawText(
		L - 10,           
		y0 + 12,          
		"0"
	);

	QRandomGenerator* gen = QRandomGenerator::global();

	for (int m = 0; m < M; ++m) {
		QColor c(gen->bounded(256), gen->bounded(256), gen->bounded(256), 120);
		painter->setPen(QPen(c, 1));

		QPainterPath path;
		path.moveTo(mapX(t[0]), mapY(Z[m][0]));
		for (int n = 1; n <= N; ++n) {
			path.lineTo(mapX(t[n]), mapY(Z[m][n]));
		}
		painter->drawPath(path);
	}

	update();
}

void ViewerWidget::drawMovingLineAngleItoPaths(int M, int N, double T, unsigned seed)
{
	if (!img) return;
	if (M <= 0 || N <= 0 || T <= 0.0) return;

	img->fill(Qt::white);
	if (!painter) setPainter();

	const double dt = T / double(N);
	const double sqrt_dt = std::sqrt(dt);

	std::mt19937 rng(seed ? seed : std::random_device{}());
	std::normal_distribution<double> norm(0.0, 1.0);

	std::vector<double> t(N + 1);
	for (int n = 0; n <= N; ++n) t[n] = n * dt;

	std::vector<std::vector<double>> Phi(M, std::vector<double>(N + 1, 0.0));

	double phimin = 0.0, phimax = 0.0;

	for (int m = 0; m < M; ++m) {
		double Y = 0.0; 
		Phi[m][0] = 0.0;

		for (int n = 0; n < N; ++n) {
			Y += sqrt_dt * norm(rng);              
			double a = 1.0 + t[n + 1];               
			double phi = std::atan(Y / a);         

			Phi[m][n + 1] = phi;

			phimin = std::min(phimin, phi);
			phimax = std::max(phimax, phi);
		}
	}

	const int L = 10, R = 10, Top = 10, B = 10;

	const int Wpx = img->width();
	const int Hpx = img->height();

	const int plotW = Wpx - L - R;
	const int plotH = Hpx - Top - B;

	const double t0 = t.front();
	const double t1 = t.back();
	const double sx = plotW / (t1 - t0);

	double maxAbs = std::max(std::abs(phimin), std::abs(phimax));
	if (maxAbs < 1e-12) maxAbs = 1.0;

	const double sy = (0.95 * plotH / 2.0) / maxAbs;
	const int y0 = Top + plotH / 2;

	auto mapX = [&](double tt) -> int {
		return L + int((tt - t0) * sx);
		};
	auto mapY = [&](double phi) -> int {
		return int(y0 - phi * sy);
		};

	painter->setPen(QPen(Qt::black, 1));
	painter->drawLine(L, Top, L, Top + plotH);       
	painter->drawLine(L, y0, L + plotW, y0);         

	QFont axisFont = painter->font();
	axisFont.setPointSize(10);
	axisFont.setBold(true);
	painter->setFont(axisFont);

	painter->drawText(L + plotW - 15, y0 - 6, "t");
	painter->drawText(L + 5, Top + 15, "phi(t)");

	axisFont.setBold(false);
	axisFont.setPointSize(9);
	painter->setFont(axisFont);
	painter->drawText(L - 18, y0 + 12, "0");

	QRandomGenerator* gen = QRandomGenerator::global();

	for (int m = 0; m < M; ++m) {
		QColor c(gen->bounded(256), gen->bounded(256), gen->bounded(256), 120);
		painter->setPen(QPen(c, 1));

		QPainterPath path;
		path.moveTo(mapX(t[0]), mapY(Phi[m][0]));
		for (int n = 1; n <= N; ++n) {
			path.lineTo(mapX(t[n]), mapY(Phi[m][n]));
		}
		painter->drawPath(path);
	}

	update();
}

void ViewerWidget::drawGrowingCircleItoPaths(int M, int N, double T, double r0, unsigned seed)
{
	if (!img) return;
	if (M <= 0 || N <= 0 || T <= 0.0) return;
	if (r0 <= 0.0) r0 = 1.0;

	img->fill(Qt::white);
	if (!painter) setPainter();

	const double dt = T / double(N);
	const double sqrt_dt = std::sqrt(dt);

	std::mt19937 rng(seed ? seed : std::random_device{}());
	std::normal_distribution<double> norm(0.0, 1.0);

	std::vector<double> t(N + 1);
	for (int n = 0; n <= N; ++n) t[n] = n * dt;

	std::vector<std::vector<double>> Phi(M, std::vector<double>(N + 1, 0.0));

	double phimin = 0.0, phimax = 0.0;

	for (int m = 0; m < M; ++m) {
		double S = 0.0; 
		Phi[m][0] = 0.0;

		for (int n = 0; n < N; ++n) {
			S += sqrt_dt * norm(rng);          
			double r = r0 + t[n + 1];        
			double phi = S / r;              

			Phi[m][n + 1] = phi;
			phimin = std::min(phimin, phi);
			phimax = std::max(phimax, phi);
		}
	}

	const int L = 10, R = 10, Top = 10, B = 10;

	const int Wpx = img->width();
	const int Hpx = img->height();

	const int plotW = Wpx - L - R;
	const int plotH = Hpx - Top - B;

	const double t0 = t.front();
	const double t1 = t.back();
	const double sx = plotW / (t1 - t0);

	double maxAbs = std::max(std::abs(phimin), std::abs(phimax));
	if (maxAbs < 1e-12) maxAbs = 1.0;

	const double sy = (0.95 * plotH / 2.0) / maxAbs;
	const int y0 = Top + plotH / 2;

	auto mapX = [&](double tt) -> int { return L + int((tt - t0) * sx); };
	auto mapY = [&](double phi) -> int { return int(y0 - phi * sy); };

	painter->setPen(QPen(Qt::black, 1));
	painter->drawLine(L, Top, L, Top + plotH);     
	painter->drawLine(L, y0, L + plotW, y0);      

	QFont axisFont = painter->font();
	axisFont.setPointSize(10);
	axisFont.setBold(true);
	painter->setFont(axisFont);

	painter->drawText(L + plotW - 15, y0 - 6, "t");
	painter->drawText(L + 5, Top + 15, "phi(t)");

	axisFont.setBold(false);
	axisFont.setPointSize(9);
	painter->setFont(axisFont);
	painter->drawText(L - 18, y0 + 12, "0");

	QRandomGenerator* gen = QRandomGenerator::global();

	for (int m = 0; m < M; ++m) {
		QColor c(gen->bounded(256), gen->bounded(256), gen->bounded(256), 120);
		painter->setPen(QPen(c, 1));

		QPainterPath path;
		path.moveTo(mapX(t[0]), mapY(Phi[m][0]));
		for (int n = 1; n <= N; ++n)
			path.lineTo(mapX(t[n]), mapY(Phi[m][n]));
		painter->drawPath(path);
	}

	update();
}


//Slots
void ViewerWidget::paintEvent(QPaintEvent* event)
{
	QPainter painter(this);
	QRect area = event->rect();
	painter.drawImage(area, *img, area);
}