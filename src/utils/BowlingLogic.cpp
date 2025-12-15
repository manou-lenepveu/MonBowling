#include "../../include/utils/BowlingLogic.h"
#include <iostream>
#include <numeric>
#include <ctime>

BowlingLogic::BowlingLogic() : currentFrame(0), currentThrow(0), gameFinished(false) {
    currentGame.totalScore = 0;
    currentGame.frames.resize(MAX_FRAMES, 0); 
    currentGame.throws.resize(MAX_FRAMES); 
}

void BowlingLogic::startNewGame() {
    currentGame.totalScore = 0;
    currentGame.frames.assign(MAX_FRAMES, 0); 
    for (int i = 0; i < MAX_FRAMES; ++i) {
        currentGame.throws[i].clear(); 
    }
    currentFrame = 0;
    currentThrow = 0;
    gameFinished = false;
}

bool BowlingLogic::recordThrow(int pins) {
    if (gameFinished || pins < 0 || pins > 10) return false;

    if (currentFrame >= MAX_FRAMES) {
        return false; 
    }
    currentGame.throws[currentFrame].push_back(pins);

    if (currentFrame < (MAX_FRAMES - 1)) { 
        if (currentThrow == 0) { 
            if (pins == 10) { 
                currentFrame++;
                currentThrow = 0;
            } else {
                currentThrow = 1;
            }
        } else { 
            int frameTotal = currentGame.throws[currentFrame][0] + pins;
            if (frameTotal > 10 && currentGame.throws[currentFrame][0] != 10) {
                return false; 
            }
            currentFrame++;
            currentThrow = 0;
        }
    } else {
        handleLastFrame(pins);
    }

    calculateFinalScore();

    if (isGameFinished()) {
        gameFinished = true;
    }

    return true;
}

const GameScore& BowlingLogic::getCurrentGame() const { return currentGame; }

bool BowlingLogic::isGameFinished() const {
    if (currentFrame >= MAX_FRAMES) {
        if (currentGame.throws[MAX_FRAMES - 1].size() == 2) {
            if (currentGame.throws[MAX_FRAMES - 1][0] == 10 || (currentGame.throws[MAX_FRAMES - 1][0] + currentGame.throws[MAX_FRAMES - 1][1] == 10)) {
                return false; 
            } else {
                return true; 
            }
        } else if (currentGame.throws[MAX_FRAMES - 1].size() == 3) {
            return true; 
        }
    }
    return false;
}

int BowlingLogic::getCurrentFrame() const { return currentFrame; }
int BowlingLogic::getCurrentThrow() const { return currentThrow; }

bool BowlingLogic::isFrameFinished() const {
    if (gameFinished) {
        return true; 
    }

    if (currentFrame < (MAX_FRAMES - 1)) { 
        if (currentThrow == 0) { 
            if (!currentGame.throws[currentFrame].empty() && currentGame.throws[currentFrame][0] == 10) {
                return true; 
            }
        } else if (currentThrow == 1) { 
            return true;
        }
    }
     
    if (currentFrame == (MAX_FRAMES - 1)) {
        if (currentGame.throws[currentFrame].size() == 2) {
            if (currentGame.throws[currentFrame][0] == 10 || (currentGame.throws[currentFrame][0] + currentGame.throws[currentFrame][1] == 10)) {
                return false; 
            } else {
                return true; 
            }
        } else if (currentGame.throws[currentFrame].size() == 3) {
            return true; 
        }
    }
    return false; 
}

void BowlingLogic::handleLastFrame(int pins) {

    int numThrows = currentGame.throws[currentFrame].size();

    if (numThrows == 1) {
    } else if (numThrows == 2) { 
        int firstThrow = currentGame.throws[currentFrame][0];
        int secondThrow = currentGame.throws[currentFrame][1];

        if (firstThrow == 10 || (firstThrow + secondThrow == 10)) { // Strike or Spare
            // Allow third throw by not setting gameFinished to true
        } else {
            // Open frame, game finished after 2 throws
            gameFinished = true;
        }
    } else if (numThrows == 3) { 
        gameFinished = true;
    }
}

void BowlingLogic::calculateFinalScore() {
    int total = 0;
    currentGame.frames.assign(MAX_FRAMES, 0); 

    for (int frame = 0; frame < MAX_FRAMES; frame++) { 
        if (frame < (MAX_FRAMES - 1)) { 
            int firstThrow = currentGame.throws[frame].empty() ? 0 : currentGame.throws[frame][0];
            int secondThrow = (currentGame.throws[frame].size() < 2) ? 0 : currentGame.throws[frame][1];

            if (firstThrow == 10) { 
                currentGame.frames[frame] = 10 + strikeBonus(frame);
            } else if (firstThrow + secondThrow == 10) { 
                currentGame.frames[frame] = 10 + spareBonus(frame);
            } else { 
                currentGame.frames[frame] = firstThrow + secondThrow;
            }
        } else { 
            int lastFrameScore = 0;
            for (int pin : currentGame.throws[frame]) {
                lastFrameScore += pin;
            }
            currentGame.frames[frame] = lastFrameScore;
        }
        total += currentGame.frames[frame];
    }

    currentGame.totalScore = total;

    time_t now = time(0);
    currentGame.date = ctime(&now);
}


int getThrowValue(const std::vector<std::vector<int>>& throws, int frameIdx, int throwIdx) {
    if (frameIdx < 0 || frameIdx >= throws.size()) return 0;
    if (throwIdx < 0 || throwIdx >= throws[frameIdx].size()) return 0;
    return throws[frameIdx][throwIdx];
}

int BowlingLogic::sumBalls(int startFrameIndex, int startThrowIndex, int count) const {
    int sum = 0;
    int ballsCounted = 0;

    for (int f = startFrameIndex; f < MAX_FRAMES; ++f) {
        for (size_t t = (f == startFrameIndex ? startThrowIndex : 0); t < currentGame.throws[f].size(); ++t) {
            if (ballsCounted < count) {
                sum += currentGame.throws[f][t];
                ballsCounted++;
            } else {
                return sum;
            }
        }
    }
    return sum;
}

int BowlingLogic::strikeBonus(int frameIndex) const {
    int bonus = 0;
    int ballsCounted = 0;

    if (frameIndex == (MAX_FRAMES - 1) && getThrowValue(currentGame.throws, frameIndex, 0) == 10) {
        bonus += getThrowValue(currentGame.throws, frameIndex, 1);
        ballsCounted++;
        if (ballsCounted < 2) {
            bonus += getThrowValue(currentGame.throws, frameIndex, 2);
            ballsCounted++;
        }
    }

    for (int f = frameIndex + 1; f < MAX_FRAMES; ++f) {
        for (int throwVal : currentGame.throws[f]) {
            if (ballsCounted < 2) {
                bonus += throwVal;
                ballsCounted++;
            } else {
                return bonus;
            }
        }
    }
    return bonus;
}

int BowlingLogic::spareBonus(int frameIndex) const {
    int bonus = 0;
    int ballsCounted = 0;

    if (frameIndex == (MAX_FRAMES - 1) && (getThrowValue(currentGame.throws, frameIndex, 0) + getThrowValue(currentGame.throws, frameIndex, 1) == 10)) {
        bonus += getThrowValue(currentGame.throws, frameIndex, 2);
        ballsCounted++;
    }

    for (int f = frameIndex + 1; f < MAX_FRAMES; ++f) {
        for (int throwVal : currentGame.throws[f]) {
            if (ballsCounted < 1) {
                bonus += throwVal;
                ballsCounted++;
            } else {
                return bonus;
            }
        }
    }
    return bonus;
}


