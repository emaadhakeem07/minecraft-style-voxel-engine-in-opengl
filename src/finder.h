#ifndef H_FINDER
#define H_FINDER

#include <cmath>
#include "terrain.h"
#define PI 3.1415

bool find_coord (float theta1, float theta2, float xc, float yc, float zc, int* select_x, int* select_y, int* select_z, int* face, int* cxchunk, int* cychunk)
{
	float crx = cos(theta2) * sin(theta1);
	float cry = sin(theta2);
	float crz = cos(theta2) * cos(theta1); 

	float cpx = (float) floor(xc), cpy = (float) floor(yc), cpz = (float) floor(zc);

	float t1 = fmodf(theta1, 3.1415f*2.0f);
	if (t1 < 0) {
		t1 += ((float)(floor(abs(t1)/(PI*2.0f)) + 1))*PI*2.0f; 

	}
	// printf("%f\n", t1); 
	printf("%f %f %f\n", crx, cry, crz); 

	int x1, x2, x3, y1, y2, y3, z1, z2, z3; 
	x1 = y1 = z1 = x2 = y2 = z2 = x3 = y3 = z3 = INT_MAX; 
	bool d1 = false, d2 = false, d3 = false, f1, f2, f3, fm1, fm2, fm3; 
	f1 = f2 = f3 = fm1 = fm2 = fm3 = false; 
	int exchunk1 = xchunk, eychunk1 = ychunk; 
	int exchunk2 = xchunk, eychunk2 = ychunk; 
	int exchunk3 = xchunk, eychunk3 = ychunk; 

	if ((0<= t1 && t1 <= PI/2.0f) || (1.5f*PI <= t1 && t1 <= 2.0f*PI)) 
	{
		for (float zi = 0.0f; zi < 8.0f; zi+=1.0f) 
		{
			float zd = cpz + zi + 0.5f; 
			float t = (zd- zc)/crz; 
			float xd = xc + (t* crx); 
			float yd = yc + (t* cry);  

			int x = floor(xd+0.5f); 
			int y = floor(yd+0.5f); 
			int z = (int) (zd + 0.5f); 

			x -= xchunk*chunk_size; 
			z -= ychunk*chunk_size;

			if (x >= chunk_size) {
				exchunk1 = xchunk + 1; 
				x -= chunk_size; 
			}else if (x < 0) {
				exchunk1 = xchunk - 1; 
				x += chunk_size; 
			}

			if (z >= chunk_size) {
				eychunk1 = ychunk+1; 
				z -= chunk_size; 
			}else if (z < 0) {
				eychunk1 = ychunk -1; 
				z += chunk_size; 
			}

			

			// printf("1: %d %d %d\n", x, y, z);

			if (x >= 0 && y >= 0 && z>= 0 && x < chunk_size && y < chunk_height && z < chunk_size && aChunk[exchunk1>=0][eychunk1>=0][abs(exchunk1)][abs(eychunk1)].blocks_[x][y][z].t != AIR && (z == 0 || aChunk[exchunk1>=0][eychunk1>=0][abs(exchunk1)][abs(eychunk1)].blocks_[x][y][z-1].t == AIR)) 
			{
				f1 = true; 
				x1 = x; 
				y1 = y; 
				z1 = z; 
				d1 = true; 
				break; 
			}
		}
	}
	else 
	{
		for (float zi = 0.0f; zi < 8.0f; zi+=1.0f) {
			float zd = cpz - zi - 0.5f; 
			float t = (zd- zc)/crz; 
			float xd = xc + (t* crx); 
			float yd = yc + (t* cry);  

			int x = floor(xd+0.5f); 
			int y = floor(yd+0.5f); 
			int z = (int) (zd - 0.5f); 

			x -= xchunk*chunk_size; 
			z -= ychunk*chunk_size;

			if (x >= chunk_size) {
				exchunk1 = xchunk + 1; 
				x -= chunk_size; 
			}else if (x < 0) {
				exchunk1 = xchunk - 1; 
				x += chunk_size; 
			}

			if (z >= chunk_size) {
				eychunk1 = ychunk+1; 
				z -= chunk_size; 
			}else if (z < 0) {
				eychunk1 = ychunk -1; 
				z += chunk_size; 
			}

			if (x >= 0 && y >= 0 && z>= 0 && x < chunk_size && y < chunk_height && z < chunk_size && aChunk[exchunk1>=0][eychunk1>=0][abs(exchunk1)][abs(eychunk1)].blocks_[x][y][z].t != AIR && (z == 49 || aChunk[exchunk1>=0][eychunk1>=0][abs(exchunk1)][abs(eychunk1)].blocks_[x][y][z+1].t == AIR)) {
				x1 = x; 
				y1 = y; 
				z1 = z; 
				d1 = true;
				fm1 = true; 
				break; 
			}
		}
	}

	if ((0 <= t1 && t1 <= PI)) {
		for (float xi = 0.0f; xi < 8.0f; xi+=1.0f) {
			float xd = cpx + xi + 0.5f; 
			float t = (xd- xc)/crx; 
			float zd = zc + (t* crz); 
			float yd = yc + (t* cry);  

			int x = (int)(xd+0.5f); 
			int y = floor(yd+0.5f); 
			int z = floor(zd+0.5f); 

			x -= xchunk*chunk_size; 
			z -= ychunk*chunk_size;

			if (x >= chunk_size) {
				exchunk2 = xchunk + 1; 
				x -= chunk_size; 
			}else if (x < 0) {
				exchunk2 = xchunk - 1; 
				x += chunk_size; 
			}

			if (z >= chunk_size) {
				eychunk2 = ychunk+1; 
				z -= chunk_size; 
			}else if (z < 0) {
				eychunk2 = ychunk -1; 
				z += chunk_size; 
			}
			// printf("2: %d %d %d\n", x, y, z);

			if (x >= 0 && y >= 0 && z>= 0 && x < chunk_size && y < chunk_height && z < chunk_size && aChunk[exchunk2>=0][eychunk2>=0][abs(exchunk2)][abs(eychunk2)].blocks_[x][y][z].t != AIR && (x == 0 || aChunk[exchunk2>=0][eychunk2>=0][abs(exchunk2)][abs(eychunk2)].blocks_[x-1][y][z].t == AIR)) {
				f2 = true; 
				x2 = x; 
				y2 = y; 
				z2 = z; 
				d2 = true; 
				break; 
			}
		}
	}else {
		for (float xi = 0.0f; xi < 8.0f; xi+=1.0f) {
			float xd = cpx - xi - 0.5f; 
			float t = (xd- xc)/crx; 
			float zd = zc + (t* crz); 
			float yd = yc + (t* cry);  

			int x = (int) (xd-0.5f); 
			int y = floor(yd+0.5f); 
			int z = floor(zd+0.5f); 


			x -= xchunk*chunk_size; 
			z -= ychunk*chunk_size;

			if (x >= chunk_size) {
				exchunk2 = xchunk + 1; 
				x -= chunk_size; 
			}else if (x < 0) {
				exchunk2 = xchunk - 1; 
				x += chunk_size; 
			}

			if (z >= chunk_size) {
				eychunk2 = ychunk+1; 
				z -= chunk_size; 
			}else if (z < 0) {
				eychunk2 = ychunk -1; 
				z += chunk_size; 
			}

			if (x >= 0 && y >= 0 && z >= 0 && x < chunk_size && y < chunk_height && z < chunk_size && aChunk[exchunk2>=0][eychunk2>=0][abs(exchunk2)][abs(eychunk2)].blocks_[x][y][z].t != AIR && (x == 49 || aChunk[exchunk2>=0][eychunk2>=0][abs(exchunk2)][abs(eychunk2)].blocks_[x+1][y][z].t == AIR)) {
				fm2 = true; 
				x2 = x; 
				y2 = y; 
				z2 = z; 
				d2 = true;
				break; 
			}
		}
	}


	if (theta2 >= 0) {
		for (float yi = 0.0f; yi < 8.0f; yi+=1.0f) {
			float yd = cpy + yi + 0.5f; 
			float t = (yd- yc)/cry; 
			float zd = zc + (t* crz); 
			float xd = xc + (t* crx);  

			int x = floor(xd+0.5f); 
			int y = (int)(yd+0.5f); 
			int z = floor(zd+0.5f); 


			// printf("3: %d %d %d\n", x, y, z);
			x -= xchunk*chunk_size; 
			z -= ychunk*chunk_size;

			if (x >= chunk_size) {
				exchunk3 = xchunk + 1; 
				x -= chunk_size; 
			}else if (x < 0) {
				exchunk3 = xchunk - 1; 
				x += chunk_size; 
			}

			if (z >= chunk_size) {
				eychunk3 = ychunk+1; 
				z -= chunk_size; 
			}else if (z < 0) {
				eychunk3 = ychunk -1; 
				z += chunk_size; 
			}
			if (x >= 0 && y >= 0 && z>= 0 && x < chunk_size && y < chunk_height && z < chunk_size && aChunk[exchunk3>=0][eychunk3>=0][abs(exchunk3)][abs(eychunk3)].blocks_[x][y][z].t != AIR && (y == 0 || aChunk[exchunk3>=0][eychunk3>=0][abs(exchunk3)][abs(eychunk3)].blocks_[x][y-1][z].t == AIR)) {
				x3 = x; 
				y3 = y; 
				z3 = z; 
				d3 = true;
				f3 = true; 
				break; 
			}
		}
	}else {
		for (float yi = 0.0f; yi < 8.0f; yi+=1.0f) {
			float yd = cpy - yi - 0.5f; 
			float t = (yd- yc)/cry; 
			float zd = zc + (t* crz); 
			float xd = xc + (t* crx);  

			int x = floor(xd+0.5f); 
			int y = (int)(yd-0.5f); 
			int z = floor(zd+0.5f); 


			// printf("3: %d %d %d\n", x, y, z);
			x -= xchunk*chunk_size; 
			z -= ychunk*chunk_size;

			if (x >= chunk_size) {
				exchunk3 = xchunk + 1; 
				x -= chunk_size; 
			}else if (x < 0) {
				exchunk3 = xchunk - 1; 
				x += chunk_size; 
			}

			if (z >= chunk_size) {
				eychunk3 = ychunk+1; 
				z -= chunk_size; 
			}else if (z < 0) {
				eychunk3 = ychunk -1; 
				z += chunk_size; 
			}
			if (x >= 0 && y >= 0 && z >= 0 && x < chunk_size && y < chunk_height && z < chunk_size && aChunk[exchunk3>=0][eychunk3>=0][abs(exchunk3)][abs(eychunk3)].blocks_[x][y][z].t != AIR && (y == 49 || aChunk[exchunk3>=0][eychunk3>=0][abs(exchunk3)][abs(eychunk3)].blocks_[x][y+1][z].t == AIR)) {
				x3 = x; 
				y3 = y; 
				z3 = z; 
				d3 = true; 
				fm3 = true;
				break; 
			}
		}
	}

	int ds1 = INT_MAX, ds2 = INT_MAX, ds3 = INT_MAX; 
	if (x1 != INT_MAX) ds1 = ((exchunk1*chunk_size + x1)-(cpx))*((exchunk1*chunk_size + x1)-(cpx)) + (eychunk1*chunk_size + z1-cpz)*(eychunk1*chunk_size + z1-cpz) + (y1-cpy)*(y1-cpy);
	if (x2 != INT_MAX) ds2 = ((exchunk2*chunk_size + x2)-(cpx))*((exchunk2*chunk_size + x2)-(cpx)) + (eychunk2*chunk_size + z2-cpz)*(eychunk2*chunk_size + z2-cpz) + (y2-cpy)*(y2-cpy);
	if (x3 != INT_MAX) ds3 = ((exchunk3*chunk_size + x3)-(cpx))*((exchunk3*chunk_size + x3)-(cpx)) + (eychunk3*chunk_size + z3-cpz)*(eychunk3*chunk_size + z3-cpz) + (y3-cpy)*(y3-cpy);

	int m = std::min(std::min(ds1, ds2), ds3); 
	if (d1 || d2 || d3) {
		if (ds1 == m) {
			*select_x = x1; 
			*select_y = y1; 
			*select_z = z1; 
			if (f1 ) *face = 1;
			if (fm1) *face = -1; 
			*cxchunk = exchunk1;
			*cychunk = eychunk1; 
		}else if (ds2 == m) {
			*select_x = x2; 
			*select_y = y2; 
			*select_z = z2; 
			if (f2) *face = 2; 
			if (fm2) *face = -2;
			*cxchunk = exchunk2;
			*cychunk = eychunk2; 
		}else if (ds3 == m) {
			*select_x = x3; 
			*select_y = y3; 
			*select_z = z3; 
			if (f3) *face = 3; 
			if (fm3) *face = -3; 
			*cxchunk = exchunk3;
			*cychunk = eychunk3; 
		}
		return true;
	}

	return false; 
}

#endif