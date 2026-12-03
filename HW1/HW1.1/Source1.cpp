#include <iostream>
#include <string>
using namespace std;

class AudioPlayer
{
public:
	virtual void play() {
		cout << "Playing audio" << endl;
	}

private:

};

class VideoPlayer
{
public:
	virtual void play() {
		cout << "Playing Video" << endl;
	}

private:

};

class MediaPlayer : public AudioPlayer, public VideoPlayer
{
public:
	void play() override {
		AudioPlayer::play();
		VideoPlayer::play();
	}

	MediaPlayer() {
		this->count++;
	}

	~MediaPlayer() {
		this->count--;
	}

	static int getCount() {
		return count;
	}

	friend void printCount(MediaPlayer& mp);

private:
	static int count;
};

void printCount(MediaPlayer& mp) {
	cout << "Now object count:" << mp.getCount() << endl;
}

int MediaPlayer::count = 0;

int main() {
	MediaPlayer mp1;
	MediaPlayer mp2;
	mp1.play();

	cout << MediaPlayer::getCount() << endl;

	printCount(mp1); 
	{
		MediaPlayer mp3;
		printCount(mp1);
	}

	cout << "After delete mp3:" << MediaPlayer::getCount() << endl;

	return 0;
}