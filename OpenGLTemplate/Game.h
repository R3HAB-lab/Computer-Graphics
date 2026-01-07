#pragma once

#include "Common.h"
#include "GameWindow.h"

// Classes used in game.  For a new class, declare it here and provide a pointer to an object of this class below.  Then, in Game.cpp, 
// include the header.  In the Game constructor, set the pointer to NULL and in Game::Initialise, create a new object.  Don't forget to 
// delete the object in the destructor.      
class CCamera;
class CSkybox;
class CShader;
class CShaderProgram;
class CPlane;
class CFreeTypeFont;
class CHighResolutionTimer;
class CSphere;
class COpenAssetImportMesh;
class CAudio;
class CCatmullRom;
class CCube;
class CTriangle;

class Game {
private:
	// Three main methods used in the game.  Initialise runs once, while Update and Render run repeatedly in the game loop.
	void Initialise();
	void Update();
	void Render();

	// Pointers to game objects.  They will get allocated in Game::Initialise()
	CSkybox *m_pSkybox;
	CCamera *m_pCamera;
	vector <CShaderProgram *> *m_pShaderPrograms;
	CPlane *m_pPlanarTerrain;
	CFreeTypeFont *m_pFtFont;
	COpenAssetImportMesh *m_pBarrelMesh;
	COpenAssetImportMesh *m_pHorseMesh;
	COpenAssetImportMesh* m_pTowerMesh;
	COpenAssetImportMesh* m_pStoneMesh;
	CSphere *m_pSphere;
	CHighResolutionTimer *m_pHighResolutionTimer;
	CAudio *m_pAudio;

	CCatmullRom* m_pCatmullRom;


	COpenAssetImportMesh *m_pFighterMesh;

	COpenAssetImportMesh* m_pPyramidMesh;
	COpenAssetImportMesh* m_pCarMesh;
	

	CCube* m_pCube;
	CTriangle* m_tri;

	float m_t;
	float m_at; //Animation Timer
	float m_endTime;
	glm::vec3 m_spaceShipPosition;
	glm::mat4 m_spaceShipOrientation;


	glm::vec3 m_carplayerPosition;
	glm::mat4 m_carplayerOrientation;
	glm::vec3 m_carplayerDirection;
	glm::vec3 m_carplayerUp;
	glm::vec3 m_carplayerSide;


	bool m_day;
	bool m_carspeed;
	
	bool m_leftStrafe;
	bool m_rightStrafe;
	float m_currentStrafeDist;
	 
	int camera_view;


	// Some other member variables
	double m_dt;
	int m_framesPerSecond;
	bool m_appActive;
	float m_st; // Strafe t
	float m_currentDistance;
	float m_carSpeed;
	float m_strafeSpeed;


	bool m_pause;
	bool m_endGame;
	bool m_firstPausePass;

	std::vector< glm::vec3> m_pCatmullPts;
	int m_numSpikes = 15;
	int spike_pt = 0;
	std::vector<float> m_spikeOffset;
	std::vector<glm::vec3> m_spikePos;
	float m_fontSize;
	bool m_fontGrowth;

public:
	Game();
	~Game();
	static Game& GetInstance();
	LRESULT ProcessEvents(HWND window,UINT message, WPARAM w_param, LPARAM l_param);
	void SetHinstance(HINSTANCE hinstance);
	WPARAM Execute();

private:
	static const int FPS = 60;
	void DisplayFrameRate();
	void GameLoop();
	GameWindow m_gameWindow;
	HINSTANCE m_hInstance;
	int m_frameCount;
	double m_elapsedTime;

	

};
