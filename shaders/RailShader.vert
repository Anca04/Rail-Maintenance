#version 330 core

layout(location = 0) in vec3 v_position;
layout(location = 1) in vec3 v_normal;
layout(location = 2) in vec2 v_texcoord;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Projection;

uniform int isDamaged;
uniform float time;
uniform float damageAmount;

out vec3 fragNormal;
out vec3 fragColor;

void main() {
	vec3 pos = v_position;

	if (isDamaged == 1) {
		float wave = sin(pos.z * 15.0 + time * 10.0);

		pos.y += wave * 0.15 * damageAmount;

		pos.x += sin(time * 5.0) * 0.05 * damageAmount;
	}

	fragNormal = normalize(mat3(Model) * v_normal);
	fragColor = vec3(1.0);

	gl_Position = Projection * View * Model * vec4(pos, 1.0);
}