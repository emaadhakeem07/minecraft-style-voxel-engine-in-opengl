#ifndef H_TERRAIN
#define H_TERRAIN

#include <random>
#include <algorithm>
#include <cstring>
#include "glad.h"
#include "shader.h"
#include <cmath>
#include <stdlib.h>
#include <math.h>

enum BLOCKS {
    AIR,
    GRASS,
    WOOD,
    LEAVES,
    GLASS,
    WATER,
    STONE,
    BEDROCK,
    NRB
};

enum STATUS {
	NORMAL,
	ON_FIRE,
	NRS
};

typedef struct block {
	enum BLOCKS t;
	enum STATUS status;
	int water_height; // 0 1 2 3 4
} block;

typedef struct chunk {
	block*** blocks_;
} chunk;

const int chunk_size = 16;
const int chunk_height = 32;
const int grass_determiner = 8;

const float terrain_frequency = 0.02f;
const int terrain_octaves = 4;
const float terrain_base = 8.0f;
const float terrain_amplitude = 14.0f;
const int terrain_max_height = 20;
const int water_level = 5;

block blocks_data[chunk_size+1][chunk_height][chunk_size+1]; // x, y, z
int glass_blocks[100000][5]; int gbs = 0;

int find_g_height(int x, int y, int , int);
int find_g_height2(int x, int y, int , int);
void set_block(int chunk_x, int chunk_y, int x, int y, int z, block b_t);
block get_block(int chunk_x, int chunk_y, int x, int y, int z);
void generateTerrain(unsigned int seed,
					bool up, bool down, bool right, bool left,
					int dUp[1+ chunk_size/grass_determiner], int dDown[1+ chunk_size/grass_determiner], int dRight[1+ chunk_size/grass_determiner],
					int dLeft[1+ chunk_size/grass_determiner], int cx, int cy);
void createChunk(int x, int y, int seed);
void free_memory();

static unsigned char perlin_perm[512];
static bool perlin_ready = false;
static unsigned int perlin_seed = 0;

static void perlin_init(unsigned int seed) {
	unsigned char p[256];
	for (int i = 0; i < 256; i++) p[i] = (unsigned char)i;
	std::mt19937 rng(seed);
	for (int i = 255; i > 0; i--) {
		int j = rng() % (i + 1);
		std::swap(p[i], p[j]);
	}
	for (int i = 0; i < 512; i++) perlin_perm[i] = p[i & 255];
	perlin_seed = seed;
	perlin_ready = true;
}

static void ensure_perlin(unsigned int seed) {
	if (!perlin_ready || perlin_seed != seed) perlin_init(seed);
}

static unsigned int world_seed = 0;

static float perlin_fade(float t) {
	return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

static float perlin_lerp(float a, float b, float t) {
	return a + t * (b - a);
}

static float perlin_grad(int hash, float x, float z) {
	switch (hash & 7) {
		case 0:  return  x + z;
		case 1:  return -x + z;
		case 2:  return  x - z;
		case 3:  return -x - z;
		case 4:  return  x;
		case 5:  return -x;
		case 6:  return  z;
		default: return -z;
	}
}

static float perlin2(float x, float z) {
	float fx = floorf(x), fz = floorf(z);
	int xi = (int)fx & 255;
	int zi = (int)fz & 255;
	float xf = x - fx;
	float zf = z - fz;
	float u = perlin_fade(xf);
	float v = perlin_fade(zf);

	int aa = perlin_perm[perlin_perm[xi] + zi];
	int ab = perlin_perm[perlin_perm[xi] + zi + 1];
	int ba = perlin_perm[perlin_perm[xi + 1] + zi];
	int bb = perlin_perm[perlin_perm[xi + 1] + zi + 1];

	float x1 = perlin_lerp(perlin_grad(aa, xf, zf), perlin_grad(ba, xf - 1.0f, zf), u);
	float x2 = perlin_lerp(perlin_grad(ab, xf, zf - 1.0f), perlin_grad(bb, xf - 1.0f, zf - 1.0f), u);
	return perlin_lerp(x1, x2, v);
}

static float perlin_fbm(float x, float z) {
	float sum = 0.0f, amp = 1.0f, norm = 0.0f;
	float freq = terrain_frequency;
	for (int o = 0; o < terrain_octaves; o++) {
		sum  += perlin2(x * freq, z * freq) * amp;
		norm += amp;
		amp  *= 0.5f;
		freq *= 2.0f;
	}
	return sum / norm;
}

static int terrain_height(int wx, int wz) {
	float n = perlin_fbm((float)wx, (float)wz);
	int h = (int)floorf(terrain_base + n * terrain_amplitude);
	if (h < 1) h = 1;
	if (h > terrain_max_height) h = terrain_max_height;
	return h;
}

void allocateChunkMemory(chunk* _chunk) {
	_chunk->blocks_ = (block***)malloc((chunk_size+1)*sizeof(block**));
	for (int i =0; i< chunk_size+1;i++) {
		_chunk->blocks_[i] = (block**) malloc((chunk_height)*sizeof(block*));
		for (int j = 0;j < chunk_height;j++) {
			_chunk->blocks_[i][j] = (block*) malloc((chunk_size+1)*sizeof(block));
		}
	}
}

int xchunk = 0, ychunk = 0;

const int total_chunks = 20;

chunk aChunk[2][2][total_chunks][total_chunks]; //0 -> -ve  1 -> +ve
bool hRendered[2][2][total_chunks][total_chunks];

void createWorld(unsigned int seed) {
	world_seed = seed;
	for (int i = 0;i < 2;i ++) {
		for (int j = 0;j < 2;j++) {
			for (int k = 0; k < total_chunks;k++) {
				for (int l = 0; l < total_chunks; l++) {
					hRendered[i][j][k][l] = 0;
				}
			}
		}
	}
	hRendered[1][1][0][0] = 1;
	allocateChunkMemory(&aChunk[1][1][0][0]);
	generateTerrain(seed, false, false, false, false, NULL, NULL, NULL, NULL, 0, 0);
}

void updateTerrain(unsigned int seed) {
	if (!hRendered[xchunk+1 >= 0][ychunk >= 0][abs(xchunk+1)][abs(ychunk)]) {
		hRendered[xchunk+1 >= 0][ychunk >= 0][abs(xchunk+1)][abs(ychunk)] = 1;
		createChunk(xchunk+1, ychunk, seed);
	}
	if (!hRendered[xchunk-1 >= 0][ychunk >= 0][abs(xchunk-1)][abs(ychunk)]) {
		hRendered[xchunk-1 >= 0][ychunk >= 0][abs(xchunk-1)][abs(ychunk)] = 1;
		createChunk(xchunk-1, ychunk, seed);
	}
	if (!hRendered[xchunk >= 0][ychunk+1 >= 0][abs(xchunk)][abs(ychunk+1)]) {
		hRendered[xchunk >= 0][ychunk+1 >= 0][abs(xchunk)][abs(ychunk+1)] = 1;
		createChunk(xchunk, ychunk+1, seed);
	}
	if (!hRendered[xchunk >= 0][ychunk-1 >= 0][abs(xchunk)][abs(ychunk-1)]) {
		hRendered[xchunk >= 0][ychunk-1 >= 0][abs(xchunk)][abs(ychunk-1)] = 1;
		createChunk(xchunk, ychunk-1, seed);
	}

	if (!hRendered[xchunk+1 >= 0][ychunk+1 >= 0][abs(xchunk+1)][abs(ychunk+1)]) {
		hRendered[xchunk+1 >= 0][ychunk+1 >= 0][abs(xchunk+1)][abs(ychunk+1)] = 1;
		createChunk(xchunk+1, ychunk+1, seed);
	}
	if (!hRendered[xchunk-1 >= 0][ychunk-1 >= 0][abs(xchunk-1)][abs(ychunk-1)]) {
		hRendered[xchunk-1 >= 0][ychunk-1 >= 0][abs(xchunk-1)][abs(ychunk-1)] = 1;
		createChunk(xchunk-1, ychunk-1, seed);
	}
	if (!hRendered[xchunk-1 >= 0][ychunk+1 >= 0][abs(xchunk-1)][abs(ychunk+1)]) {
		hRendered[xchunk-1 >= 0][ychunk+1 >= 0][abs(xchunk-1)][abs(ychunk+1)] = 1;
		createChunk(xchunk-1, ychunk+1, seed);
	}
	if (!hRendered[xchunk+1 >= 0][ychunk-1 >= 0][abs(xchunk+1)][abs(ychunk-1)]) {
		hRendered[xchunk+1 >= 0][ychunk-1 >= 0][abs(xchunk+1)][abs(ychunk-1)] = 1;
		createChunk(xchunk+1, ychunk-1, seed);
	}
}

void update_water(int cx, int cy) {
	for (int x = 0;x < chunk_size; x++) {
		for (int z = 0; z < chunk_size; z++) {
			for (int y = 0; y < chunk_height-1; y++) {
				if (get_block(cx, cy, x, y, z).t != WATER && get_block(cx, cy, x, y+1, z).t != WATER) {
					int wh  = ((get_block(cx, cy, x+1, y, z).water_height + get_block(cx, cy, x-1, y, z).water_height + get_block(cx, cy, x, y, z+1).water_height + get_block(cx, cy, x, y, z-1).water_height) /4) -1;
					if (wh > 0) {
						block sb = {WATER, NORMAL, wh};
						set_block(cx, cy, x, y, z, sb);
					}
				}
			}
		}
	}
}

void render_block(int cx, int cy, float cpx, float cpy, float cpz, int x, int y, int z, Shader shader_program_1,
			      unsigned int VAO_0, unsigned int VAO_90, unsigned int VAO_180, unsigned int VAO_270,
				  unsigned int VAO_up, unsigned int VAO_down) {
	glUniform1i(glGetUniformLocation(shader_program_1.ID, "st"), aChunk[cx>=0][cy>=0][abs(cx)][abs(cy)].blocks_[x][y][z].status);
    glUniform1i(glGetUniformLocation(shader_program_1.ID, "block"), aChunk[cx>=0][cy>=0][abs(cx)][abs(cy)].blocks_[x][y][z].t);

    block self = get_block(cx, cy, x, y, z);

    if (self.t == WATER) {
		glStencilFunc(GL_ALWAYS, 3, 0xFF);
    }else {
		glStencilFunc(GL_ALWAYS, 1, 0xFF);
    }
	glStencilMask(0xFF);

    if (aChunk[cx>=0][cy>=0][abs(cx)][abs(cy)].blocks_[x][y][z].t != AIR) {
        float nrml[3] = {0.0f, 0.0f, 0.0f};
        float k = 0.0f;
        if (self.t == WATER) {
        	k = ((float)self.water_height)/4.0f;
        }
        glUniform1f(glGetUniformLocation(shader_program_1.ID, "water_height"), k);
        glUniform3f(glGetUniformLocation(shader_program_1.ID, "b_pos"), (float) x+cx*chunk_size, (float) y, (float) z + cy*chunk_size);
        glUniform3f(glGetUniformLocation(shader_program_1.ID, "offset"), (float)(x + cx*chunk_size)-cpx, (float)y-cpy, (float)(z + cy*chunk_size) - cpz);
        if (get_block(cx, cy, x+1, y, z).t == AIR || get_block(cx, cy, x+1, y, z).t == GLASS || (get_block(cx, cy, x+1, y, z).t == WATER && self.t != WATER)) {
            glBindVertexArray(VAO_90);
            glUniform3f(glGetUniformLocation(shader_program_1.ID, "normal"), 1.0f,  0.0f, 0.0f);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }
        if (get_block(cx, cy, x-1, y, z).t == AIR || get_block(cx, cy, x-1, y, z).t == GLASS || (get_block(cx, cy, x-1, y, z).t == WATER && self.t != WATER)) {
            glBindVertexArray(VAO_270);
            glUniform3f(glGetUniformLocation(shader_program_1.ID, "normal"), -1.0f, 0.0f, 0.0f);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }
        if (y != chunk_height-1 && (get_block(cx, cy, x, y+1, z).t == AIR || get_block(cx, cy, x, y+1, z).t == GLASS || (get_block(cx, cy, x, y+1, z).t == WATER && self.t != WATER))) {
            glBindVertexArray(VAO_up);
            glUniform3f(glGetUniformLocation(shader_program_1.ID, "normal"), 0.0f,  1.0f, 0.0f);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }
        if (y != 0 && (get_block(cx, cy, x, y-1, z).t == AIR || get_block(cx, cy, x, y-1, z).t == GLASS || (get_block(cx, cy, x, y-1, z).t == WATER && self.t != WATER))) {
            glBindVertexArray(VAO_down);
            glUniform3f(glGetUniformLocation(shader_program_1.ID, "normal"), 0.0f, -1.0f, 0.0f);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }
        if (get_block(cx, cy, x, y, z+1).t == AIR || get_block(cx, cy, x, y, z+1).t == GLASS|| (get_block(cx, cy, x, y, z+1).t == WATER && self.t != WATER)) {
            glBindVertexArray(VAO_0);
            glUniform3f(glGetUniformLocation(shader_program_1.ID, "normal"), 0.0f,  0.0f, 1.0f);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }
        if (get_block(cx, cy, x, y, z-1).t == AIR || get_block(cx, cy, x, y, z-1).t == GLASS || (get_block(cx, cy, x, y, z-1).t == WATER && self.t != WATER)) {
            glBindVertexArray(VAO_180);
            glUniform3f(glGetUniformLocation(shader_program_1.ID, "normal"), 0.0f, 0.0f, -1.0f);
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }
    }
}

void renderChunk(int cx, int cy, float cpx, float cpy, float cpz,
				 unsigned int VAO_0, unsigned int VAO_90, unsigned int VAO_180, unsigned int VAO_270,
				 unsigned int VAO_up, unsigned int VAO_down, Shader shader_program_1) { // remove ty while calling the function
	glUseProgram(shader_program_1.ID);
	// update_water(cx, cy);
    for (int x = 0;x < chunk_size; x++) {
        for (int y = 0;y < chunk_height; y++) {
            for (int z = 0;z < chunk_size; z++) {
            	if (get_block(cx, cy, x, y, z).t == GLASS || get_block(cx, cy, x, y, z).t == WATER) {
            		glass_blocks[gbs][0] = x, glass_blocks[gbs][1] = y, glass_blocks[gbs][2] = z, glass_blocks[gbs][3] = cx, glass_blocks[gbs][4] = cy;
            		gbs++;
            		continue;
            	}
                render_block(cx, cy, cpx, cpy, cpz, x, y, z, shader_program_1, VAO_0, VAO_90, VAO_180, VAO_270, VAO_up, VAO_down);
            }
        }
    }
}

void renderGlass(float cpx, float cpy, float cpz, unsigned int VAO_0,
				 unsigned int VAO_90, unsigned int VAO_180, unsigned int VAO_270,
				 unsigned int VAO_up, unsigned int VAO_down, Shader shader_program_1) {
	for (int i = 0; i < gbs; i++) {
		render_block(glass_blocks[i][3], glass_blocks[i][4], cpx, cpy, cpz, glass_blocks[i][0], glass_blocks[i][1], glass_blocks[i][2], shader_program_1, VAO_0, VAO_90, VAO_180, VAO_270, VAO_up, VAO_down);
	}
	gbs =0;
}

void createChunk(int x, int y, int seed) {
	allocateChunkMemory(&aChunk[x >= 0][y>=0][abs(x)][abs(y)]);
	generateTerrain(seed, false, false, false, false, NULL, NULL, NULL, NULL, x, y);
}

void generateTerrain(unsigned int seed,
					bool up, bool down, bool right, bool left,
					int dUp[1+ chunk_size/grass_determiner], int dDown[1+ chunk_size/grass_determiner], int dRight[1+ chunk_size/grass_determiner],
					int dLeft[1+ chunk_size/grass_determiner], int cx, int cy) {

	ensure_perlin(world_seed);
	chunk* ch = &aChunk[cx>=0][cy>=0][abs(cx)][abs(cy)];

	block empty = {AIR, NORMAL, 0};
	for (int i = 0; i <= chunk_size; i++) {
		for (int j = 0; j < chunk_height; j++) {
			for (int k = 0; k <= chunk_size; k++) {
				ch->blocks_[i][j][k] = empty;
			}
		}
	}

	int hmap[chunk_size+1][chunk_size+1];
	for (int x = 0; x <= chunk_size; x++) {
		for (int z = 0; z <= chunk_size; z++) {
			hmap[x][z] = terrain_height(cx*chunk_size + x, cy*chunk_size + z);
		}
	}

	for (int x = 0; x <= chunk_size; x++) {
		for (int z = 0; z <= chunk_size; z++) {
			int h = hmap[x][z];
			for (int y = 0; y <= h; y++) {
				ch->blocks_[x][y][z].t = GRASS;
			}
			for (int y = h + 1; y <= water_level; y++) {
				block sb = {WATER, NORMAL, 4};
				ch->blocks_[x][y][z] = sb;
			}
		}
	}

	unsigned int chunk_seed = world_seed * 73856093u ^ (unsigned int)cx * 19349663u ^ (unsigned int)cy * 83492791u;
	std::mt19937 rng(chunk_seed);

	int trees[chunk_size][chunk_size];
	memset(trees, 0, sizeof(trees));

	for (int x = 4; x < chunk_size-3; x++) {
		for (int z = 4; z< chunk_size-3; z++) {
			int nTrees = trees[x][z] - trees[x-4][z] - trees[x][z-4] + trees[x-4][z-4];
			unsigned int k = rng();
			bool draw= false;
			if ( 1 <= nTrees && nTrees <= 3) {
				if (k%7 == 1) {
					trees[x][z] = trees[x-1][z] + trees[x][z-1] -trees[x-1][z-1] + 1;
					draw = true;
				}
			}else {
				if (k%30 == 1) {
					trees[x][z] = trees[x-1][z] + trees[x][z-1] -trees[x-1][z-1] + 1;
					draw = true;
				}
			}

			if (draw && hmap[x][z] >= water_level) {
				int height = rng()%3 + 7;
				int hl = hmap[x][z];
				int top = hl + height;

				for (int i = 1;i < height;i++) {
					ch->blocks_[x][i + hl][z].t = WOOD;
				}

				auto leaf = [&](int dx, int dy, int dz) {
					block& b = ch->blocks_[x + dx][top + dy][z + dz];
					if (b.t == AIR) b.t = LEAVES;
				};

				leaf(0, 0, 0);

				leaf(-1, -1, 0); leaf(1, -1, 0); leaf(0, -1, 1); leaf(0, -1, -1);

				for (int dx = -2; dx <= 2; dx++) {
					for (int dz = -2; dz <= 2; dz++) {
						if (dx == 0 && dz == 0) continue;
						if (abs(dx) == 2 && abs(dz) == 2) continue;
						leaf(dx, -2, dz);
					}
				}
			}
		}
	}
}

int find_g_height2(int x, int z, int cx, int cz) {
	int g_height = -1;
	int l = 0, r = chunk_height;
	while (l < r) {
		int mid = (l + r)/2;
		if (blocks_data[x][mid][z].t == GRASS) {
			g_height = mid;
			l = mid+1;
		}else {
			r = mid-1;
		}
	}

	return g_height;
}

int find_g_height(int x, int z, int cx, int cz) {
	chunk* ch = &aChunk[cx >=0][cz >= 0][abs(cx)][abs(cz)];
	for (int y = chunk_height-1; y >= 0; y--) {
		if (ch->blocks_[x][y][z].t == GRASS) return y;
	}
	return -1;
}

void updateChunkCoords(float cpx, float cpy, float cpz) {
	int cx = floor(cpx)/chunk_size;
	int cy = floor(cpz)/chunk_size;
	xchunk = cx;
	ychunk = cy;
}

void set_block(int chunk_x, int chunk_y, int x, int y, int z, block b_t) {
	int ck_x = chunk_x + floor(((float) x)/((float) chunk_size));
	int xk = (x + chunk_size) % chunk_size;
	int ck_y = chunk_y + floor(((float) z)/((float) chunk_size));
	int zk = (z + chunk_size) % chunk_size;
	if (!hRendered[ck_x>=0][ck_y>=0][abs(ck_x)][abs(ck_y)]) {
		return;
	}
	aChunk[ck_x>=0][ck_y>=0][abs(ck_x)][abs(ck_y)].blocks_[xk][y][zk] = b_t;
}

block get_block(int chunk_x, int chunk_y, int x, int y, int z) {
	int ck_x = chunk_x + floor(((float) x)/((float) chunk_size));
	int xk = (x + chunk_size) % chunk_size;
	int ck_y = chunk_y + floor(((float) z)/((float) chunk_size));
	int zk = (z + chunk_size) % chunk_size;
	if (!hRendered[ck_x>=0][ck_y>=0][abs(ck_x)][abs(ck_y)]) {
		block br = {NRB, NRS, 0};
		return br;
	}
	return aChunk[ck_x>=0][ck_y>=0][abs(ck_x)][abs(ck_y)].blocks_[xk][y][zk];
}

block get_block(int chunk_x, int chunk_y, int x, int y, int z, int* sx, int* sy, int* sz, int* schx, int* schy) {
	int ck_x = chunk_x + floor(((float) x)/((float) chunk_size));
	int xk = (x + chunk_size) % chunk_size;
	int ck_y = chunk_y + floor(((float) z)/((float) chunk_size));
	int zk = (z + chunk_size) % chunk_size;
	if (!hRendered[ck_x>=0][ck_y>=0][abs(ck_x)][abs(ck_y)]) {
		block br = {NRB, NRS, 0};
		return br;
	}
	*sx = xk;
	*sy = y;
	*sz = zk;
	*schx = ck_x;
	*schy = ck_y;
	return aChunk[ck_x>=0][ck_y>=0][abs(ck_x)][abs(ck_y)].blocks_[xk][y][zk];
}

void free_memory() {
	for (int i =0 ;i < 2;i++) {
		for (int j = 0;j < 2;j++) {
			for (int x = 0; x < total_chunks; x++) {
				for (int y = 0; y < total_chunks; y++) {
					if (hRendered[i][j][x][y]) {
						for (int i1 =0; i1< chunk_size+1;i1++) {
							for (int j1 = 0;j1 < chunk_height;j1++) {
								free(aChunk[i][j][x][y].blocks_[i1][j1]);
							}
						}
					}
				}
			}
		}
	}
}

#endif