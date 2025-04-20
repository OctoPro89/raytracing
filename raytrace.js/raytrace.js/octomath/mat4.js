class mat4
{
    constructor(farray)
    {
        if (farray != undefined && farray != null)
        {
            this.r = farray;
        }
        else
        {
            this.r = [
                [ 0, 0, 0, 0 ],
                [ 0, 0, 0, 0 ],
                [ 0, 0, 0, 0 ],
                [ 0, 0, 0, 0 ]
            ];
        }
    }
}

// Create an identity matrix
function mat4_identity() {
    let result = new mat4();
    for (let i = 0; i < 4; i++) {
        result.r[i][i] = 1.0;
    }

    return result;
}

// Multiply two matrices
function mat4_multiply(m1, m2) {
    assert(m1 != undefined && m1 != null && m2 != undefined && m2 != null, "Invalid parameters for mat4_multiply");

    let result = new mat4();
    for (let i = 0; i < 4; i++) {
        for (let j = 0; j < 4; j++) {
            for (let k = 0; k < 4; k++) {
                result.r[i][j] += m1.r[i][k] * m2.r[k][j];
            }
        }
    }
    return result;
}

// Affine transformation matrix
function mat4_affine_transformation(scaling, rotation_origin, rotation_quat, translation) {
    let scale = mat4_identity();
    scale.r[0][0] = scaling.x;
    scale.r[1][1] = scaling.y;
    scale.r[2][2] = scaling.z;

    // Rotation matrix from quaternion
    let xx = rotation_quat.x * rotation_quat.x;
    let yy = rotation_quat.y * rotation_quat.y;
    let zz = rotation_quat.z * rotation_quat.z;
    let xy = rotation_quat.x * rotation_quat.y;
    let xz = rotation_quat.x * rotation_quat.z;
    let yz = rotation_quat.y * rotation_quat.z;
    let wx = rotation_quat.w * rotation_quat.x;
    let wy = rotation_quat.w * rotation_quat.y;
    let wz = rotation_quat.w * rotation_quat.z;

    let rotation = mat4_identity();
    rotation.r[0][0] = 1 - 2 * (yy + zz);
    rotation.r[0][1] = 2 * (xy - wz);
    rotation.r[0][2] = 2 * (xz + wy);
    rotation.r[1][0] = 2 * (xy + wz);
    rotation.r[1][1] = 1 - 2 * (xx + zz);
    rotation.r[1][2] = 2 * (yz - wx);
    rotation.r[2][0] = 2 * (xz - wy);
    rotation.r[2][1] = 2 * (yz + wx);
    rotation.r[2][2] = 1 - 2 * (xx + yy);

    let translation_matrix = mat4_identity();
    translation_matrix.r[0][3] = translation.x;
    translation_matrix.r[1][3] = translation.y;
    translation_matrix.r[2][3] = translation.z;

    let multiplied = mat4_multiply(rotation, scale);
    return mat4_multiply(translation_matrix, multiplied);
}

// LookAt matrix (right-handed)
function mat4_lookat_rh(eye_position, focus_position, up) {
    let z_axis = vec3_normalize(vec3_subtract(eye_position, focus_position)); // Forward vector (negative look direction)
    let x_axis = vec3_normalize(vec3_cross(up, z_axis));                      // Right vector
    let y_axis = vec3_cross(z_axis, x_axis);                                  // Recalculated Up vector

    let result = mat4_identity();
    result.r[0][0] = x_axis.x; result.r[0][1] = y_axis.x; result.r[0][2] = z_axis.x; result.r[0][3] = 0.0;
    result.r[1][0] = x_axis.y; result.r[1][1] = y_axis.y; result.r[1][2] = z_axis.y; result.r[1][3] = 0.0;
    result.r[2][0] = x_axis.z; result.r[2][1] = y_axis.z; result.r[2][2] = z_axis.z; result.r[2][3] = 0.0;

    result.r[3][0] = -vec3_dot(x_axis, eye_position);
    result.r[3][1] = -vec3_dot(y_axis, eye_position);
    result.r[3][2] = -vec3_dot(z_axis, eye_position);
    result.r[3][3] = 1.0;

    return result;
}

function mat4_lookto_rh(eye_position, direction, up)
{
    let result = new mat4;

    let z = vec3_multiply_scalar(vec3_normalize(direction), -1.0); // RH -> reverse forward
    let x = vec3_normalize(vec3_cross(up, z)); // Right
    let y = vec3_cross(z, x); // Up

    result.r[0][0] = x.x; result.r[1][0] = x.y; result.r[2][0] = x.z; result.r[3][0] = -vec3_dot(x, eye_position);
    result.r[0][1] = y.x; result.r[1][1] = y.y; result.r[2][1] = y.z; result.r[3][1] = -vec3_dot(y, eye_position);
    result.r[0][2] = z.x; result.r[1][2] = z.y; result.r[2][2] = z.z; result.r[3][2] = -vec3_dot(z, eye_position);
    result.r[0][3] = 0;   result.r[1][3] = 0;   result.r[2][3] = 0;   result.r[3][3] = 1;

    return result;
}

// Perspective projection matrix (right-handed)
function mat4_perspective_fov_rh(fov_y, aspect_ratio, near_z, far_z) {
    let f = 1.0 / Math.tan(fov_y /2);
    const nf = 1 / (near_z - far_z);

    let result = new mat4();
    result.r = [
        [ f / aspect_ratio, 0, 0, 0 ],
        [ 0, f, 0, 0 ],
        [ 0, 0, (far_z + near_z) * nf, -1 ],
        [ 0, 0, (2 * far_z * near_z) * nf, 0 ]
    ];

    return result;
}

// Orthographic projection matrix (right-handed)
function mat4_orthographic_rh(view_width, view_height, near_z, far_z) {
    let result = mat4_identity();

    result.r[0][0] = 2.0 / view_width;
    result.r[1][1] = 2.0 / view_height;
    result.r[2][2] = 1.0 / (near_z - far_z);
    result.r[2][3] = near_z / (near_z - far_z);

    return result;
}

/* this needs to be fixed, the temp variable
// Inverse of a matrix
function mat4_inverse(m) {
    let result = new mat4();
    let temp = [[]];

    // Initialize augmented matrix with input matrix and identity matrix
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            temp[i][j] = m->r[i][j];
            temp[i][j + 4] = (i == j) ? 1.0f : 0.0f;
        }
    }

    // Perform Gaussian elimination
    for (int i = 0; i < 4; i++) {
        float pivot = temp[i][i];
        if (fabsf(pivot) < 1e-6f) {
            // Singular matrix
            return result;
        }

        // Normalize the pivot row
        for (int j = 0; j < 8; j++) {
            temp[i][j] /= pivot;
        }

        // Eliminate other rows
        for (int k = 0; k < 4; k++) {
            if (k != i) {
                float factor = temp[k][i];
                for (int j = 0; j < 8; j++) {
                    temp[k][j] -= factor * temp[i][j];
                }
            }
        }
    }

    // Extract the inverse matrix
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            result.r[i][j] = temp[i][j + 4];
        }
    }

    return result;
}
*/