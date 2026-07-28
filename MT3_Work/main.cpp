#include <Novice.h>
#include "Matrix.h"

const char kWindowTitle[] = "GC1B_09_ヤマジ_トモヤ";
const int kWindowWidth = 1280;
const int kWindowHeight = 720;

static const int kRowHeight = 20;
static const int kColumnWidth = 60;

void VectorScreenPrintf(int x, int y, const Vector3 vector, const char* label) {
	Novice::ScreenPrintf(x + 0 * kColumnWidth, y, "%6.02f", vector.x);
	Novice::ScreenPrintf(x + 1 * kColumnWidth, y, "%6.02f", vector.y);
	Novice::ScreenPrintf(x + 2 * kColumnWidth, y, "%6.02f", vector.z);
	Novice::ScreenPrintf(x + 3 * kColumnWidth, y, label);
}

void MatrixScreenPrintf(int x, int y, const Matrix4x4& matrix, const char* label) {
	Novice::ScreenPrintf(x, y, label);
	for (int row = 0; row < 4; ++row) {
		for (int column = 0; column < 4; ++column) {
			Novice::ScreenPrintf(
				x + 10 + column * kColumnWidth, y + 20 + row * kRowHeight, "%6.02f", matrix.m[row][column]
			);
		}
	}
}


// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, kWindowWidth, kWindowHeight);

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	Vector3 rotate{ 0.4f,1.43f,-0.8f };
	Matrix4x4 rotateXMatrix = Matrix::MakeRotateXMatrix(rotate.x);
	Matrix4x4 rotateYMatrix = Matrix::MakeRotateYMatrix(rotate.y);
	Matrix4x4 rotateZMatrix = Matrix::MakeRotateZMatrix(rotate.z);
	Matrix4x4 rotateXYZMatrix = Matrix::Multiply(rotateXMatrix, Matrix::Multiply(rotateYMatrix, rotateZMatrix));

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		MatrixScreenPrintf(0, 0, rotateXMatrix, "RotateXMatrix");
		MatrixScreenPrintf(0, kRowHeight * 5, rotateYMatrix, "RotateYMatrix");
		MatrixScreenPrintf(0, kRowHeight * 5 * 2, rotateZMatrix, "RotateZMatrix");
		MatrixScreenPrintf(0, kRowHeight * 5 * 3, rotateXYZMatrix, "RotateXYZMatrix");

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
