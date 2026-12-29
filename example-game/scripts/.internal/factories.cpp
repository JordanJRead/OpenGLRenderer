#include "C:\\Users\\jorda\\source\\repos\\JordanJRead\\OpenGLRenderer\\example-game\\scripts/Move.hpp"

extern "C" __declspec(dllexport) ComponentI* createMove(const EditableProperties& properties) {
	return new Component<Move>{ properties };
}
		
#include "C:\\Users\\jorda\\source\\repos\\JordanJRead\\OpenGLRenderer\\example-game\\scripts/Move3.hpp"

extern "C" __declspec(dllexport) ComponentI* createMove3(const EditableProperties& properties) {
	return new Component<Move3>{ properties };
}
		
