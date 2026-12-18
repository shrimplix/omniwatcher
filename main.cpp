#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>
#include <iostream>
#include <filesystem>
#include <stdint.h>

int main()
{
	int8_t menu;
    char *outText;
	char administrator;
	namespace fs = std::filesystem;
	
// МЕНЮ

std::cout << "1) распознать экран\n2) очистить временные файлы\n3) проверить пакеты" << '\n';
std::cin >> menu;
std::cout << menu << '\n';
if (menu == 1){
	goto text;
}
if (menu == 2){
	std::cout << "идет удаление..." << "\n";
	for(const auto& file :  fs::directory_iterator("~/project/tmp")){
		fs::remove(file);
	}
	std::cout << "удаление завершено" << '\n';
}

if (menu == 3){
	goto proverka;
}

proverka:	
// ПРОВЕРКА УСТАНОВКИ ПАКЕТОВ

try{
	#include <tesseract/baseapi.h>
	system("scrot screenshot.tif");
}

catch(const char* msg) {
		std::cout << msg << '\n';
		again:
		std::cout << "Требуется установить необходимые пакеты, разрешить установку? [Y/N]\n";
		std::cin >> administrator;
		if (administrator == 'Y' || administrator == 'y'){
			system("sudo pacman -S tesseract-ocr");
			system("sudo pacman -S scrot");
		}
		if (administrator == 'N' || administrator == 'n'){
			std::cout << "ну и иди гуляй \n";
		}
		else {
			std::cout << "опять перепиши" << '\n';
			goto again;
	}
}

// КОНЕЦ ПРОВЕРКИ УСТАНОВКИ ПАКЕТОВ

// РАСПОЗНОВАНИЕ ТЕКСТА
text:
	system("scrot tmp/screenshot.tif");
    tesseract::TessBaseAPI *api = new tesseract::TessBaseAPI();
    if (api->Init(NULL, "rus")) {
        fprintf(stderr, "Could not initialize tesseract.\n");
        exit(1);
    }

    Pix *image = pixRead("tmp/screenshot.tif");
    api->SetImage(image);
    outText = api->GetUTF8Text();
	std::string result(outText);

	std::cout << result << result.length() << '\n';

	if (result.find("tumtf") && result.find("tumtf") < result.length()){
		std::cout << "мошенник" << '\n';
	}
		
    api->End();
    delete api;
    delete [] outText;
	pixDestroy(&image);
	    
	fs::remove("screenshot.tif");

	std::cout << "мы дошли до этого момента." << '\n';
    return 0;
}
