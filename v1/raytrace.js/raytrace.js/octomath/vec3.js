class vec3
{
    constructor(x, y, z)
    {
        if (x != undefined && x != null && y != undefined && y != null && z != undefined && z != null)
        {
            this.x = x;
            this.y = y;
            this.z = z;
        }
    }

    serialize() {
        return { x: this.x, y: this.y, z: this.z };
    }

    static deserialize(obj) {
        return new vec3(obj.x, obj.y, obj.z);
    }
}

// Cross product of two vec3
function vec3_cross(v1, v2) {
    let result = new vec3();
    result.x = v1.y * v2.z - v1.z * v2.y;
    result.y = v1.z * v2.x - v1.x * v2.z;
    result.z = v1.x * v2.y - v1.y * v2.x;
    return result;
}

// Normalize a vec3
function vec3_normalize(v) {
    let magnitude = vec3_magnitude(v);
    if (magnitude == 0.0) {
        return new vec3(0.0, 0.0, 0.0);
    }
    return new vec3(v.x / magnitude, v.y / magnitude, v.z / magnitude);
}

// Function to negate a vec3
function vec3_negate(v)
{
    return new vec3(-v.x, -v.y, -v.z);
}

// Magnitude of a vec3
function vec3_magnitude(v) {
    return Math.sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// Distance between two vec3 (magnitude of difference)
function vec3_magnitude2(v1, v2) {
    return vec3_magnitude(vec3_subtract(v1, v2));
}

function vec3_magnitude_sq(v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

function vec3_magnitude_sq2(v1, v2) {
    return vec3_magnitude_sq(vec3_subtract(v1, v2));
}

// Dot product of two vec3
function vec3_dot(v1, v2) {
    return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

// Scalar creation
function vec3_scalar(scalar) {
    return new vec3(scalar, scalar, scalar);
}

function vec3_add_scalar(v1, scalar)
{
    return new vec3(v1.x + scalar, v1.y + scalar, v1.z + scalar);
}

function vec3_subtract_scalar(v1, scalar)
{
    return new vec3(v1.x - scalar, v1.y - scalar, v1.z - scalar);
}

function vec3_multiply_scalar(v1, scalar)
{
    return new vec3(v1.x * scalar, v1.y * scalar, v1.z * scalar);
}

// NOTE: COULD FAIL
function vec3_divide_scalar(v1, scalar)
{
    return new vec3(v1.x / scalar, v1.y / scalar, v1.z / scalar);
}

// Add two vec3
function vec3_add(v1, v2) {
    return new vec3(v1.x + v2.x, v1.y + v2.y, v1.z + v2.z);
}

// Subtract two vec3
function vec3_subtract(v1, v2) {
    return new vec3(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z);
}

// Multiply two vec3 component-wise
function vec3_multiply(v1, v2) {
    return new vec3(v1.x * v2.x, v1.y * v2.y, v1.z * v2.z);
}

// Divide two vec3 component-wise
function vec3_divide(v1, v2) {
    return new vec3(
        v2.x != 0.0 ? v1.x / v2.x : 0.0,
        v2.y != 0.0 ? v1.y / v2.y : 0.0,
        v2.z != 0.0 ? v1.z / v2.z : 0.0
    );
}