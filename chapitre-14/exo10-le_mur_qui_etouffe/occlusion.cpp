#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

typedef long long ll;

// signe de l'orientation du triplet (a, b, c)
static int orient(ll ax, ll az, ll bx, ll bz, ll cx, ll cz) {
    ll v = (bx - ax) * (cz - az) - (bz - az) * (cx - ax);
    return (v > 0) - (v < 0);
}

// c est-il dans le rectangle englobant du segment a-b ? (cas colineaire)
static bool dansBoite(ll ax, ll az, ll bx, ll bz, ll cx, ll cz) {
    return min(ax, bx) <= cx && cx <= max(ax, bx) &&
           min(az, bz) <= cz && cz <= max(az, bz);
}

// vrai si les segments [p1,p2] et [p3,p4] se coupent ou se touchent (bouts compris)
static bool seCoupent(ll p1x, ll p1z, ll p2x, ll p2z,
                      ll p3x, ll p3z, ll p4x, ll p4z) {
    int o1 = orient(p1x, p1z, p2x, p2z, p3x, p3z);
    int o2 = orient(p1x, p1z, p2x, p2z, p4x, p4z);
    int o3 = orient(p3x, p3z, p4x, p4z, p1x, p1z);
    int o4 = orient(p3x, p3z, p4x, p4z, p2x, p2z);

    if (o1 != o2 && o3 != o4) return true;
    if (o1 == 0 && dansBoite(p1x, p1z, p2x, p2z, p3x, p3z)) return true;
    if (o2 == 0 && dansBoite(p1x, p1z, p2x, p2z, p4x, p4z)) return true;
    if (o3 == 0 && dansBoite(p3x, p3z, p4x, p4z, p1x, p1z)) return true;
    if (o4 == 0 && dansBoite(p3x, p3z, p4x, p4z, p2x, p2z)) return true;
    return false;
}

struct Mur { ll x1, z1, x2, z2; };

int main() {
    ll e, sx, sz;
    cin >> e >> sx >> sz;

    int W;
    cin >> W;
    vector<Mur> murs(W);
    for (int i = 0; i < W; i++)
        cin >> murs[i].x1 >> murs[i].z1 >> murs[i].x2 >> murs[i].z2;

    int N;
    cin >> N;

    // les trois cibles : la source, puis decalee en x, puis decalee en z
    ll cx[3] = {sx, sx + e, sx};
    ll cz[3] = {sz, sz, sz + e};

    ll prevV1 = 0, prevV3 = 0, prevC1 = 0, prevC3 = 0;
    (void)prevC1; (void)prevC3;
    ll s1 = 0, s3 = 0;

    for (int i = 1; i <= N; i++) {
        ll lx, lz;
        cin >> lx >> lz;

        int bloque[3] = {0, 0, 0};
        for (int r = 0; r < 3; r++) {
            for (int m = 0; m < W; m++) {
                if (seCoupent(lx, lz, cx[r], cz[r],
                              murs[m].x1, murs[m].z1, murs[m].x2, murs[m].z2)) {
                    bloque[r] = 1;
                    break;
                }
            }
        }

        int b1 = bloque[0];
        int b3 = bloque[0] + bloque[1] + bloque[2];

        // volume et coupure en milliemes
        ll v1 = 1000 - 700 * b1;
        ll c1 = 1000 - 900 * b1;
        // 700*b3/3 arrondi au plus proche, en entiers : (2*x + 3) / 6 avec x = 700*b3
        ll v3 = 1000 - (2 * 700 * b3 + 3) / 6;
        ll c3 = 1000 - 300 * b3;

        cout << i << " UN " << b1 << " " << v1 << " " << c1
             << " TROIS " << b3 << " " << v3 << " " << c3 << "\n";

        if (i > 1) {
            s1 = max(s1, llabs(v1 - prevV1));
            s3 = max(s3, llabs(v3 - prevV3));
        }
        prevV1 = v1;
        prevV3 = v3;
    }

    cout << "SAUT_MAX UN " << s1 << " TROIS " << s3 << "\n";
    return 0;
}

