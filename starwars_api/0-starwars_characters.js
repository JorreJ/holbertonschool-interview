#!/usr/bin/node

const request = require('request');

const movieId = process.argv[2];
const url = `https://swapi-api.hbtn.io/api/films/${movieId}/`;

request(url, (error, response, body) => {
  if (error) {
    console.error(error);
    return;
  }

  if (response.statusCode !== 200) {
    console.error(`Error: ${response.statusCode}`);
    return;
  }

  const film = JSON.parse(body);
  const characters = film.characters;

  let index = 0;

  function getCharacter () {
    if (index >= characters.length) {
      return;
    }

    request(characters[index], (err, res, characterBody) => {
      if (!err && res.statusCode === 200) {
        const character = JSON.parse(characterBody);
        console.log(character.name);
      }

      index++;
      getCharacter();
    });
  }

  getCharacter();
});
