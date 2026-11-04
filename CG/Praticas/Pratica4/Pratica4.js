import * as THREE from 'three';
import { OrbitControls } from 'three/addons/controls/OrbitControls.js';

export function main(container_id) {
    // Elemento HTML com o modelo gráfico
    const container = document.getElementById(container_id);
    container.width = 512;
    container.height = 512;

    // Construtor (Renderer) do modelo gráfico
    const renderer = new THREE.WebGLRenderer({ alpha: true });
    renderer.setPixelRatio(window.devicePixelRatio);
    renderer.setSize(
        container.width,
        container.height);
    renderer.setClearColor("khaki", 0.25);
    // Ligar elemento <-> construtor
    container.appendChild(renderer.domElement);

    // Câmara para observar o modelo
    const camera = new THREE.PerspectiveCamera(
        35,       // abertura
        container.width / container.height,  // proporção largura/altura
        0.1,      // corte perto
        10000     // corte longe
    );
    camera.position.set(-2.5, 0, 20);

    // Controlos da câmara
    const controls = new OrbitControls(
        camera,
        renderer.domElement);

    // Cena do modelo (raiz)
    const scene = new THREE.Scene();
    // Orientar a câmara para a cena
    camera.lookAt(scene.position);

    // Uma geometria (caixa)
    let geometry = new THREE.CylinderGeometry(0.2,0.2, 5);
    // Um material (cor)
    let material = new THREE.MeshLambertMaterial({ color: "red" });
    // Um objecto gráfico (geometria + material)
    let mesh = new THREE.Mesh(geometry, material);
    // Ligar cena <-> objecto gráfica
    mesh.position.set(1,0,0)
    mesh.rotateZ(1.57);
    scene.add(mesh);

    geometry = new THREE.CylinderGeometry(0.2,0.2, 5);
    material = new THREE.MeshLambertMaterial({ color: "green" });
    mesh = new THREE.Mesh(geometry, material);
    mesh.position.set(1,0,0)
    mesh.rotateX(1.57);
    scene.add(mesh);

    geometry = new THREE.CylinderGeometry(0.2,0.2, 5);
    material = new THREE.MeshLambertMaterial({ color: "blue" });
    mesh = new THREE.Mesh(geometry, material);
    mesh.position.set(1,0,0)
    scene.add(mesh);

    // Uma luz
    const light = new THREE.AmbientLight("white");
    // Ligar cena <-> luz
    scene.add(light);

    // Processo da animação
    function animate() {
        controls.update();					// Atualizar os controlos
        mesh.rotation.y += 0.01;			// Atualizar o modelo
        renderer.render(scene, camera);		// Construir a cena atualizada
    }

    renderer.setAnimationLoop(animate);	// Ligar animação <-> construtor
}

export function pyramid(pyramid) {
    // Elemento HTML com o modelo gráfico
    const container = document.getElementById(pyramid);
    container.width = 512;
    container.height = 512;

    // Construtor (Renderer) do modelo gráfico
    const renderer = new THREE.WebGLRenderer({ alpha: true });
    renderer.setPixelRatio(window.devicePixelRatio);
    renderer.setSize(
        container.width,
        container.height);
    renderer.setClearColor("khaki", 0.25);
    // Ligar elemento <-> construtor
    container.appendChild(renderer.domElement);

    // Câmara para observar o modelo
    const camera = new THREE.PerspectiveCamera(
        35,       // abertura
        container.width / container.height,  // proporção largura/altura
        0.1,      // corte perto
        10000     // corte longe
    );
    camera.position.set(-2.5, 2, 10);

    // Controlos da câmara
    const controls = new OrbitControls(
        camera,
        renderer.domElement);

    // Cena do modelo (raiz)
    const scene = new THREE.Scene();
    // Orientar a câmara para a cena
    camera.lookAt(scene.position);

    // Uma geometria (caixa)
    
    const vertices = new Float32Array([
        0,   0,   0,   // 0
        0,   1,   0,   // 1
        1,   1,   0,   // 2
        1,   0,   0,   // 3
        0.5, 0.5, 1    // 4 (apex)
    ]);

    // 2. Define face indices (triangles)
    const indices = [
        0, 1, 2,
        0, 2, 3,
        1, 0, 4,
        2, 1, 4,
        3, 2, 4,
        0, 3, 4
    ];

    const uvs = new Float32Array([
        0, 0, // 0
        0, 1, // 1
        1, 1, // 2
        1, 0, // 3
        0.5, 0.5 // 4 (apex)
    ]);

    const geometry = new THREE.BufferGeometry();
    geometry.setAttribute('position', new THREE.BufferAttribute(vertices, 3));
    geometry.setAttribute('uv', new THREE.BufferAttribute(uvs, 2)); // Added UVs here!
    geometry.setIndex(indices);
    
    // Ligar cena <-> objecto gráfica
    //Texturas

    const textureLoader = new THREE.TextureLoader();

    const diffuseTexture = textureLoader.load('./Textures/sandstone_blocks_04_diff_4k.jpg', (texture) => {
        texture.colorSpace = SRGBColorSpace;
    });
    const roughnessTexture = textureLoader.load('./Textures/sandstone_blocks_04_rough_4k.jpg');
    const normalTexture = textureLoader.load('./Textures/sandstone_blocks_04_nor_gl_4k.jpg');

    const material = new THREE.MeshStandardMaterial({
        map: diffuseTexture,           // Textura de difusão (cor base)
        roughnessMap: roughnessTexture,// Textura de brilho/rugosidade (controla onde brilha mais ou menos)
        normalMap: normalTexture       // Textura de normal (adiciona relevo detalhado)
    });

    geometry.computeVertexNormals();

    const mesh = new THREE.Mesh(geometry, material);
    scene.add(mesh);



    // Uma luz
    const ambientLight = new THREE.AmbientLight(0xffffff, 1.0);
    scene.add(ambientLight);

    const directionalLight = new THREE.DirectionalLight(0xffffff, 2.5);
    directionalLight.position.set(0, 0, 4);
    scene.add(directionalLight);

    // Processo da animação
    function animate() {
        controls.update();					// Atualizar os controlos
        mesh.rotation.y += 0.01;			// Atualizar o modelo
        renderer.render(scene, camera);		// Construir a cena atualizada
    }

    renderer.setAnimationLoop(animate);	// Ligar animação <-> construtor
}

export function cube(cube)
{
    // Elemento HTML com o modelo gráfico
    const container = document.getElementById(cube);
    container.width = 512;
    container.height = 512;

    // Construtor (Renderer) do modelo gráfico
    const renderer = new THREE.WebGLRenderer({ alpha: true });
    renderer.setPixelRatio(window.devicePixelRatio);
    renderer.setSize(
        container.width,
        container.height);
    renderer.setClearColor("khaki", 0.25);
    // Ligar elemento <-> construtor
    container.appendChild(renderer.domElement);

    // Câmara para observar o modelo
    const camera = new THREE.PerspectiveCamera(
        35,       // abertura
        container.width / container.height,  // proporção largura/altura
        0.1,      // corte perto
        10000     // corte longe
    );
    camera.position.set(-2.5, 2, 10);

    // Controlos da câmara
    const controls = new OrbitControls(
        camera,
        renderer.domElement);

    // Cena do modelo (raiz)
    const scene = new THREE.Scene();
    // Orientar a câmara para a cena
    camera.lookAt(scene.position);

    const geometry = new THREE.BoxGeometry( 1, 1, 1 );

    const textureLoader = new THREE.TextureLoader();

    const diffuseTexture = textureLoader.load('./Textures/sandstone_blocks_04_diff_4k.jpg', (texture) => {
        texture.colorSpace = SRGBColorSpace;
    });
    const roughnessTexture = textureLoader.load('./Textures/sandstone_blocks_04_rough_4k.jpg');
    const normalTexture = textureLoader.load('./Textures/sandstone_blocks_04_nor_gl_4k.jpg');

    const material = new THREE.MeshStandardMaterial({
        map: diffuseTexture,           
        roughnessMap: roughnessTexture,
        normalMap: normalTexture       
    });

    geometry.computeVertexNormals();

    const mesh = new THREE.Mesh(geometry, material);
    scene.add(mesh);

    // Uma luz
    const ambientLight = new THREE.AmbientLight(0xffffff, 1.0);
    scene.add(ambientLight);

    const directionalLight = new THREE.DirectionalLight(0xffffff, 2.5);
    directionalLight.position.set(0, 0, 4);
    scene.add(directionalLight);

    function animate() {
        requestAnimationFrame(animate);
        controls.update();
        renderer.render(scene, camera);
    }

    animate();
}