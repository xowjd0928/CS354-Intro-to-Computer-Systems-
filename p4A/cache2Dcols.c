int arr2D[3000][500];
int main(int argc, char *argv[]) {
	for (int col = 0; col < 500; col++) {
		for (int row = 0; row < 3000; row++) {
			arr2D[row][col] = row + col;
		}
	}
	return 0;
}
