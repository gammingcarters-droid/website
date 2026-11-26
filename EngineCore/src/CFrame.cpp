#include "Roblox/CFrame.h"
#include <cmath>

namespace Roblox {

CFrame::CFrame(const Vector3& pos, const Vector3& lookAt) {
    Vector3 fwd = (lookAt - pos).Normalized();
    Vector3 right = Vector3(0,1,0).Cross(fwd).Normalized();
    if (right.Magnitude()==0) right = Vector3(1,0,0);
    Vector3 up = fwd.Cross(right).Normalized();
    rot = { right.x, up.x, fwd.x,
            right.y, up.y, fwd.y,
            right.z, up.z, fwd.z };
    position = pos;
}

CFrame CFrame::fromMatrix(const Vector3& pos, const Vector3& vX, const Vector3& vY, const Vector3& vZ) {
    CFrame c; c.rot = {vX.x,vY.x,vZ.x, vX.y,vY.y,vZ.y, vX.z,vY.z,vZ.z}; c.position=pos; return c;
}

CFrame CFrame::Inverse() const {
    // transpose rotation, negate position in local space
    CFrame r;
    r.rot = { rot[0], rot[3], rot[6],
              rot[1], rot[4], rot[7],
              rot[2], rot[5], rot[8] };
    Vector3 p = position;
    r.position = Vector3(-(r.rot[0]*p.x + r.rot[1]*p.y + r.rot[2]*p.z),
                       -(r.rot[3]*p.x + r.rot[4]*p.y + r.rot[5]*p.z),
                       -(r.rot[6]*p.x + r.rot[7]*p.y + r.rot[8]*p.z));
    return r;
}

CFrame CFrame::operator*(const CFrame& o) const {
    CFrame r;
    // rot * o.rot
    for(int i=0;i<3;i++) for(int j=0;j<3;j++){
        float s=0;
        for(int k=0;k<3;k++) s += rot[i*3+k]*o.rot[k*3+j];
        r.rot[i*3+j]=s;
    }
    Vector3 op = o.position;
    r.position = position + Vector3(
        rot[0]*op.x+rot[1]*op.y+rot[2]*op.z,
        rot[3]*op.x+rot[4]*op.y+rot[5]*op.z,
        rot[6]*op.x+rot[7]*op.y+rot[8]*op.z);
    return r;
}

Vector3 CFrame::operator*(const Vector3& v) const {
    return position + Vector3(
        rot[0]*v.x+rot[1]*v.y+rot[2]*v.z,
        rot[3]*v.x+rot[4]*v.y+rot[5]*v.z,
        rot[6]*v.x+rot[7]*v.y+rot[8]*v.z);
}

CFrame CFrame::Lerp(const CFrame& goal, float alpha) const {
    Vector3 p = position + (goal.position-position)*alpha;
    // simple lerp on matrix (not exact but ok)
    CFrame r; r.position=p;
    for(int i=0;i<9;i++) r.rot[i]=rot[i]+(goal.rot[i]-rot[i])*alpha;
    return r;
}

CFrame CFrame::LookAt(const Vector3& pos, const Vector3& target) {
    return CFrame(pos, target);
}

}
