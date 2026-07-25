#version 330 core

layout(location = 0) in vec3 v_position;
layout(location = 1) in vec3 v_normal;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

uniform int isDamaged;
uniform float time;
uniform float damageAmount;

out vec3 fragNormal;
out vec3 fragPos;

void main() {
	vec3 pos = v_position;

	if (isDamaged == 1) {
		float wave = sin(pos.z * 15.0 + time * 10.0);

		pos.y += wave * 0.2 * damageAmount;

		pos.x += sin(time * 8.0) * 0.1 * damageAmount;
	}

	fragPos = vec3(Model * vec4(pos, 1.0));

	mat3 normalMatrix = transpose(inverse(mat3(Model)));
	fragNormal = normalize(mat3(Model) * v_normal);

	gl_Position = Projection * View * Model * vec4(pos, 1.0);
}