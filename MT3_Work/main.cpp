#include <Novice.h>
#include <math.h>
#include "Matrix.h"
#include <cstdint>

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

Vector3 CrossProduct(const Vector3& a, const Vector3& b) {
	Vector3 result;
	result.x = a.y * b.z - a.z * b.y;
	result.y = a.z * b.x - a.x * b.z;
	result.z = a.x * b.y - a.y * b.x;
	return result;
}

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, kWindowWidth, kWindowHeight);

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	const Vector3 kLocalVertics[3] = {
		{0.0f, 1.0f, 0.0f},
		{1.0f, -1.0f, 0.0f},
		{-1.0f, -1.0f, 0.0f}
	};
	const Vector3 kCameraPosition = { 0.0f, 0.0f, -10.0f };

	Vector3 rotate{};
	Vector3 translate{};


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

		Matrix4x4 worldMatrix = Matrix::MakeAffineMatrix({ 1.0f, 1.0f, 1.0f }, rotate, translate);
		Matrix4x4 cameraMatrix = Matrix::MakeAffineMatrix({ 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, cameraPosition);
		Matrix4x4 viewMatrix = Matrix::Inverse(cameraMatrix);
		Matrix4x4 projectionMatrix = Matrix::MakePerspectiveFovMatrix(0.45f, static_cast<float>(kWindowWidth) / static_cast<float>(kWindowHeight), 0.1f, 100.0f);
		Matrix4x4 worldViewProjectionMatrix = Matrix::Multiply(worldMatrix, Matrix::Multiply(viewMatrix, projectionMatrix));
		Matrix4x4 viewportMatrix = Matrix::MakeViewportMatrix(0.0f, 0.0f, static_cast<float>(kWindowWidth), static_cast<float>(kWindowHeight), 0.0f, 1.0f);
		Vector3 screenVertices[3] = {};
		for (uint32_t i = 0; i < 3; i++) {
			Vector3 ndcVertex = Matrix::Transform(kLocalVertics[i], worldViewProjectionMatrix);
			screenVertices[i] = Matrix::Transform(ndcVertex, viewportMatrix);
		}

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		//

		Novice::DrawTriangle(
			static_cast<int>(screenVertices[0].x), static_cast<int>(screenVertices[0].y),
			static_cast<int>(screenVertices[1].x), static_cast<int>(screenVertices[1].y),
			static_cast<int>(screenVertices[2].x), static_cast<int>(screenVertices[2].y),
			RED, kFillModeSolid
		);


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